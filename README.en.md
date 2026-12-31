<p align="center"><a href="README.md"><img src="imagenes/boton-idioma-en.svg" alt="Versión en español" height="40"></a></p>

<p align="center"><img src="imagenes/Personaje.png" alt="WoF - World of Floki" width="300"></p>

<h1 align="center">WoF - World of Floki</h1>

<h3 align="center">Your WoW 3.3.5a, on your phone and your way.</h3>

<p align="center">
  <a href="https://github.com/SrFloki93/WoF-World-of-Floki/releases/latest"><img src="imagenes/boton-apk-en.svg" alt="Download APK" height="44"></a>
  <a href="https://github.com/SrFloki93/WoF-World-of-Floki/releases/latest/download/WoF.zip"><img src="imagenes/boton-addon-en.svg" alt="Download addon" height="44"></a><br>
  <a href="CHANGELOG.md"><img src="imagenes/boton-novedades-en.svg" alt="What's new" height="44"></a>
  <a href="https://github.com/SrFloki93/WoF-World-of-Floki/issues/new/choose"><img src="imagenes/boton-problema-en.svg" alt="Report a problem" height="44"></a>
</p>

![Playing with WoF: spell ring, unit frames and touch controls](capturas/juego.jpg)

> [!IMPORTANT]
> **WoF does not include the game.** You need your own World of Warcraft 3.3.5a client. This is an unofficial project, not affiliated with Blizzard Entertainment.

## What it is

WoF is two things, both free:

- **The Android app:** runs your WoW 3.3.5a client on your phone and adds controls made for fingers, with no keyboard or mouse. The phone addon is built in and installs itself.
- **The PC addon:** the same interface, adapted to mouse and keyboard, for WoW 3.3.5a on your computer.

| If you play on… | Download |
|---|---|
| Phone | Just the APK |
| PC | Just the addon (`WoF.zip`) |

> [!NOTE]
> The app, the addon and the changelog are **in Spanish only** for now.

## Requirements

**Phone**

- Android 8.0 or newer, 64-bit (ARM64).
- A GPU with Vulkan. There is one driver for Adreno (Snapdragon) and another for Mali and the rest.
- Free space for the APK (about 130 MB), the files the app sets up on first run (several hundred MB more) and your game folder.
- Your 3.3.5a client (build 12340) copied to the phone.

**PC:** a 3.3.5a client.

WoF has been tested mainly on a Motorola Edge 60 Pro. Other phones may behave differently.

## Getting started

**On your phone**

1. Copy your game folder (the one with `Wow.exe`) to the phone. Use **a copy**: the app changes graphics settings and adds the addon.
2. Download and install the APK. Android will ask you to allow installs from your browser.
3. Open WoF, allow file access and pick the game folder.
4. In **Ajustes del juego** (Game settings), pick your server or type your own.
5. Tap **JUGAR** (Play). The first start takes longer. A short tutorial begins once you enter the world.

To quit, use **WoF → Menú de la app → Salir del juego** (App menu → Quit game), so the game saves your changes.

> [!NOTE]
> If you have addons that do the same job as WoF (ElvUI, Bagnon, Bartender and others), the app tells you and asks before deleting them. You can also have it just set them aside.

**On PC**

1. Close the game.
2. Unzip `WoF.zip` and copy the folders inside it to your WoW's `Interface\AddOns`.
3. Log in to your character and type `/wof`.

## Five styles

Pick a style and everything changes together: windows, buttons, map, bags, tooltips, cast bar and **the shape of your health**. Colors that warn you, such as danger or healing, mean the same in all five.

### In the app

On the start screen, tap the arrows next to **Estilo** (Style). It changes the app and the game too.

| Drakkar | Neon |
|---|---|
| ![The app in Drakkar](capturas/app-drakkar.jpg) | ![The app in Neon](capturas/app-neon.jpg) |

| Minimalist | Ink and paper |
|---|---|
| ![The app in Minimalist](capturas/app-minimalista.jpg) | ![The app in Ink and paper](capturas/app-tinta.jpg) |

**3 Katanas (new):** cracked stone, cut corners, lightning at the edges and a haki aura around the frame. 🧪

<p align="center"><img src="capturas/app-katanas.jpg" alt="The app in 3 Katanas" width="300"></p>

**Playing on the phone**

| Drakkar | Neon |
|---|---|
| ![The game in Drakkar](capturas/juego-drakkar.jpg) | ![The game in Neon](capturas/juego-neon.jpg) |

