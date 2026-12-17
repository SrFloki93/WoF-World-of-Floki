<p align="center">
  <img src="imagenes/icono.webp" alt="Escudo de SrFloki" width="96"><br>
  <img src="imagenes/personaje.webp" alt="WoF - World of Floki" width="320">
</p>

<h1 align="center">WoF - World of Floki</h1>

<p align="center">
  Jugá <b>World of Warcraft 3.3.5a</b> en tu celular Android, con controles hechos para el dedo,<br>
  una interfaz completa (aro de hechizos, bolsa, mapa, chat y guía) y tu propio cliente del juego.
</p>

<p align="center">
  <a href="https://github.com/SrFloki93/WoF-World-of-Floki/releases/latest"><b>⬇ Descargar la última versión</b></a> ·
  <a href="CHANGELOG.md">Cambios</a> ·
  <a href="#preguntas-frecuentes">Preguntas frecuentes</a> ·
  <a href="#apoyá-el-proyecto">Apoyá el proyecto</a>
</p>

> **WoF no trae el juego.** Necesitás tu propio cliente de World of Warcraft 3.3.5a. La app no incluye ningún archivo de Blizzard.

## Qué es

WoF es una app para Android que ejecuta el cliente de WoW 3.3.5a en el celular y le agrega una interfaz táctil completa: el juego se maneja con el dedo, sin teclado ni mouse. Incluye el addon **FlokiUI**, que se instala solo en la carpeta de tu juego.

## Funciones principales

| | |
|---|---|
| **Aro de hechizos** | Tus poderes alrededor del pulgar, arrastrados desde el libro de hechizos y acomodables con el editor de pantalla. | 
| **Bolsa y banco** | Una bolsa propia que abre al instante, con arrastrar y soltar, doble toque para usar y menú por casillero. No frena al personaje. |
| **Mapa con Questie** | El mapa del juego adaptado al celular: zoom, arrastre y tarjetas de Questie con objetivos y progreso. Un botón "Poner flecha" marca el destino. |
| **Chat** | Burbujas de chat y una pestaña **Me afecta** (qué te pegan, qué te curan, qué te ponen) y resumen de quién te mató. |
| **Guía** | Ordena tus poderes, te dice qué talentos poner y qué te falta, y por qué. |
| **Cerebro** | Sugerencias de qué lanzar a continuación. Solo **sugiere**: nunca lanza nada por vos. |
| **Rendimiento** | Modo liviano y medidor de cuadros por segundo para ciudades y bandas. |

<!-- CAPTURAS: poné tus imágenes en /capturas y descomentá o editá las líneas de abajo. -->

| | |
|---|---|
| <!-- CAPTURA: aro de hechizos --> `capturas/aro.jpg` | <!-- CAPTURA: bolsa --> `capturas/bolsa.jpg` |
| <!-- CAPTURA: mapa con Questie --> `capturas/mapa.jpg` | <!-- CAPTURA: chat y "Me afecta" --> `capturas/chat.jpg` |
| <!-- CAPTURA: guía --> `capturas/guia.jpg` | <!-- CAPTURA: editor de pantalla --> `capturas/editor.jpg` |

## Requisitos

- **Android 8.0 o más nuevo** (API 26) y un procesador **ARM de 64 bits** (casi todos los celulares de los últimos años).
- **GPU con soporte de Vulkan.** Los celulares con Adreno (Snapdragon) usan el controlador Turnip; los demás pueden usar el traductor de Vulkan de la app. Si te sale la pantalla negra, probá el otro controlador en *Ajustes del motor*.
- **Espacio libre:** el APK pesa unos 100 MB, y la primera vez la app arma su sistema interno (varios cientos de MB más). Sumá el espacio de tu carpeta del juego.
- **Tu cliente de World of Warcraft 3.3.5a (build 12340)**, en una carpeta del celular. La app no trae el juego.

## Instalación paso a paso

