#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <android/log.h>

#include "texture_decoder.h"
#include "vulkan_helper.h"
#include "bc_decoder.h"
#include "bc_to_astc.h"
#include "string_utils.h"
#include "file_utils.h"

#define CHUNK_SIZE ((VkDeviceSize)8 << 20)
#define CHUNK_ALIGNMENT 64
#define MAX_IDLE_CHUNKS 4
#define LOG_STEP ((uint64_t)256 << 20)
// Obreros solo para descomprimir: si compartiera los del resto, cada textura esperaría también
// a que terminen las esperas a la GPU y la compilación de efectos (tirones).
#define DECODER_THREADS 4

static bool isCanDecompressFormat(VkFormat format) {
    switch (format) {
        case VK_FORMAT_BC1_RGB_UNORM_BLOCK:
        case VK_FORMAT_BC1_RGB_SRGB_BLOCK:
        case VK_FORMAT_BC1_RGBA_UNORM_BLOCK:
        case VK_FORMAT_BC1_RGBA_SRGB_BLOCK:
        case VK_FORMAT_BC2_UNORM_BLOCK:
        case VK_FORMAT_BC2_SRGB_BLOCK:
        case VK_FORMAT_BC3_UNORM_BLOCK:
        case VK_FORMAT_BC3_SRGB_BLOCK:
        case VK_FORMAT_BC4_UNORM_BLOCK:
        case VK_FORMAT_BC4_SNORM_BLOCK:
        case VK_FORMAT_BC5_UNORM_BLOCK:
        case VK_FORMAT_BC5_SNORM_BLOCK:
            return true;
        default:
            return false;
    }
}

static int indexOfBoundBuffer(TextureDecoder* textureDecoder, VkBuffer buffer) {
    for (int i = 0; i < textureDecoder->boundBuffers.size; i++) {
        TextureDecoder_BoundBuffer* current = textureDecoder->boundBuffers.elements[i];
        if (current->buffer == buffer) return i;
    }
    return -1;
}

static int indexOfImage(TextureDecoder* textureDecoder, VkImage image) {
    for (int i = 0; i < textureDecoder->images.size; i++) {
        TextureDecoder_Image* current = textureDecoder->images.elements[i];
        if (current->image == image) return i;
    }
    return -1;
}

static void getBCInfo(VkFormat format, int* bcN, int* blockSize, bool* isNoAlphaU) {
    *isNoAlphaU = false;
    switch (format) {
        case VK_FORMAT_BC1_RGB_UNORM_BLOCK:
        case VK_FORMAT_BC1_RGB_SRGB_BLOCK:
            *isNoAlphaU = true;
        case VK_FORMAT_BC1_RGBA_UNORM_BLOCK:
        case VK_FORMAT_BC1_RGBA_SRGB_BLOCK:
            *blockSize = 8;
            *bcN = 1;
            break;
        case VK_FORMAT_BC2_UNORM_BLOCK:
        case VK_FORMAT_BC2_SRGB_BLOCK:
            *blockSize = 16;
            *bcN = 2;
            break;
        case VK_FORMAT_BC3_UNORM_BLOCK:
        case VK_FORMAT_BC3_SRGB_BLOCK:
            *blockSize = 16;
            *bcN = 3;
            break;
        case VK_FORMAT_BC4_UNORM_BLOCK:
            *isNoAlphaU = true;
        case VK_FORMAT_BC4_SNORM_BLOCK:
            *blockSize = 8;
            *bcN = 4;
            break;
        case VK_FORMAT_BC5_UNORM_BLOCK:
            *isNoAlphaU = true;
        case VK_FORMAT_BC5_SNORM_BLOCK:
            *blockSize = 16;
            *bcN = 5;
            break;
        default:
            *blockSize = 0;
            *bcN = 0;
            break;
    }
}

// El ASTC que reemplaza a cada BC. BC4 y BC5 quedan descomprimidas (el juego casi no las usa).
static VkFormat astcFormatFor(VkFormat format) {
    switch (format) {
        case VK_FORMAT_BC1_RGB_UNORM_BLOCK:
        case VK_FORMAT_BC1_RGBA_UNORM_BLOCK:
        case VK_FORMAT_BC2_UNORM_BLOCK:
        case VK_FORMAT_BC3_UNORM_BLOCK:
            return VK_FORMAT_ASTC_4x4_UNORM_BLOCK;
        case VK_FORMAT_BC1_RGB_SRGB_BLOCK:
        case VK_FORMAT_BC1_RGBA_SRGB_BLOCK:
        case VK_FORMAT_BC2_SRGB_BLOCK:
        case VK_FORMAT_BC3_SRGB_BLOCK:
            return VK_FORMAT_ASTC_4x4_SRGB_BLOCK;
        default:
            return VK_FORMAT_UNDEFINED;
    }
}

