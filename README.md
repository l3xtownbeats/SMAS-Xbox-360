<div align="center">

<img src="docs/assets/smas-xbox360-banner.svg" alt="Super Mario All-Stars for Xbox 360 (FREEBOOT/RUS)" width="100%">

# Super Mario All-Stars for Xbox 360 (FREEBOOT/RUS)

**The classic four-game collection, brought to Xbox 360 FREEBOOT/RUS homebrew.**

[![Platform](https://img.shields.io/badge/Platform-Xbox%20360-107C10?style=for-the-badge&logo=xbox)](https://www.xbox.com/)
[![Edition](https://img.shields.io/badge/Edition-FREEBOOT%2FRUS-cb8b35?style=for-the-badge)](#project-status)
[![Compatibility](https://img.shields.io/badge/Compatibility-RGH%20%2F%20JTAG-263b78?style=for-the-badge)](#requirements)
[![Build](https://img.shields.io/badge/Output-.XEX-f2c14e?style=for-the-badge)](#installation)
[![Version](https://img.shields.io/badge/Project-v1.0-cb8b35?style=for-the-badge)](#project-status)

</div>

---

## ✦ Project overview

The **FREEBOOT/RUS edition** is an unofficial Xbox 360 port of Darhkfox's **Super Mario All-Stars PC port v1.1.1**, designed to run as a native homebrew `.xex` title on consoles running **RGH/FREEBOOT or JTAG**.

The port brings the collection's four games, launcher and expanded feature set to real hardware. It uses the original project's portable game and emulation code with a dedicated Xbox 360 platform layer.

> **No game ROM or Nintendo assets are included.** You must provide your own legally obtained compatible ROM.

## ◆ At a glance

| Specification | Details |
|---|---|
| Target platform | Xbox 360 |
| Console environment | FREEBOOT / RGH / JTAG |
| Executable | `SuperMarioAllStars.xex` |
| Title ID | `534D4153` |
| Display name | Super Mario All-Stars |
| Graphics | vulkan4xenon |
| Platform SDK | xsdk |
| Input / audio | SDL 3 · SDL-xenon |
| Main loop | 59.94 Hz |
| Rendering target | 720p |
| Project version | 1.0 |
| Source language | C++ |

## ★ Included features

- **Four games:** Super Mario Bros., The Lost Levels, Super Mario Bros. 2 and Super Mario Bros. 3.
- **Collection launcher:** game cards, previews, covers and a console-native interface.
- **Full pause menu:** save states, Level Select, Cheats, Sound Select, Music Player, Options and Credits.
- **Modern display options:** true widescreen, game filters and colour palettes.
- **Co-op:** two-player support in SMB1, The Lost Levels and SMB3.
- **Convenience features:** rewind, fast-forward, battery saves and per-game save states.
- **82 in-game achievements**, with their original in-game banners.

## ⚡ Performance

Measured on physical Xbox 360 hardware:

| Mode | Reported performance |
|---|---:|
| 4:3 — all four games | 60 FPS |
| Widescreen — SMB1 | 60 FPS |
| Widescreen — The Lost Levels | 60 FPS |
| Widescreen — SMB2 | 60 FPS |
| Widescreen — SMB3 | 60 FPS |
| Widescreen co-op / SMB3 battle | Some demanding scenes may fall below 60 FPS |

Performance figures are hardware test results, not a guarantee for every scene or console configuration. For the most demanding widescreen co-op and SMB3 battle scenes, 4:3 is the smoother option.

## 🎮 Controls

| Action | Controller |
|---|---|
| Open / close pause menu | Back |
| Save state | Back + RB |
| Load state | Back + LB |
| Rewind / fast-forward | LT / RT |
| Switch 4:3 / widescreen | Click right stick |
| Pause emulation | Guide |
| Return to dashboard | Hold Back + LB + RB for 3 seconds, or use Quit in the launcher |

Hotkeys can be remapped in **Options → Hotkeys**. Up to four controllers are supported by the platform layer.

## Installation

### Requirements

- Xbox 360 with FREEBOOT/RGH or JTAG.
- Aurora, Freestyle Dash (FSD), or another homebrew dashboard.
- Your own **Super Mario All-Stars (USA)** ROM:
  - Format: `.sfc` or `.smc`
  - Size: 2 MiB
  - Expected CRC32: `925637C7`

### Setup

1. Create a game folder on the console's storage device or a USB drive.
2. Copy `SuperMarioAllStars.xex` into that folder.
3. Place your compatible ROM beside the executable, or inside a `roms/` subfolder.
4. Launch `SuperMarioAllStars.xex` from your dashboard.

The game creates its save data, settings and logs beside the executable. Optional `covers/` and `msu/` folders can be used for custom covers and MSU-1 music.

## 🧰 Build from source

The supported build environment is **WSL (Ubuntu)**, launched from PowerShell at the repository root. The build uses these external projects alongside this repository:

- [xsdk](https://github.com/xenosworks/xsdk) — Xbox 360 SDK, toolchain and XEX packaging.
- [vulkan4xenon](https://github.com/xenosworks/vulkan4xenon) — Vulkan 1.0 graphics layer for Xenon.
- [SDL-xenon](https://github.com/xenosworks/SDL-xenon) — controller and audio platform support.

Required tools include GCC 15 / binutils / newlib for `powerpc-xsdk-elf`, CMake, Ninja, Make, Python 3 and the PowerPC test utilities documented in [AGENTS.md](AGENTS.md).

Build dependencies in order:

```powershell
wsl.exe -d Ubuntu --exec bash -c 'cd xsdk-main && make'
wsl.exe -d Ubuntu --exec bash -c 'cd vulkan4xenon-main && make XSDK=../xsdk-main'
wsl.exe -d Ubuntu --exec bash -c 'cd SDL-xenon-xenon && cmake -S. -Bbuild-xsdk -GNinja -DCMAKE_TOOLCHAIN_FILE=$PWD/../xsdk-main/cmake/xsdk.cmake -DCMAKE_BUILD_TYPE=Release && cmake --build build-xsdk'
wsl.exe -d Ubuntu --exec bash -c 'cmake -S SuperMarioAllStars-main/xenon -B build-xenon -GNinja -DCMAKE_TOOLCHAIN_FILE=$PWD/xsdk-main/cmake/xsdk.cmake -DCMAKE_BUILD_TYPE=Release && cmake --build build-xenon --target SuperMarioAllStars'
```

For a distributable package, run the documented release packager:

```bash
bash SuperMarioAllStars-main/xenon/release/make_release.sh 1.0
```

See [AGENTS.md](AGENTS.md) for the complete build sequence, compiler setup, testing requirements and repository rules.

## Project status

**Version 1.0 — feature milestone completed.** The project documentation records a physical-console installation test and the completed core port milestone.

The latest source change after that milestone is documented in [CHANGELOG](docs/CHANGELOG.md). Changes that still require a fresh build or console test are identified as such; they are not represented as verified release binaries.

### Known limitations

- Save states are not compatible with the PC version. Battery saves and settings are compatible.
- The *Super Mario All-Stars + Super Mario World* ROM is not supported.
- No keyboard, file picker, network features, window modes or slang shaders.
- Native Xbox 360 dashboard achievements are not included; the game's 82 internal achievements work.

## 🧪 Testing and engineering

Only a **physical Xbox 360** closes a hardware milestone. The repository keeps console test records in [runs/](runs/README.md).

- [Roadmap](docs/ROADMAP.md)
- [Performance notes](docs/PERFORMANCE.md)
- [Endianness and cross-platform checks](docs/ENDIANNESS.md)
- [Upstream changes](docs/UPSTREAM.md)
- [Xbox 360 achievements plan](docs/ACHIEVEMENTS_X360.md)
- [Task changelog](docs/CHANGELOG.md)

## Credits & legal

- **Xbox 360 port:** Ttano — MIT License.
- **PC port:** Darhkfox — MIT License.
- **Platform stack:** xsdk, vulkan4xenon and SDL 3; see [THIRD_PARTY_NOTICES.txt](THIRD_PARTY_NOTICES.txt) for bundled third-party notices.

This is an unofficial fan-made project. It is not affiliated with, sponsored by, or endorsed by Nintendo. *Super Mario* and related names and characters are trademarks of their respective owner. This repository does not distribute game ROMs or copyrighted game data.

---

<div align="center">

**Built for the Xbox 360 homebrew scene.** ✦

</div>
