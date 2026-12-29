# Need for Speed: Most Wanted (2005) — PS2 to PC | Windows x64

🌐 **Language:** [Українська](../README.md) | **English**

**An experimental native Windows x64 port of Need for Speed: Most Wanted (NFSMW, 2005)** based on the PlayStation 2 Black Edition (PAL, `SLES-53857`). The project uses [PS2Recomp](https://github.com/ran-j/PS2Recomp) for static recompilation from MIPS R5900 to C++20 and [paraLLEl-GS](https://github.com/Themaister/parallel-gs) for Vulkan rendering.

**You can explore the interactive 3D menu and launch Quick Race (the car spawns and drives with clean 3D rendering, though races are not yet fully playable due to a freeze after driving forward and missing HUD).** Building the port requires files from your own copy of the game. [Build instructions](#building) · [Test results](STATUS.md) · [Roadmap](ROADMAP.md)

> **⚠️ Legal Disclaimer:**
> This repository contains **only the port's source code, configurations, scripts, and patches**.
> It **does not and will not** contain any copyrighted game files (ISO, `SLES_538.57`, `.BIN`, `.BUN`, `.ZDIR`, `.IRX`, textures, audio, etc.).
> To build and run the port, you **must provide the files from your own legally owned copy** of the PlayStation 2 game (`SLES-53857`, European Black Edition). This project is not affiliated with Electronic Arts Inc. or Sony Interactive Entertainment.

---

## Current Project Status

- Keyboard input works on the *Press Start* screen, in the main menu (`MainMenu.fng`), submenus, and in-race car controls.
- [Menu benchmark](STATUS.md) `20261215T131436Z-29260e77` recorded 445 new IDs in 13.005 seconds (**34.218 IDs/s**).
- **Quick Race (`BootFE → InGame`):** the game enters the race without the `0xC00000FD` host stack overflow (fixed missing `$ra` setup in `bList::Sort` and 3 other overrides) and renders clean 3D textures without rainbow artifacts (fixed `Path3` masked FIFO multi-frame lag in `ps2_memory.cpp`). The car starts and drives.
- **Known in-race issues:** driving forward triggers a `0 FPS` deadlock inside `0x002088A8` (`VRAMView` / VSync flip); the in-race HUD (`Hud_Standard.fng`) does not render yet; cars briefly disappear after the intro cutscene and stream back in. Audio and Memory Card saves remain in progress.
- **Renderer:** GPU-only `GSParallelBackend` (Vulkan / `paraLLEl-GS`) + built-in x86-64/AVX2 **VU1 JIT**.
- **Diagnostics:** an on-screen FPS / frame-time HUD is available in the top-right corner (`F2` to toggle, `NFSMW_FPS_HUD=0` to disable).
- **Detailed reports & plans:** see [STATUS.md](STATUS.md), [CURRENT_ISSUE.md](CURRENT_ISSUE.md), [ROADMAP.md](ROADMAP.md), and [ARCHITECTURE.md](ARCHITECTURE.md).

---

## System Requirements & Prerequisites

- **OS:** Windows 10 / 11 (x64), **PowerShell** (all scripts are `.ps1`).
- **GPU:** Vulkan-capable graphics card with up-to-date drivers.
- **Compiler & Build Toolchain:**
  - Visual Studio 2022 (MSVC C++20, *Desktop development with C++*)
  - CMake & Ninja
  - Git
  - Python 3.11+ (for analysis helpers and run reports)

---

## Preparing Game Files (Required)

Extract the contents of your legal `SLES-53857` copy into **one of the following locations** (detected automatically by the scripts):

1. Next to the repository (in the workspace root):
   ```text
   Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/
   ├── SLES_538.57
   └── NFS/
       ├── ZDIR.BIN
       ├── ZZDATA0.BIN ... ZZDATA3.BIN
       └── ...
   ```
2. Or inside `nfs-mw-pc/game/`:
   ```text
   nfs-mw-pc/game/
   ├── SLES_538.57
   └── NFS/
   ```
3. Or specify paths manually via PowerShell environment variables:
   ```powershell
   $env:NFSMW_ELF = "D:\Games\NFSMW_PS2\SLES_538.57"
   $env:NFSMW_GAME_DIR = "D:\Games\NFSMW_PS2"
   ```

> All listed paths (`game/`, `SLES_*`, `*.BIN`, `*.BUN`, `*.ISO`, etc.) are excluded in [`.gitignore`](../.gitignore) so they are never committed to Git.

---

## Building

Open **PowerShell** in the `nfs-mw-pc` directory and run:

```powershell
# Standard build: clones the pinned PS2Recomp commit, applies patches,
# recompiles SLES_538.57 to C++20, and builds ps2EntryRunner.exe
.\scripts\compilar.ps1
```

Optional flags:
- `.\scripts\compilar.ps1 -ForceRebuild` — force a full rebuild including C++ regeneration.
- `.\scripts\compilar.ps1 -Trazas` — build with extended tracing enabled.

By default, the working build directory is created alongside the repository at `../nfsport/` (override with `$env:NFSMW_WORK`).

---

## Running

```powershell
# Launch the game
.\scripts\ejecutar.ps1
```

Useful launch modes:

```powershell
# Launch with override diagnostic logs ([nfsmw-diag])
.\scripts\ejecutar.ps1 -Diag

# Run a 20-second Main Menu benchmark and save a report under logs/runs/
.\scripts\ejecutar.ps1 -Segundos 20 -MainMenuBenchmark -RecordRun

# Auto-navigate into Quick Race for in-game testing
.\scripts\ejecutar.ps1 -QuickRace -Segundos 70 -RecordRun

# Launch a specific compiled executable
.\scripts\ejecutar.ps1 -ExePath "..\nfsport\...\ps2EntryRunner.exe"
```

### Runtime Environment Variables

| Variable | Default | Description |
|---|---|---|
| `NFSMW_FPS_HUD` | `1` | Show FPS / frame time in the top-right corner (`0` to disable, `F2` to toggle in-game) |
| `NFSMW_DIAG` | `0` | Verbose override diagnostic logs (`1` to enable) |
| `NFSMW_PERF` | `0` | Periodic subsystem telemetry (`[perf:ee-frame]`, `[perf:vu1]`, `[perf:dma]`) |
| `NFSMW_VU1_JIT` | `1` | Hardware x86-64/AVX2 JIT for VU1 (`0` forces interpreter) |

---

## Repository Layout

```text
nfs-mw-pc/
├── config/
│   ├── funcmap.csv              # Function boundary map for SLES-53857
│   ├── funcmap_symbols.csv      # Reference symbol names
│   └── recomp.template.toml     # PS2Recomp configuration template
├── docs/                        # Roadmap, architecture, research log, known stubs
├── patches/                     # Topical patches for PS2Recomp runtime / GS / VU1
├── scripts/                     # PowerShell build (compilar.ps1), run (ejecutar.ps1), and analysis scripts
├── src/
│   └── nfs_overrides.cpp        # Native game function overrides (HLE / optimizations)
├── .gitignore                   # Blocks ROM/ELF/game assets and build artifacts from Git
└── README.md
```

---

## License

The port source code, patches, and scripts in this repository are licensed under the **GNU General Public License v3.0 (GPL-3.0)**, matching the upstream [PS2Recomp](https://github.com/ran-j/PS2Recomp) project (GPLv3).

- Full license text: [GNU GPL v3.0](https://www.gnu.org/licenses/gpl-3.0.html).
- Original *Need for Speed: Most Wanted* game code, assets, and binaries remain the property of their respective copyright holders and are not part of this repository.