static bool isASTC(const TextureDecoder_Image* image) {
    return image->hostFormat != DECOMPRESSED_FORMAT;
}

// Lo que ocupa en la memoria de paso un pedazo de la textura.
static size_t sliceBytes(const TextureDecoder_Image* image, const BCSlice* slice) {
    return isASTC(image) ? BCToASTC_bytes(slice->width, slice->height) : (size_t)slice->width * slice->height * 4;
}

static uint64_t imageBytesOf(const TextureDecoder_Image* image) {
    if (!isASTC(image)) return BCLayout_totalBytes(&image->layout);
    uint64_t bytes = 0;
    for (uint32_t mip = 0; mip < image->layout.mipLevels; mip++) {
        bytes += BCToASTC_bytes(BCLayout_mipSize(image->layout.width, mip), BCLayout_mipSize(image->layout.height, mip));
    }
    return bytes * image->layout.arrayLayers;
}

// Transparente: para las copias que no se pudieron leer y para las texturas recién creadas.
static void fillEmpty(const TextureDecoder_Image* image, uint8_t* target, const BCSlice* slice) {
    size_t bytes = sliceBytes(image, slice);
    if (!isASTC(image)) memset(target, 0, bytes);
    else for (size_t i = 0; i < bytes; i += 16) BCToASTC_flat(target + i, 0, 0, 0, 0);
}

// La copia descomprimida se escribe con el procesador y la lee la GPU sin avisos de por medio:
// tiene que ser memoria "coherente", o la GPU puede leer basura vieja.
static uint32_t getCoherentMemoryType(uint32_t typeBits) {
    const VkMemoryPropertyFlags wanted = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    for (uint32_t i = 0; i < VK_MAX_MEMORY_TYPES; i++) {
        if ((typeBits & (1u << i)) && (getMemoryPropertyFlags(i) & wanted) == wanted) return i;
    }
    return getMemoryTypeIndex(typeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);
}

static bool grow(uint8_t** buffer, size_t* size, size_t needed) {
    if (needed <= *size) return true;
    uint8_t* bigger = realloc(*buffer, needed);
    if (!bigger) return false;
    *buffer = bigger;
    *size = needed;
    return true;
}

// La memoria del juego y la de la GPU se leen y escriben sin caché: de a un byte es lentísimo (los
// tirones). Se trae el pedazo entero, se descomprime en memoria común y se manda entero.
static bool decodeSlice(TextureDecoder* textureDecoder, TextureDecoder_Image* image, const BCSlice* slice, const uint8_t* source, uint8_t* target) {
    int blockSize;
    int bcN;
    bool isNoAlphaU;
    getBCInfo(image->format, &bcN, &blockSize, &isNoAlphaU);

    size_t bytes = sliceBytes(image, slice);
    if (!grow(&textureDecoder->input, &textureDecoder->inputSize, slice->srcBytes) ||
        !grow(&textureDecoder->output, &textureDecoder->outputSize, bytes)) return false;

    memcpy(textureDecoder->input, source, slice->srcBytes);
    if (isASTC(image)) {
        BCToASTC_convert(textureDecoder->input, slice->srcRowPitch, textureDecoder->output, slice->width, slice->height,
                         bcN, bcN == 1 && !isNoAlphaU, textureDecoder->threadPool);
    }
    else {
        // BC4 y BC5 no escriben los cuatro canales.
        if (bcN >= 4) memset(textureDecoder->output, 0, bytes);
        BCDecoder_decodePitch(textureDecoder->input, slice->srcRowPitch, textureDecoder->output, slice->width * 4,
                              slice->width, slice->height, bcN, isNoAlphaU, textureDecoder->threadPool);
    }
    memcpy(target, textureDecoder->output, bytes);
    // Siempre en la medida descomprimida, para comparar los dos modos.
    textureDecoder->decodedBytes += (uint64_t)slice->width * slice->height * 4;
    return true;
}