1. **Descargá el APK** desde [Releases](https://github.com/SrFloki93/WoF-World-of-Floki/releases/latest) (`WoF-<versión>.apk`). Si querés verificarlo, bajá también el archivo `.sha256` y comparalo.
2. **Permití las fuentes desconocidas:** al abrir el APK, Android te pide permiso para instalar apps desde ese origen (navegador o administrador de archivos). Aceptalo solo para esta instalación.
3. **Copiá la carpeta del juego** al celular (la carpeta donde está `Wow.exe`). Usá **una copia**: la app le cambia la configuración gráfica y le instala el addon.
4. **Primer inicio:** abrí WoF, aceptá el permiso para leer archivos y tocá **Elegir carpeta del juego**. La primera vez tarda más porque arma su sistema interno.
5. **Configurá el servidor (realmlist):** en *Ajustes del juego* elegí el servidor de la lista o tocá **Otro…** y escribí el tuyo. La app lo guarda en `realmlist.wtf`.
6. Tocá **JUGAR**. Al entrar al mundo empieza un tutorial corto (se repite desde *WoF → Tutorial*).

Para salir, usá *WoF → Menú de la app → Salir*, así el juego guarda tus cambios.

## Servidores

Está pensada para **cualquier servidor 3.3.5a**. WoF no está asociado a ningún servidor en particular. Cada servidor tiene sus propias reglas: usá interfaces y programas de terceros bajo tu responsabilidad.

## Preguntas frecuentes

**¿Incluye el juego?** No. Hace falta tu propio cliente 3.3.5a.

**¿Sirve para el WoW oficial o Classic?** No: es para clientes 3.3.5a y servidores privados compatibles.

**¿Cuesta algo?** No. Todo es gratis para todos. Si querés agradecer, mirá [Apoyá el proyecto](#apoyá-el-proyecto).

**¿Se actualiza sola?** No instala nada sola: al abrirla (y cada 24 horas) mira si hay una versión nueva en [Releases](https://github.com/SrFloki93/WoF-World-of-Floki/releases), te muestra qué trae y te ofrece **Descargar**. Se apaga en *Actualizaciones*.

**¿Puedo jugar con otros addons?** Sí, pero cada addon pesa en un celular. Si el juego se cierra al entrar, probá con menos addons.

**¿Dónde pido ayuda o reporto un error?** En [Issues](https://github.com/SrFloki93/WoF-World-of-Floki/issues/new/choose), con el modelo de tu celular y qué pasó.

## Problemas conocidos

- **Pantalla negra al abrir el juego:** en *Ajustes del motor* probá el otro controlador de Vulkan.
- **El juego se cierra al entrar con muchos addons:** probablemente se queda sin memoria. Probá con menos addons.
- **Ciudades y bandas con muchos jugadores:** activá *WoF → Modo liviano*.
- Al actualizar desde la 0.66 o anterior a la 0.67, las cuentas guardadas se borran una vez (cambió el formato cifrado): la app pide usuario y contraseña de nuevo.
- Se probó principalmente en un Motorola Edge 60 Pro. En otros modelos puede haber diferencias: contanos.

## Apoyá el proyecto

Si te gusta WoF, podés invitarme un café. **Es solo un agradecimiento: todo es gratis para todos** y nada se desbloquea donando.

<p align="center">
  <a href="https://paypal.me/OscarVaquero"><img src="imagenes/apoya-paypal.png" alt="Apoyá el proyecto con PayPal" width="260"></a>
</p>

## Redes

<p align="center">
  <a href="https://www.tiktok.com/@sr_floki"><img src="imagenes/tiktok.webp" alt="TikTok: @sr_floki" height="64"></a>
  &nbsp;
  <a href="https://kick.com/srfloki93"><img src="imagenes/kick.webp" alt="Kick: srfloki93" height="64"></a>
</p>

## Créditos y licencias

WoF se apoya en el trabajo de mucha gente. Gracias a todos.

| Proyecto | Para qué | Licencia | Enlace |
|---|---|---|---|
| **Winlator** (Bruno Jr / brunodev85) | Base de la app | MIT hasta la v11.0.0, LGPL-2.1 desde entonces | [código](https://github.com/brunodev85/winlator) |
| **Box64** (ptitSeb) | Ejecuta programas x86-64 en ARM | MIT | [código](https://github.com/ptitSeb/box64) |
| **Wine** | Capa de compatibilidad con Windows | LGPL-2.1 o posterior | [winehq.org](https://www.winehq.org) |
| **DXVK** (Philip Rebohle) | Direct3D sobre Vulkan | zlib | [código](https://github.com/doitsujin/dxvk) |
| **Mesa / Turnip** | Controlador Vulkan para Adreno | MIT | [mesa3d.org](https://www.mesa3d.org) |
| **PRoot** | Sistema interno (rootfs) sin root | GPL-2.0 o posterior | [proot-me.github.io](https://proot-me.github.io) |
| **libadrenotools** (Billy Laws) | Carga de controladores de GPU | BSD de 2 cláusulas | [código](https://github.com/bylaws/libadrenotools) |
| **Vortek** (parte de Winlator) | Traductor de Vulkan | LGPL-2.1 (el de Winlator) | [código](https://github.com/brunodev85/winlator) |
| **Bangers** (Vernon Adams) | Letra del texto de combate | SIL Open Font License 1.1 | [Google Fonts](https://fonts.google.com/specimen/Bangers) |
| **Roboto Condensed** (Google) | Letra de la interfaz | Apache-2.0 | [Google Fonts](https://fonts.google.com/specimen/Roboto+Condensed) |

El detalle completo está en [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt). El código fuente de las partes LGPL con mis modificaciones, con instrucciones para recompilarlas y reemplazarlas, está en [`codigo-de-terceros/`](codigo-de-terceros/).

## Avisos

- WoF es un **proyecto independiente, sin relación con Blizzard Entertainment**. *World of Warcraft* es una marca de Blizzard Entertainment. Este repositorio y la app **no incluyen archivos del juego**.
- PayPal es una marca de PayPal, Inc.; su logo se usa solo para señalar el botón de agradecimiento.

© 2026 Oscar Vaquero. Todos los derechos reservados para la app y el addon, salvo los componentes de terceros indicados, que conservan su propia licencia. Ver [LICENSE.md](LICENSE.md).
