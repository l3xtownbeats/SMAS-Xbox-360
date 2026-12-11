<div align="center">

<img src="docs/assets/smas-xbox360-banner.svg" alt="Super Mario All-Stars for Xbox 360 — FREEBOOT/RUS Edition" width="100%">

<img src="SuperMarioAllStars-main/android/app/src/main/res/mipmap-xxxhdpi/ic_launcher.png" width="76" height="76" alt="Project launcher icon">

# Super Mario All-Stars for Xbox 360 (FREEBOOT/RUS)

**THE CLASSIC FOUR-GAME COLLECTION · REBUILT FOR XBOX 360 HOMEBREW**

An unofficial console port with the full All-Stars collection, an enhanced launcher and a feature-rich play experience.

[![Platform](https://img.shields.io/badge/PLATFORM-XBOX%20360-107C10?style=for-the-badge&logo=xbox)](https://www.xbox.com/)
[![Edition](https://img.shields.io/badge/EDITION-FREEBOOT%2FRUS-c89a43?style=for-the-badge)](#release-download)
[![Compatibility](https://img.shields.io/badge/COMPATIBILITY-RGH%20%2F%20JTAG-253b72?style=for-the-badge)](#requirements)
[![Executable](https://img.shields.io/badge/OUTPUT-XEX-26354d?style=for-the-badge)](#installation)
[![Version](https://img.shields.io/badge/VERSION-1.0%20PREVIEW-8a5d27?style=for-the-badge)](#release-download)

</div>

---

## ✨ Get the release

<div align="center">

<a href="https://github.com/l3xtownbeats/SMAS-Xbox-360/releases/download/XBOX360FREEBOOT/Super.Mario.All.Stars.RUS.Xbox360.rar"><img src="https://img.shields.io/badge/DOWNLOAD-RUS%20EDITION%20%E2%86%93-176b48?style=for-the-badge&logo=github&logoColor=white" alt="Download FREEBOOT RUS Edition"></a>
&nbsp;
<a href="https://github.com/l3xtownbeats/SMAS-Xbox-360/releases/tag/XBOX360FREEBOOT"><img src="https://img.shields.io/badge/VIEW-RELEASE%20NOTES-263b78?style=for-the-badge&logo=github&logoColor=white" alt="View release page"></a>

**Latest published package:** `Super.Mario.All.Stars.RUS.Xbox360.rar`

| Release detail | Value |
|---|---|
| Version | 1.0 preview |
| Package format | RAR archive |
| File size | 9,602,755 bytes · 9.16 MiB |
| Published tag | `XBOX360FREEBOOT` |
| SHA-256 | `9d5dc7720414642ebfbcd677e2b00c38a77bfa911f5a0139a5dde894e3c83f62` |
| Release status | GitHub pre-release |

</div>

> **Please note:** this is currently marked as a *pre-release* on GitHub. Download the package at your discretion and read the included installation notes. The repository does not include a game ROM; use your own compatible ROM.

## The collection

<div align="center">

<img src="docs/assets/smas-xbox360-showcase.svg" alt="Illustrative interface showcase for the Xbox 360 port; not a captured gameplay screenshot" width="100%">

<sub>Original project illustration · interface concept only · not an in-game screenshot or a photograph of a console capture.</sub>

</div>

Four classic adventures in one Xbox 360 homebrew title:

| Game | Collection |
|---|---|
| Super Mario Bros. | Original adventure |
| Super Mario Bros.: The Lost Levels | Challenge sequel |
| Super Mario Bros. 2 | Subcon adventure |
| Super Mario Bros. 3 | World-spanning adventure |

## At a glance

| Specification | Details |
|---|---|
| Target hardware | Xbox 360 |
| Console environment | FREEBOOT / RGH / JTAG |
| Executable | `SuperMarioAllStars.xex` |
| Xbox title ID | `534D4153` |
| Output | Up to 720p |
| Display refresh | 59.94 Hz main loop |
| Graphics backend | vulkan4xenon |
| Platform SDK | xsdk |
| Controller / audio layer | SDL 3 · SDL-xenon |
| In-game achievements | 82 |
| Project release | 1.0 preview |
| Main language | C++ |

## Features

- **Four games in one launcher** — the complete Super Mario All-Stars line-up.
- **Collection interface** — game cards, previews, covers and a console-native menu.
- **Full pause menu** — save states, Level Select, Cheats, Sound Select, Music Player, Options and Credits.
- **Visual options** — true widescreen, colour palettes and display filters.
- **Two-player co-op** — SMB1, The Lost Levels and SMB3.
- **Player tools** — rewind, fast-forward, battery saves and per-game save states.
- **82 in-game achievements** — with their own in-game banners.
- **Controller-first navigation** — designed for play from the sofa, without a keyboard.

## Performance on Xbox 360

The project records physical-console testing. The figures below describe tested modes and are not a guarantee that every scene will hold the same frame rate.

| Game / mode | Reported result |
|---|---:|
| All four games — 4:3 | 60 FPS |
| SMB1 — widescreen | 60 FPS |
| The Lost Levels — widescreen | 60 FPS |
| SMB2 — widescreen | 60 FPS |
| SMB3 — widescreen | 60 FPS |
| Demanding widescreen co-op / SMB3 battle | May fall below 60 FPS |

For the most demanding widescreen co-op and SMB3 battle scenes, use 4:3 for the steadier experience.

## Controller layout

| Action | Input |
|---|---|
| Open / close pause menu | Back |
| Save state | Back + RB |
| Load state | Back + LB |
| Rewind / fast-forward | LT / RT |
| Switch 4:3 / widescreen | Click right stick |
| Pause emulation | Guide |
| Return to dashboard | Hold Back + LB + RB for 3 seconds, or choose Quit in the launcher |

Hotkeys can be remapped under **Options → Hotkeys**. Up to four controllers are supported by the platform layer.

## Installation

### What you need

- Xbox 360 with **FREEBOOT/RGH or JTAG**.
- Aurora, Freestyle Dash (FSD), or another homebrew dashboard.
- Your own compatible **Super Mario All-Stars (USA)** ROM:
  - `.sfc` or `.smc`
  - 2 MiB
  - Expected CRC32: `925637C7`

### Setup

1. Extract the downloaded archive on your computer.
2. Copy `SuperMarioAllStars.xex` to a folder on the console's HDD or USB drive.
3. Put your compatible ROM beside the XEX, or in a `roms/` subfolder.
4. Launch `SuperMarioAllStars.xex` from Aurora, FSD or your homebrew dashboard.

The game creates its save data, settings and logs beside the executable. Optional `covers/` and `msu/` folders support custom covers and MSU-1 music.

## Build from source

The supported environment is **WSL (Ubuntu)**, launched from PowerShell at the repository root. The port uses three external projects:

- [xsdk](https://github.com/xenosworks/xsdk) — Xbox 360 SDK, toolchain and XEX packaging.
- [vulkan4xenon](https://github.com/xenosworks/vulkan4xenon) — Vulkan 1.0 graphics for Xenon.
- [SDL-xenon](https://github.com/xenosworks/SDL-xenon) — controller and audio platform support.

Required tools include GCC 15 / binutils / newlib for `powerpc-xsdk-elf`, CMake, Ninja, Make, Python 3 and the PowerPC test utilities documented in [AGENTS.md](AGENTS.md).

Build dependencies in order:

```powershell
wsl.exe -d Ubuntu --exec bash -c 'cd xsdk-main && make'
wsl.exe -d Ubuntu --exec bash -c 'cd vulkan4xenon-main && make XSDK=../xsdk-main'
wsl.exe -d Ubuntu --exec bash -c 'cd SDL-xenon-xenon && cmake -S. -Bbuild-xsdk -GNinja -DCMAKE_TOOLCHAIN_FILE=$PWD/../xsdk-main/cmake/xsdk.cmake -DCMAKE_BUILD_TYPE=Release && cmake --build build-xsdk'
wsl.exe -d Ubuntu --exec bash -c 'cmake -S SuperMarioAllStars-main/xenon -B build-xenon -GNinja -DCMAKE_TOOLCHAIN_FILE=$PWD/xsdk-main/cmake/xsdk.cmake -DCMAKE_BUILD_TYPE=Release && cmake --build build-xenon --target SuperMarioAllStars'
```

Package a locally built release with:

```bash
bash SuperMarioAllStars-main/xenon/release/make_release.sh 1.0
```

See [AGENTS.md](AGENTS.md) for the full build procedure, test requirements and repository rules.

## Project status & known limitations

**Version 1.0 feature milestone:** the project documentation records a clean installation test on a physical Xbox 360. Later source changes are listed separately in [CHANGELOG](docs/CHANGELOG.md); changes that still require rebuilding or console verification are not represented as hardware-certified updates.

- Save states are not compatible with the PC version. Battery saves and settings are compatible.
- The *Super Mario All-Stars + Super Mario World* ROM is not supported.
- No keyboard, file picker, network features, window modes or slang shaders.
- Native Xbox 360 dashboard achievements are not included; the game's 82 internal achievements are available.

## Engineering, testing & roadmap

Only a **physical Xbox 360** closes a hardware milestone. Test records are kept in [runs/](runs/README.md).

- [Roadmap](docs/ROADMAP.md)
- [Performance notes](docs/PERFORMANCE.md)
- [Endianness and cross-platform checks](docs/ENDIANNESS.md)
- [Upstream changes](docs/UPSTREAM.md)
- [Xbox 360 achievements plan](docs/ACHIEVEMENTS_X360.md)
- [Task changelog](docs/CHANGELOG.md)

## Credits & legal

- **Xbox 360 port:** Ttano — MIT License.
- **PC port:** Darhkfox — MIT License.
- **Platform stack:** xsdk, vulkan4xenon and SDL 3. See [THIRD_PARTY_NOTICES.txt](THIRD_PARTY_NOTICES.txt) for bundled third-party notices.

This is an unofficial fan-made project. It is not affiliated with, sponsored by, or endorsed by Nintendo. *Super Mario* and related names and characters are trademarks of their respective owner. This repository does not distribute game ROMs or copyrighted game data.

---

<div align="center">

**SUPER MARIO ALL-STARS · FREEBOOT/RUS EDITION**  
*Made for the Xbox 360 homebrew community.*

</div>