static void logUsage(TextureDecoder* textureDecoder) {
    uint64_t total = textureDecoder->imageBytes + textureDecoder->chunkBytes;
    uint64_t change = total > textureDecoder->loggedBytes ? total - textureDecoder->loggedBytes : textureDecoder->loggedBytes - total;
    if (change < LOG_STEP) return;
    textureDecoder->loggedBytes = total;
    __android_log_print(ANDROID_LOG_INFO, "Texturas", "%d texturas (%d en ASTC) = %llu MB, memoria de paso = %llu MB",
                        textureDecoder->images.size, textureDecoder->compressedImages, (unsigned long long)(textureDecoder->imageBytes >> 20),
                        (unsigned long long)(textureDecoder->chunkBytes >> 20));
}

static void destroyChunk(TextureDecoder* textureDecoder, TextureDecoder_Chunk* chunk) {
    if (chunk->data) vulkanWrapper.vkUnmapMemory(chunk->device, chunk->memory);
    if (chunk->buffer) vulkanWrapper.vkDestroyBuffer(chunk->device, chunk->buffer, NULL);
    if (chunk->memory) {
        vulkanWrapper.vkFreeMemory(chunk->device, chunk->memory, NULL);
        textureDecoder->chunkBytes -= chunk->size;
    }
    free(chunk);
}

static TextureDecoder_Chunk* createChunk(TextureDecoder* textureDecoder, VkDevice device, VkDeviceSize size) {
    TextureDecoder_Chunk* chunk = calloc(1, sizeof(TextureDecoder_Chunk));
    chunk->device = device;

    VkBufferCreateInfo bufferInfo = {0};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = size;
    bufferInfo.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    if (vulkanWrapper.vkCreateBuffer(device, &bufferInfo, NULL, &chunk->buffer) != VK_SUCCESS) goto error;

    VkMemoryRequirements memReqs = {0};
    vulkanWrapper.vkGetBufferMemoryRequirements(device, chunk->buffer, &memReqs);

    VkMemoryAllocateInfo allocateInfo = {0};
    allocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocateInfo.allocationSize = memReqs.size;
    allocateInfo.memoryTypeIndex = getCoherentMemoryType(memReqs.memoryTypeBits);
    if (vulkanWrapper.vkAllocateMemory(device, &allocateInfo, NULL, &chunk->memory) != VK_SUCCESS) goto error;

    chunk->size = size;
    textureDecoder->chunkBytes += size;
    if (vulkanWrapper.vkBindBufferMemory(device, chunk->buffer, chunk->memory, 0) != VK_SUCCESS) goto error;

    void* data = NULL;
    if (vulkanWrapper.vkMapMemory(device, chunk->memory, 0, size, 0, &data) != VK_SUCCESS) goto error;
    chunk->data = data;

    ArrayList_add(&textureDecoder->chunks, chunk);
    return chunk;

error:
    destroyChunk(textureDecoder, chunk);
    return NULL;
}

// Lugar para una copia: en un bloque que ya es de este comando, en uno libre o en uno nuevo.
static TextureDecoder_Chunk* reserve(TextureDecoder* textureDecoder, VkDevice device, VkCommandBuffer commandBuffer, VkDeviceSize size, VkDeviceSize* offset) {
    TextureDecoder_Chunk* idle = NULL;
    for (int i = 0; i < textureDecoder->chunks.size; i++) {
        TextureDecoder_Chunk* chunk = textureDecoder->chunks.elements[i];
        if (chunk->device != device) continue;
        VkDeviceSize start = (chunk->used + CHUNK_ALIGNMENT - 1) & ~(VkDeviceSize)(CHUNK_ALIGNMENT - 1);
        if (chunk->owner == commandBuffer && start + size <= chunk->size) {
            *offset = start;
            chunk->used = start + size;
            return chunk;
        }
        if (!idle && !chunk->owner && size <= chunk->size) idle = chunk;
    }

    if (!idle) idle = createChunk(textureDecoder, device, size > CHUNK_SIZE ? size : CHUNK_SIZE);
    if (!idle) return NULL;
    idle->owner = commandBuffer;
    idle->used = size;
    *offset = 0;
    return idle;
}

// Los bloques de un comando quedan libres: se guardan unos pocos para reusar y el resto se devuelve.
static void releaseChunks(TextureDecoder* textureDecoder, VkCommandBuffer commandBuffer) {
    int idle = 0;
    for (int i = 0; i < textureDecoder->chunks.size; i++) {
        TextureDecoder_Chunk* chunk = textureDecoder->chunks.elements[i];
        if (!chunk->owner) idle++;
    }

    for (int i = textureDecoder->chunks.size - 1; i >= 0; i--) {
        TextureDecoder_Chunk* chunk = textureDecoder->chunks.elements[i];
        if (chunk->owner != commandBuffer) continue;
        chunk->owner = VK_NULL_HANDLE;
        chunk->used = 0;
        if (chunk->size > CHUNK_SIZE || idle >= MAX_IDLE_CHUNKS) {
            ArrayList_removeAt(&textureDecoder->chunks, i);
            destroyChunk(textureDecoder, chunk);
        }
        else idle++;
    }
}