| Minimalist | Ink and paper |
|---|---|
| ![The game in Minimalist](capturas/juego-minimalista.jpg) | ![The game in Ink and paper](capturas/juego-tinta.jpg) |

**3 Katanas**

![The game in 3 Katanas](capturas/juego-katanas.jpg)

Account and character names are hidden on purpose, and the background is blurred.

### In the PC addon

Type `/wof`, go to **Pantalla → Estilo** (Screen → Style), pick one and click **Aplicar** (Apply). It applies to every character on the account.

![The addon settings in the five styles](capturas/estilos-pc.jpg)

## Health bars

Each style shows your health and your enemy's in its own way, the same on phone and PC. All of them show absorb shields and incoming heals. A gold border means elite; silver, rare; red, boss.

**Drakkar: full shield.** The paint wears off like a pie chart and the rim is your mana, rage or energy.

![Drakkar: full shield.](capturas/vida-drakkar-escudo-en.jpg)

**Drakkar: shield wall.** Ten shields, each worth 10% of your health. Choose it in **Interfaz → Marcos → La vida en Drakkar** (Interface → Frames → Health in Drakkar). On PC, `/wof` → **Marcos**.

![Drakkar: shield wall.](capturas/vida-drakkar-muro-en.jpg)

**Neon: ten light tubes.** Each tube is 10% and they go dark as you lose health.

![Neon: ten light tubes.](capturas/vida-neon-en.jpg)

**Minimalist: block.** It drains downward like a glass, with a large percentage.

![Minimalist: block.](capturas/vida-minimalista-en.jpg)

**Ink and paper: ink stroke.** A brush-painted bar without a heavy frame.

![Ink and paper: ink stroke.](capturas/vida-tinta-en.jpg)

**3 Katanas: three katanas and a medallion.** The medallion shows the percentage, the middle blade is your health and the lower one is your mana, rage or energy. The bar above enemies is a katana too.

![3 Katanas: three katanas and a medallion.](capturas/vida-katanas-en.jpg)

These health images and the PC settings image are a simulation made with the addon's own art and code.

**What you can change**

- **Color:** your health in your class color or not, and the color of the absorb shield.
- **What is marked:** shields, incoming heals, and the damage from your DoTs and your current spell. Turn each one on or off.
- **Effects:** the lost chunk in red, the green healing flash and the low-health pulsing border, separately.
- **Place and size:** each style remembers where you put your health, target, focus, pet and cast bar.
- **The game's own:** if you prefer them, in **Marcos → Estilo de los marcos** (Frames → Frame style).

<p align="center"><img src="capturas/interfaz-marcos.jpg" alt="Frame options on the phone" width="560"></p>

## Screenshots

| The WoF menu: everything in one button | The map |
|---|---|
| ![WoF menu](capturas/menu-wof.jpg) | ![Tanaris map: quests, flight point and dungeons](capturas/mapa.jpg) |

| Spellbook | Talents |
|---|---|
| ![Spellbook](capturas/hechizos.jpg) | ![Talents](capturas/talentos.jpg) |

| Guide: recommended talents | Guide: am I ready? |
|---|---|
| ![Talent guide](capturas/guia-talentos.jpg) | ![Guide: am I ready](capturas/guia-estoy-listo.jpg) |

| Bags | Chat |
|---|---|
| ![Bags](capturas/bolsa.jpg) | ![Chat](capturas/chat.jpg) |

<details>
<summary><b>More screenshots: the app</b></summary>

| Home | Engine settings |
|---|---|
| ![Home screen](capturas/inicio.jpg) | ![Engine settings](capturas/ajustes-del-motor.jpg) |

Account names are hidden on purpose.

</details>

## Everything included

🧪 = included, but **not fully tested in game yet**. If something breaks, let us know.

### On phone and PC

