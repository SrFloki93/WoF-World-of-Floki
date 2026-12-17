# Código de terceros

WoF - World of Floki se apoya en [Winlator](https://github.com/brunodev85/winlator). Esta carpeta publica el código
fuente de las partes de terceros que lo exigen, y nada más. **No** publica el código propio de la app ni del addon.

| Carpeta / archivo | Qué es | Licencia |
|---|---|---|
| [`winlator-lgpl/`](winlator-lgpl/) | Archivos de WoF derivados de Winlator **posterior a la v11.0.0**, con mis modificaciones | LGPL-2.1 |
| [`ARCHIVOS-MIT.txt`](ARCHIVOS-MIT.txt) | Archivos de la app casi iguales a Winlator **hasta la v11.0.0**: solo aviso de copyright, no se republican | MIT |
| libadrenotools, Box64, Wine, DXVK, Mesa/Turnip, PRoot, etc. | No se republican: son proyectos con su propio código fuente | ver [THIRD-PARTY-NOTICES.txt](../THIRD-PARTY-NOTICES.txt) |

Cómo recompilar y reemplazar la parte LGPL: [`winlator-lgpl/README.md`](winlator-lgpl/README.md).

## Vortek: de dónde sale

- **`cpp/vortekrenderer` y `VortekRendererComponent.java`** (en `winlator-lgpl/`): vienen de Winlator, commit
  `ca3d735a60d653a787daf16d14fafef28d9c2c23`, que declara LGPL-2.1. Están publicados con los cambios de WoF.
- **`libvulkan_vortek.so`** (en `graphics_driver/vortek-2.1.tzst` dentro del APK): binario ya compilado, tomado de
  Winlator. Su código fuente **no** está en el repositorio de Winlator ni en el de WoF. El paquete de WoF no es
  idéntico al que trae ese commit de Winlator (cambia el hash del archivo), así que no se puede afirmar de qué compilación
  exacta viene. Si el autor de Winlator publica su fuente, se enlazará acá.