TextureDecoder* TextureDecoder_create(VkContext* context, VkPhysicalDeviceFeatures* supportedFeatures) {
    if (supportedFeatures->textureCompressionBC) return NULL;
    TextureDecoder* textureDecoder = calloc(1, sizeof(TextureDecoder));
    textureDecoder->threadPool = ThreadPool_init(DECODER_THREADS);
    textureDecoder->compress = context->compressTextures && supportedFeatures->textureCompressionASTC_LDR;
    if (textureDecoder->compress) BCToASTC_init();
    __android_log_print(ANDROID_LOG_INFO, "Texturas", "modo: %s", textureDecoder->compress ? "comprimidas (ASTC)" : "completas");
    return textureDecoder;
}

void TextureDecoder_destroy(TextureDecoder* textureDecoder) {
    while (!ArrayDeque_isEmpty(&textureDecoder->bufferImageCopies)) {
        free(ArrayDeque_removeFirst(&textureDecoder->bufferImageCopies));
    }
    MEMFREE(textureDecoder->images.elements);
    // Los bloques se liberan al cerrar el dispositivo; acá solo quedan las anotaciones.
    for (int i = 0; i < textureDecoder->chunks.size; i++) free(textureDecoder->chunks.elements[i]);
    for (int i = 0; i < textureDecoder->commandBuffers.size; i++) free(textureDecoder->commandBuffers.elements[i]);
    MEMFREE(textureDecoder->chunks.elements);
    MEMFREE(textureDecoder->commandBuffers.elements);
    ThreadPool_destroy(textureDecoder->threadPool);
    MEMFREE(textureDecoder->input);
    MEMFREE(textureDecoder->output);
    MEMFREE(textureDecoder->boundBuffers.elements);
    MEMFREE(textureDecoder->bufferImageCopies.elements);
    MEMFREE(textureDecoder);
}

// Saca de la cola lo que apunta a una imagen, un buffer o un comando que ya no vale.
static void dropPendingCopies(TextureDecoder* textureDecoder, TextureDecoder_Image* image, VkBuffer buffer, VkCommandBuffer commandBuffer) {
    int count = textureDecoder->bufferImageCopies.size;
    for (int i = 0; i < count; i++) {
        TextureDecoder_BufferImageCopy* copy = ArrayDeque_removeFirst(&textureDecoder->bufferImageCopies);
        if (!copy) continue;
        if (buffer && copy->srcBuffer == buffer) {
            // La copia ya quedó anotada para la GPU: que no suba restos de otra textura.
            fillEmpty(copy->dstImage, copy->target, &copy->slice);
            free(copy);
        }
        else if ((image && copy->dstImage == image) || (commandBuffer && copy->commandBuffer == commandBuffer)) free(copy);
        else ArrayDeque_addLast(&textureDecoder->bufferImageCopies, copy);
    }
}

void TextureDecoder_decodeAll(TextureDecoder* textureDecoder) {
    ResourceMemory* mappedMemory = NULL;
    uint8_t* mapping = MAP_FAILED;
    uint64_t start = Tirones_now();

    while (!ArrayDeque_isEmpty(&textureDecoder->bufferImageCopies)) {
        TextureDecoder_BufferImageCopy* copy = ArrayDeque_removeFirst(&textureDecoder->bufferImageCopies);
        if (!copy) continue;

        bool decoded = false;
        int index = indexOfBoundBuffer(textureDecoder, copy->srcBuffer);
        if (index != -1) {
            TextureDecoder_BoundBuffer* srcBuffer = textureDecoder->boundBuffers.elements[index];
            if (srcBuffer->memory != mappedMemory) {
                if (mapping != MAP_FAILED) munmap(mapping, mappedMemory->allocationSize);
                mappedMemory = srcBuffer->memory;
                mapping = mmap(NULL, mappedMemory->allocationSize, PROT_READ, MAP_SHARED, mappedMemory->fd, 0);
            }

            uint64_t offset = srcBuffer->memoryOffset + copy->slice.srcOffset;
            if (mapping != MAP_FAILED && offset + copy->slice.srcBytes <= mappedMemory->allocationSize) {
                decoded = decodeSlice(textureDecoder, copy->dstImage, &copy->slice, mapping + offset, copy->target);
            }
        }

        if (!decoded) fillEmpty(copy->dstImage, copy->target, &copy->slice);
        free(copy);
    }

    if (mapping != MAP_FAILED) munmap(mapping, mappedMemory->allocationSize);
    textureDecoder->decodeNanos += Tirones_now() - start;
}