| | |
|---|---|
| **Spell ring** | Your spells around one big button, on several bars. Changes with your form, stance or stealth. |
| **Bars that fill themselves** 🧪 | Fills empty slots or sorts everything by use, with preview and Undo. In the preview you can drag one ability onto another, on any bar, and they swap places. |
| **Floki Auras** 🧪 | Your effects, cooldowns and resources on one board. See them all at once, change each one (size, color, opacity, timer, when it shows) and move it anywhere. |
| **Weapon swap** 🧪 | Choose what goes in each hand and shield abilities swap your weapons and stance for you: one tap prepares, the next one casts. |
| **Guide** | Recommended talents, which spell to use and why, and what you are missing before a fight. **It only suggests: it never plays for you.** |
| **On-screen suggestions** 🧪 | Three separate helpers: preparation, rotation and key moments. |
| **Class alerts** | Original art for the important effects and moments of all 10 classes. Each one can be turned off separately (🧪), and the new Rogue alerts have moving art (🧪). |
| **Unit frames and nameplates** | You, your target, party and raid, with shields, incoming heals and remaining damage. |
| **Bags and bank** | A single window, with search, sort and split. Your options are saved for the whole account. |
| **GS (GearScore)** 🧪 | For every item, for you and for other players just by pointing at them. Same number as GearScoreLite, with no extra addon. |
| **Custom auction house** 🧪 | Buy, sell and manage your auctions with big buttons. It compares unit prices, suggests what to sell for, tells you when you have been undercut, and filters by what you can use, level, quality and type. It always shows the total before you confirm, and one button takes you back to the original. |
| **Hide the other faction** 🧪 | Their /say and /yell messages stay out of your chat, anywhere in the world. Turn it on in the chat filters. |
| **Map** | Whole continents, zoom, zone levels and your party. Shows quests, objectives, dungeons, flight points and portals. |
| **Flight map** 🧪 | When you talk to a flight master: big points, a list of destinations with how long each one takes, and the route and price before you leave. |
| **Route arrow** | Follows the real path: between zones it uses the passes, bridges and tunnels that exist, plus lifts, boats and flights. If you can walk on water, it also uses rivers and coasts. |
| **Export and import your interface** 🧪 | Save your setup under a name and use it on another character. Exporting never deletes the previous one. |
| **Best way there** 🧪 | The arrow compares flights, boats, portals, hearthstone and spells, then guides you step by step. |
| **Map floors** | Dalaran, with the City and the Underbelly (on PC: 🧪). Other capitals and Northrend dungeons: 🧪. |
| **Enemy boats and zeppelins** 🧪 | A map option, off by default, shows them in red: you can board, but it is risky. |
| **Chat** | Tabs, repeat filter, quick replies and "Me afecta" (Affects me): what hits you, what heals you and who killed you. |
| **Five styles** | Drakkar, Neon, Minimalist, Ink and paper or 3 Katanas. On the phone, pick one on the start screen: it changes the whole app and the game. On PC: `/wof`, under Pantalla. Your health changes shape with each one: Viking shield, light tubes, color block, ink stroke or katanas. [See them](#five-styles). |
| **Window editor** | Resize and move the spellbook, map, bags, bank, quests, talents and more, or set each one back to the original (on PC: 🧪). |
| **Meter** | Damage, healing, absorbs, deaths and more, in up to 4 windows. |
| **Restyled windows** 🧪 | Character, spells, talents, quests, mail, auction house, professions, vendor, trainer, PvP and scoreboard. They open and display well; some actions, such as sending mail, buying or training, still need testing. |
| **Profiles** 🧪 | Save your interface under a name and use it on your other characters. |

### Phone only

| | |
|---|---|
| **Touch controls** | Joystick, auto-run, jump, target, one-finger camera and two-finger zoom. |
| **Pointer** | Moves the cursor without clicking, to read tooltips. |
| **Mount, professions and fishing** | One tap away. When fishing, you make every cast and every catch yourself. |
| **Light mode and frame limit** | For cities, raids and a cooler phone. |
| **Several accounts** | Up to 4, encrypted on the phone. |
| **New version notice** | Tells you and shows what's new. It never installs anything by itself. |

### PC only

| | |
|---|---|
| **Ring, bars or both** | Choose how to play on each character. |
| **Key bindings** | Hover over a spell and press the key you want. |
| **Flexible chat** | Separate small windows per tab, clean mode and a lock. |

## Controls

| On your phone | What it does |
|---|---|
| Tap | Select, cast a spell, press a button |
| Press and hold | Right click: attack, talk, loot |
| Drag | Turn the camera |
| Two fingers | Zoom in or out |
| **WoF** | Opens the menu with everything |
| **Puntero** (Pointer) | Your finger only moves the cursor |
| **Auto** / **Caminar** (Walk) | Auto-run / switch between walking and running |
| **Objetivo** (Target) | Select the next enemy |

| On PC | What it does |
|---|---|
| `/wof` | Settings |
| `/wof edit` | Move, resize, hide and recolor |
| `/wof teclas` | Set key bindings |
| `/wof menu` | Menu with everything |
| `/wof version` | Check for a new version |

## Customization

![Screen editor](capturas/editar-pantalla.jpg)

With **WoF → Editar pantalla** (Edit screen; `/wof edit` on PC) you can move and resize almost everything: buttons, frames, chat, minimap and even parts of other addons. Use the **Ventanas** (Windows) button to pick a window from the list (spellbook, map, bags, bank, quests…) and set its size and position.

<p align="center"><img src="capturas/ventanas.jpg" alt="Window list in the editor" width="560"></p>

| Layout and profiles | Ring style |
|---|---|
| ![Interface: screen](capturas/interfaz.jpg) | ![Interface: ring](capturas/interfaz-aro.jpg) |

- **Ring:** Simple or Class style, as an arc or a circle, with as many rows and bars as you like.
- **Mantener objetivo** (Keep target): turn it on or off in **Interfaz → Marcos** (Interface → Frames) and it stays that way on all your characters.
- **Nameplates:** matching your style, Neon, Thin or the game's own.
- **One layout for all** your characters, or a separate one for each.
- **Shortcuts:** on the phone, press and hold an option in the WoF menu to keep it on screen as a button.

## Known issues

- **Black screen or flickering:** in **Ajustes del motor** (Engine settings), try the other Vulkan driver or set **Texturas** (Textures) to Completas (Full).
- **Closes when entering the world:** usually out of memory. Try fewer addons.
- **Slow in cities or raids:** turn on **WoF → Modo liviano** (Light mode).

## FAQ

<details>
<summary><b>Does it work with official WoW or Classic?</b></summary>

No. It is for 3.3.5a clients. WoF is not associated with any server. Each one has its own rules: check them before using it.

</details>

<details>
<summary><b>Does it cost anything?</b></summary>

No. Everything is free for everyone, and donating unlocks nothing.

</details>

<details>
<summary><b>How do I know the file is genuine?</b></summary>

Download it only from this repository. Next to each file there is another one ending in `.sha256` to compare it with.

</details>

<details>
<summary><b>Where can I get help?</b></summary>

Use [Report a problem](https://github.com/SrFloki93/WoF-World-of-Floki/issues/new/choose). English is fine. Tell us which phone you have and what happened. Never post passwords or account details.

</details>

## Support the project

If you like WoF, you can buy me a coffee. It is just a thank-you.

<p align="center">
  <a href="https://paypal.me/OscarVaquero"><img src="imagenes/apoya-paypal.png" alt="Support the project with PayPal" width="240"></a>
</p>
<p align="center">
  <a href="https://www.tiktok.com/@sr_floki"><img src="imagenes/tiktok.webp" alt="TikTok: @sr_floki" height="56"></a>
  &nbsp;
  <a href="https://kick.com/srfloki93"><img src="imagenes/kick.webp" alt="Kick: srfloki93" height="56"></a>
</p>

## Credits and licenses

WoF exists thanks to the work of many people.

| Project | Used for | License |
|---|---|---|
| [Winlator](https://github.com/brunodev85/winlator) (Bruno Jr / brunodev85), with Vortek | App base and Vulkan translator | MIT up to 11.0.0, LGPL-2.1 since then |
| [Wine](https://www.winehq.org) | Windows compatibility | LGPL-2.1 or later |
| [Box64](https://github.com/ptitSeb/box64) (ptitSeb) | Runs PC programs on ARM | MIT |
| [DXVK](https://github.com/doitsujin/dxvk) (Philip Rebohle) | Direct3D on Vulkan | zlib |
| [Mesa / Turnip](https://www.mesa3d.org) | Adreno driver | MIT |
| [PRoot](https://proot-me.github.io) | Internal system | GPL-2.0 or later |
| [libadrenotools](https://github.com/bylaws/libadrenotools) (Billy Laws) | Driver loading | BSD 2-Clause |
| [AzerothCore](https://github.com/azerothcore/azerothcore-wotlk) | Item, creature, quest and map location data | GPL-2.0 |
| [Bangers](https://fonts.google.com/specimen/Bangers) (Vernon Adams) | Combat text font | SIL OFL 1.1 |
| [Roboto Condensed](https://fonts.google.com/specimen/Roboto+Condensed) (Google) | Interface font | Apache-2.0 |

- Full list: [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt) (in Spanish). License texts: [licencias/](licencias/).
- Source code of the LGPL parts, with their changes: [codigo-de-terceros/](codigo-de-terceros/).
- WoF's own work (app, addon and art): © 2026 Oscar Vaquero, all rights reserved. See [LICENSE.md](LICENSE.md) (English summary at the end).

## Disclaimer

WoF is an **unofficial, independent project**. It is not made, endorsed or sponsored by Blizzard Entertainment. *World of Warcraft* is a trademark of Blizzard Entertainment. Neither this repository nor the downloads include game files; the screenshots show a user's own game running. PayPal is a trademark of PayPal, Inc.
