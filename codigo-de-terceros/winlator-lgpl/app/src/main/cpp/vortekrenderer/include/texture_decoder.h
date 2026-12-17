#ifndef VORTEK_TEXTURE_DECODER_H
#define VORTEK_TEXTURE_DECODER_H

#include "vortek.h"
#include "bc_layout.h"
#include "tirones.h"

typedef struct TextureDecoder_Image {
    VkImage image;
    VkFormat format;
    // En qué formato quedó de verdad en la GPU: ASTC o descomprimida.
    VkFormat hostFormat;
    BCLayout layout;
    VkDevice device;
} TextureDecoder_Image;

// Memoria de paso para subir texturas ya descomprimidas. Es del comando que la usa hasta que ese
// comando se reinicia (recién ahí la GPU terminó seguro de leerla); después se reusa o se libera.
typedef struct TextureDecoder_Chunk {
    VkDevice device;
    VkBuffer buffer;
    VkDeviceMemory memory;
    uint8_t* data;
    VkDeviceSize size, used;
    VkCommandBuffer owner;
} TextureDecoder_Chunk;

typedef struct TextureDecoder_CommandBuffer {
    VkCommandBuffer commandBuffer;
    VkCommandPool commandPool;
} TextureDecoder_CommandBuffer;

typedef struct TextureDecoder_BoundBuffer {
    VkBuffer buffer;
    VkDeviceSize memoryOffset;
    ResourceMemory* memory;
} TextureDecoder_BoundBuffer;

// Copia anotada para descomprimir justo antes de mandar el trabajo a la GPU.
typedef struct TextureDecoder_BufferImageCopy {
    VkBuffer srcBuffer;
    TextureDecoder_Image* dstImage;
    VkCommandBuffer commandBuffer;
    uint8_t* target;
    BCSlice slice;
} TextureDecoder_BufferImageCopy;

typedef struct TextureDecoder {
    ArrayList images;
    ArrayList boundBuffers;
    ArrayDeque bufferImageCopies;
    ArrayList chunks;
    ArrayList commandBuffers;
    uint64_t imageBytes, chunkBytes, loggedBytes;
    uint64_t decodeNanos, decodedBytes;
    // Mesas de trabajo en memoria común, para no leer ni escribir de a un byte en la de la GPU.
    uint8_t* input;
    uint8_t* output;
    size_t inputSize, outputSize;
    bool compress;
    int compressedImages;
    ThreadPool* threadPool;
} TextureDecoder;

extern TextureDecoder* TextureDecoder_create(VkContext* context, VkPhysicalDeviceFeatures* supportedFeatures);
extern void TextureDecoder_destroy(TextureDecoder* textureDecoder);
extern void TextureDecoder_decodeAll(TextureDecoder* textureDecoder);
extern void TextureDecoder_copyBufferToImage(TextureDecoder* textureDecoder, VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkBufferImageCopy* regions);
extern VkFormat TextureDecoder_viewFormat(TextureDecoder* textureDecoder, VkImage image, VkFormat format);
extern bool TextureDecoder_containsImage(TextureDecoder* textureDecoder, VkImage image);
extern VkResult TextureDecoder_createImage(TextureDecoder* textureDecoder, VkDevice device, VkImageCreateInfo* imageInfo, VkImage* pImage);
extern void TextureDecoder_destroyImage(TextureDecoder* textureDecoder, VkDevice device, VkImage image);
extern void TextureDecoder_addBoundBuffer(TextureDecoder* textureDecoder, ResourceMemory* resourceMemory, VkBuffer buffer, VkDeviceSize memoryOffset);
extern void TextureDecoder_removeBoundBuffer(TextureDecoder* textureDecoder, VkBuffer buffer);
extern void TextureDecoder_removeMemory(TextureDecoder* textureDecoder, ResourceMemory* resourceMemory);
extern void TextureDecoder_addCommandBuffer(TextureDecoder* textureDecoder, VkCommandPool commandPool, VkCommandBuffer commandBuffer);
extern void TextureDecoder_resetCommandBuffer(TextureDecoder* textureDecoder, VkCommandBuffer commandBuffer);
extern void TextureDecoder_removeCommandBuffer(TextureDecoder* textureDecoder, VkCommandBuffer commandBuffer);
extern void TextureDecoder_resetCommandPool(TextureDecoder* textureDecoder, VkCommandPool commandPool, bool destroyed);
extern void TextureDecoder_removeDevice(TextureDecoder* textureDecoder, VkDevice device);
extern bool isCompressedFormat(VkFormat format);
extern VkResult getCompressedImageFormatProperties(VkFormat format, VkImageFormatProperties* pImageFormatProperties);

#endif

#define DECOMPRESSED_FORMAT VK_FORMAT_B8G8R8A8_UNORM