void TextureDecoder_copyBufferToImage(TextureDecoder* textureDecoder, VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkBufferImageCopy* regions) {
    int index = indexOfImage(textureDecoder, dstImage);
    if (index == -1) return;
    TextureDecoder_Image* targetImage = textureDecoder->images.elements[index];
    bool canRead = indexOfBoundBuffer(textureDecoder, srcBuffer) != -1;

    int blockSize;
    int bcN;
    bool isNoAlphaU;
    getBCInfo(targetImage->format, &bcN, &blockSize, &isNoAlphaU);

    for (uint32_t i = 0; i < regionCount; i++) {
        const VkBufferImageCopy* source = &regions[i];
        BCRegion region = {
            .bufferOffset = source->bufferOffset,
            .bufferRowLength = source->bufferRowLength,
            .bufferImageHeight = source->bufferImageHeight,
            .mip = source->imageSubresource.mipLevel,
            .baseLayer = source->imageSubresource.baseArrayLayer,
            .layerCount = source->imageSubresource.layerCount,
            .x = source->imageOffset.x,
            .y = source->imageOffset.y,
            .z = source->imageOffset.z,
            .width = source->imageExtent.width,
            .height = source->imageExtent.height,
            .depth = source->imageExtent.depth
        };

        uint32_t sliceCount = BCLayout_sliceCount(&targetImage->layout, &region);
        for (uint32_t j = 0; j < sliceCount; j++) {
            BCSlice slice = BCLayout_slice(&targetImage->layout, &region, blockSize, j);

            VkBufferImageCopy copyRegion = {0};
            copyRegion.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            copyRegion.imageSubresource.mipLevel = slice.mip;
            copyRegion.imageSubresource.baseArrayLayer = slice.layer;
            copyRegion.imageSubresource.layerCount = 1;
            copyRegion.imageOffset.x = slice.x;
            copyRegion.imageOffset.y = slice.y;
            copyRegion.imageOffset.z = slice.z;
            copyRegion.imageExtent.width = slice.width;
            copyRegion.imageExtent.height = slice.height;
            copyRegion.imageExtent.depth = 1;

            // Origen que el procesador no puede leer: DXVK lo usa para poner en cero las texturas
            // nuevas. Las ASTC no se pueden limpiar con una orden, se les sube un transparente.
            bool zero = !canRead && slice.x == 0 && slice.y == 0 && slice.width == slice.mipWidth && slice.height == slice.mipHeight;

            if (canRead || (zero && isASTC(targetImage))) {
                VkDeviceSize size = sliceBytes(targetImage, &slice);
                TextureDecoder_Chunk* chunk = reserve(textureDecoder, targetImage->device, commandBuffer, size, &copyRegion.bufferOffset);
                if (!chunk) {
                    __android_log_print(ANDROID_LOG_WARN, "Texturas", "sin memoria para subir una textura de %ux%u", slice.width, slice.height);
                    continue;
                }

                if (canRead) {
                    TextureDecoder_BufferImageCopy* copy = calloc(1, sizeof(TextureDecoder_BufferImageCopy));
                    copy->srcBuffer = srcBuffer;
                    copy->dstImage = targetImage;
                    copy->commandBuffer = commandBuffer;
                    copy->target = chunk->data + copyRegion.bufferOffset;
                    copy->slice = slice;
                    ArrayDeque_addLast(&textureDecoder->bufferImageCopies, copy);
                }
                else fillEmpty(targetImage, chunk->data + copyRegion.bufferOffset, &slice);
                vulkanWrapper.vkCmdCopyBufferToImage(commandBuffer, chunk->buffer, dstImage, dstImageLayout, 1, &copyRegion);
            }
            else if (zero) {
                VkClearColorValue clearColor = {0};
                VkImageSubresourceRange range = {VK_IMAGE_ASPECT_COLOR_BIT, slice.mip, 1, slice.layer, 1};
                vulkanWrapper.vkCmdClearColorImage(commandBuffer, dstImage, dstImageLayout, &clearColor, 1, &range);
            }
        }
    }
}

