# Winlator (LGPL-2.1) con las modificaciones de WoF

Esta carpeta contiene los archivos de WoF - World of Floki que **derivan de Winlator posterior a la v11.0.0** y, por
eso, siguen la licencia **LGPL-2.1** ([`LICENSE`](LICENSE)). Las rutas son las del proyecto Android (`app/src/main/...`).

## De dónde vienen

- Proyecto: Winlator, de Bruno Jr (BrunoSX / brunodev85) — <https://github.com/brunodev85/winlator>
- Commit de origen: [`ca3d735a60d653a787daf16d14fafef28d9c2c23`](https://github.com/brunodev85/winlator/commit/ca3d735a60d653a787daf16d14fafef28d9c2c23)
  (28/7/2026, "gladio: Skip glFinish by default"). Su `LICENSE` es LGPL-2.1.
- Nota: ese commit no cuelga de las etiquetas v11.x del repositorio de Winlator (GitHub informa que no tienen
  antepasado común), por eso se cita por su identificador completo y no por una versión.
- Los archivos que coinciden casi exactamente con la v11.0.0 (MIT) no están acá: ver [`../ARCHIVOS-MIT.txt`](../ARCHIVOS-MIT.txt).
- `libadrenotools` (BSD de 2 cláusulas, Billy Laws) no se republica: sale de <https://github.com/bylaws/libadrenotools>.

## Qué se modificó

La lista de archivos está en [`ARCHIVOS.tsv`](ARCHIVOS.tsv): cada uno con el porcentaje de líneas que coinciden con el
original y si toca algo de la app propia.

En resumen, las modificaciones son:

- **Nombre de la app y rutas:** identificador `floki.wofapp` en las rutas internas (`vortek.h`, `winlator.h`, `FileUtils.java`,
  `AndroidManifest.xml`, `styles.xml`).
- **Ganchos a la interfaz de WoF:** unas pocas líneas que llaman a clases propias de WoF (`TouchpadView.java`,
  `VortekRendererComponent.java`). Esas clases propias **no** se publican: para recompilar, borrá esas líneas (son opcionales: solo
  conectan la interfaz de WoF) o reemplazalas por las tuyas. Las partes nativas (C/C++) no dependen de ellas.
- **Vortek y `cpp/winlator`:** ajustes de rendimiento y de compatibilidad (por ejemplo `tirones.h`, `bc_layout.h`,
  `bc_to_astc.h`, `arrays.h`, `gpu_helper.c`), y cambios menores en el resto del renderizador.
- **Pantallas y recursos de Winlator** (`com/winlator/...`, `res/layout`, `res/values`): ajustes de comportamiento y de aspecto.

Cada archivo conserva sus avisos de copyright originales.

## Cómo recompilar y reemplazar la parte LGPL

Lo que sigue es lo que exige la LGPL: poder modificar estas partes y volver a usarlas con la app.

**Herramientas:** Java 17, Android SDK (plataforma 34, build-tools 30.0.3), NDK 24 y CMake 3.22.1.

1. Bajá Winlator en el commit de origen:
   ```
   git clone https://github.com/brunodev85/winlator
   git -C winlator checkout ca3d735a60d653a787daf16d14fafef28d9c2c23
   ```
   (Si GitHub no lo ofrece por clon, usá `https://github.com/brunodev85/winlator/archive/ca3d735a60d653a787daf16d14fafef28d9c2c23.tar.gz`.)
2. Copiá encima el contenido de la carpeta `app/` de esta carpeta (los archivos publicados reemplazan a los originales).
3. Compilá: `./gradlew assembleRelease`. En `app/build/outputs/apk/release/` queda un APK; adentro, en
   `lib/arm64-v8a/`, están **`libvortekrenderer.so`** y **`libwinlator.so`**, que son las partes nativas LGPL.
4. Para usar tu versión modificada con WoF: abrí el APK de WoF (es un zip), reemplazá `lib/arm64-v8a/libvortekrenderer.so`
   y/o `libwinlator.so` por las tuyas, **volvé a firmar** el APK con tu propia llave (`apksigner`) e instalalo
   (Android pide desinstalar la versión de WoF firmada por el autor, porque la firma cambia).
5. Las partes Java de esta carpeta (`com/winlator/...`) también se publican para poder estudiarlas y modificarlas; se
   compilan junto con el resto del proyecto de Winlator del paso 3 (sin las líneas de ganchos a WoF). Si necesitás los archivos objeto para volver a
   enlazar tu versión con el resto de WoF, pedilos con un issue en este repositorio y se te darán.

Instrucciones y archivos para cualquier otra pieza LGPL (Wine, PulseAudio, libsndfile): sus propios proyectos.