VkFormat TextureDecoder_viewFormat(TextureDecoder* textureDecoder, VkImage image, VkFormat format) {
    int index = indexOfImage(textureDecoder, image);
    if (index == -1) return DECOMPRESSED_FORMAT;
    TextureDecoder_Image* targetImage = textureDecoder->images.elements[index];
    if (!isASTC(targetImage)) return DECOMPRESSED_FORMAT;
    VkFormat astc = astcFormatFor(format);
    return astc != VK_FORMAT_UNDEFINED ? astc : targetImage->hostFormat;
}

bool TextureDecoder_containsImage(TextureDecoder* textureDecoder, VkImage image) {
    return indexOfImage(textureDecoder, image) != -1;
}

VkResult TextureDecoder_createImage(TextureDecoder* textureDecoder, VkDevice device, VkImageCreateInfo* imageInfo, VkImage* pImage) {
    *pImage = VK_NULL_HANDLE;
    VkResult result;
    if (!isCanDecompressFormat(imageInfo->format)) return VK_ERROR_FORMAT_NOT_SUPPORTED;

    TextureDecoder_Image* newImage = calloc(1, sizeof(TextureDecoder_Image));
    newImage->format = imageInfo->format;
    newImage->layout.width = imageInfo->extent.width;
    newImage->layout.height = imageInfo->extent.height;
    newImage->layout.depth = imageInfo->extent.depth;
    newImage->layout.mipLevels = imageInfo->mipLevels;
    newImage->layout.arrayLayers = imageInfo->arrayLayers;

    bool astc = textureDecoder->compress && imageInfo->imageType == VK_IMAGE_TYPE_2D &&
                astcFormatFor(imageInfo->format) != VK_FORMAT_UNDEFINED &&
                !(imageInfo->usage & (VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_STORAGE_BIT));
    newImage->hostFormat = astc ? astcFormatFor(imageInfo->format) : DECOMPRESSED_FORMAT;
    imageInfo->format = newImage->hostFormat;
    imageInfo->flags &= ~VK_IMAGE_CREATE_BLOCK_TEXEL_VIEW_COMPATIBLE_BIT;

    VkImageFormatListCreateInfo* formatListInfo = findNextVkStructure(imageInfo->pNext, VK_STRUCTURE_TYPE_IMAGE_FORMAT_LIST_CREATE_INFO);
    if (formatListInfo && formatListInfo->pViewFormats) {
        VkFormat* viewFormats = (VkFormat*)formatListInfo->pViewFormats;
        uint32_t count = 0;
        if (astc) {
            for (uint32_t i = 0; i < formatListInfo->viewFormatCount; i++) {
                VkFormat format = astcFormatFor(viewFormats[i]);
                if (format != VK_FORMAT_UNDEFINED) viewFormats[count++] = format;
            }
        }
        if (count == 0) viewFormats[count++] = newImage->hostFormat;
        formatListInfo->viewFormatCount = count;
    }

    result = vulkanWrapper.vkCreateImage(device, imageInfo, NULL, &newImage->image);
    if (result != VK_SUCCESS) {
        free(newImage);
        return result;
    }

    newImage->device = device;
    textureDecoder->imageBytes += imageBytesOf(newImage);
    if (astc) textureDecoder->compressedImages++;
    ArrayList_add(&textureDecoder->images, newImage);
    logUsage(textureDecoder);

    *pImage = newImage->image;
    return result;
}

void TextureDecoder_destroyImage(TextureDecoder* textureDecoder, VkDevice device, VkImage image) {
    int index = indexOfImage(textureDecoder, image);
    if (index != -1) {
        TextureDecoder_Image* targetImage = textureDecoder->images.elements[index];
        dropPendingCopies(textureDecoder, targetImage, VK_NULL_HANDLE, VK_NULL_HANDLE);
        textureDecoder->imageBytes -= imageBytesOf(targetImage);
        if (isASTC(targetImage)) textureDecoder->compressedImages--;
        vulkanWrapper.vkDestroyImage(device, targetImage->image, NULL);
        free(targetImage);
        ArrayList_removeAt(&textureDecoder->images, index);
        logUsage(textureDecoder);
    }
}

void TextureDecoder_addBoundBuffer(TextureDecoder* textureDecoder, ResourceMemory* memory, VkBuffer buffer, VkDeviceSize memoryOffset) {
    TextureDecoder_removeBoundBuffer(textureDecoder, buffer);
    if (memory->fd <= 0) return;

    TextureDecoder_BoundBuffer* boundBuffer = calloc(1, sizeof(TextureDecoder_BoundBuffer));
    boundBuffer->buffer = buffer;
    boundBuffer->memoryOffset = memoryOffset;
    boundBuffer->memory = memory;

    ArrayList_add(&textureDecoder->boundBuffers, boundBuffer);
}

void TextureDecoder_removeBoundBuffer(TextureDecoder* textureDecoder, VkBuffer buffer) {
    int index = indexOfBoundBuffer(textureDecoder, buffer);
    if (index != -1) {
        TextureDecoder_BoundBuffer* boundBuffer = textureDecoder->boundBuffers.elements[index];
        MEMFREE(boundBuffer);
        ArrayList_removeAt(&textureDecoder->boundBuffers, index);
        dropPendingCopies(textureDecoder, NULL, buffer, VK_NULL_HANDLE);
    }
}

void TextureDecoder_removeMemory(TextureDecoder* textureDecoder, ResourceMemory* resourceMemory) {
    for (int i = textureDecoder->boundBuffers.size - 1; i >= 0; i--) {
        TextureDecoder_BoundBuffer* boundBuffer = textureDecoder->boundBuffers.elements[i];
        if (boundBuffer->memory == resourceMemory) TextureDecoder_removeBoundBuffer(textureDecoder, boundBuffer->buffer);
    }
}

static int indexOfCommandBuffer(TextureDecoder* textureDecoder, VkCommandBuffer commandBuffer) {
    for (int i = 0; i < textureDecoder->commandBuffers.size; i++) {
        TextureDecoder_CommandBuffer* current = textureDecoder->commandBuffers.elements[i];
        if (current->commandBuffer == commandBuffer) return i;
    }
    return -1;
}

void TextureDecoder_addCommandBuffer(TextureDecoder* textureDecoder, VkCommandPool commandPool, VkCommandBuffer commandBuffer) {
    TextureDecoder_removeCommandBuffer(textureDecoder, commandBuffer);
    TextureDecoder_CommandBuffer* entry = calloc(1, sizeof(TextureDecoder_CommandBuffer));
    entry->commandBuffer = commandBuffer;
    entry->commandPool = commandPool;
    ArrayList_add(&textureDecoder->commandBuffers, entry);
}

void TextureDecoder_resetCommandBuffer(TextureDecoder* textureDecoder, VkCommandBuffer commandBuffer) {
    dropPendingCopies(textureDecoder, NULL, VK_NULL_HANDLE, commandBuffer);
    releaseChunks(textureDecoder, commandBuffer);
}

void TextureDecoder_removeCommandBuffer(TextureDecoder* textureDecoder, VkCommandBuffer commandBuffer) {
    TextureDecoder_resetCommandBuffer(textureDecoder, commandBuffer);
    int index = indexOfCommandBuffer(textureDecoder, commandBuffer);
    if (index != -1) {
        free(textureDecoder->commandBuffers.elements[index]);
        ArrayList_removeAt(&textureDecoder->commandBuffers, index);
    }
}

void TextureDecoder_resetCommandPool(TextureDecoder* textureDecoder, VkCommandPool commandPool, bool destroyed) {
    for (int i = textureDecoder->commandBuffers.size - 1; i >= 0; i--) {
        TextureDecoder_CommandBuffer* entry = textureDecoder->commandBuffers.elements[i];
        if (entry->commandPool != commandPool) continue;
        if (destroyed) TextureDecoder_removeCommandBuffer(textureDecoder, entry->commandBuffer);
        else TextureDecoder_resetCommandBuffer(textureDecoder, entry->commandBuffer);
    }
}

void TextureDecoder_removeDevice(TextureDecoder* textureDecoder, VkDevice device) {
    for (int i = textureDecoder->chunks.size - 1; i >= 0; i--) {
        TextureDecoder_Chunk* chunk = textureDecoder->chunks.elements[i];
        if (chunk->device != device) continue;
        ArrayList_removeAt(&textureDecoder->chunks, i);
        destroyChunk(textureDecoder, chunk);
    }
}

bool isCompressedFormat(VkFormat format) {
    switch(format) {
        case VK_FORMAT_BC1_RGB_UNORM_BLOCK:
        case VK_FORMAT_BC1_RGB_SRGB_BLOCK:
        case VK_FORMAT_BC1_RGBA_UNORM_BLOCK:
        case VK_FORMAT_BC1_RGBA_SRGB_BLOCK:
        case VK_FORMAT_BC2_UNORM_BLOCK:
        case VK_FORMAT_BC2_SRGB_BLOCK:
        case VK_FORMAT_BC3_UNORM_BLOCK:
        case VK_FORMAT_BC3_SRGB_BLOCK:
        case VK_FORMAT_BC4_UNORM_BLOCK:
        case VK_FORMAT_BC4_SNORM_BLOCK:
        case VK_FORMAT_BC5_UNORM_BLOCK:
        case VK_FORMAT_BC5_SNORM_BLOCK:
        case VK_FORMAT_BC6H_UFLOAT_BLOCK:
        case VK_FORMAT_BC6H_SFLOAT_BLOCK:
        case VK_FORMAT_BC7_UNORM_BLOCK:
        case VK_FORMAT_BC7_SRGB_BLOCK:
        case VK_FORMAT_ETC2_R8G8B8_UNORM_BLOCK:
        case VK_FORMAT_ETC2_R8G8B8_SRGB_BLOCK:
        case VK_FORMAT_ETC2_R8G8B8A1_UNORM_BLOCK:
        case VK_FORMAT_ETC2_R8G8B8A1_SRGB_BLOCK:
        case VK_FORMAT_ETC2_R8G8B8A8_UNORM_BLOCK:
        case VK_FORMAT_ETC2_R8G8B8A8_SRGB_BLOCK:
        case VK_FORMAT_EAC_R11_UNORM_BLOCK:
        case VK_FORMAT_EAC_R11_SNORM_BLOCK:
        case VK_FORMAT_EAC_R11G11_UNORM_BLOCK:
        case VK_FORMAT_EAC_R11G11_SNORM_BLOCK:
        case VK_FORMAT_ASTC_4x4_UNORM_BLOCK:
        case VK_FORMAT_ASTC_4x4_SRGB_BLOCK:
        case VK_FORMAT_ASTC_5x4_UNORM_BLOCK:
        case VK_FORMAT_ASTC_5x4_SRGB_BLOCK:
        case VK_FORMAT_ASTC_5x5_UNORM_BLOCK:
        case VK_FORMAT_ASTC_5x5_SRGB_BLOCK:
        case VK_FORMAT_ASTC_6x5_UNORM_BLOCK:
        case VK_FORMAT_ASTC_6x5_SRGB_BLOCK:
        case VK_FORMAT_ASTC_6x6_UNORM_BLOCK:
        case VK_FORMAT_ASTC_6x6_SRGB_BLOCK:
        case VK_FORMAT_ASTC_8x5_UNORM_BLOCK:
        case VK_FORMAT_ASTC_8x5_SRGB_BLOCK:
        case VK_FORMAT_ASTC_8x6_UNORM_BLOCK:
        case VK_FORMAT_ASTC_8x6_SRGB_BLOCK:
        case VK_FORMAT_ASTC_8x8_UNORM_BLOCK:
        case VK_FORMAT_ASTC_8x8_SRGB_BLOCK:
        case VK_FORMAT_ASTC_10x5_UNORM_BLOCK:
        case VK_FORMAT_ASTC_10x5_SRGB_BLOCK:
        case VK_FORMAT_ASTC_10x6_UNORM_BLOCK:
        case VK_FORMAT_ASTC_10x6_SRGB_BLOCK:
        case VK_FORMAT_ASTC_10x8_UNORM_BLOCK:
        case VK_FORMAT_ASTC_10x8_SRGB_BLOCK:
        case VK_FORMAT_ASTC_10x10_UNORM_BLOCK:
        case VK_FORMAT_ASTC_10x10_SRGB_BLOCK:
        case VK_FORMAT_ASTC_12x10_UNORM_BLOCK:
        case VK_FORMAT_ASTC_12x10_SRGB_BLOCK:
        case VK_FORMAT_ASTC_12x12_UNORM_BLOCK:
        case VK_FORMAT_ASTC_12x12_SRGB_BLOCK:
            return true;
        default:
            return false;
    }
}

VkResult getCompressedImageFormatProperties(VkFormat format, VkImageFormatProperties* pImageFormatProperties) {
    if (isCanDecompressFormat(format)) {
        pImageFormatProperties->maxExtent.width = 16384;
        pImageFormatProperties->maxExtent.height = 16384;
        pImageFormatProperties->maxExtent.depth = 1;
        pImageFormatProperties->maxMipLevels = 15;
        pImageFormatProperties->maxArrayLayers = 2048;
        pImageFormatProperties->sampleCounts = VK_SAMPLE_COUNT_1_BIT;
        pImageFormatProperties->maxResourceSize = 1u << 31;
        return VK_SUCCESS;
    }
    else return VK_ERROR_FORMAT_NOT_SUPPORTED;
}