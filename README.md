# Need for Speed: Most Wanted (2005) — PS2 Static Recompilation (PC Port)

A native PC port of **Need for Speed: Most Wanted (Black Edition, 2005)** for the PlayStation 2 (`SLES-53857`), built by statically recompiling original MIPS R5900 Emotion Engine machine code to C++20 using [PS2Recomp](https://github.com/ran-j/PS2Recomp).

---

> [!IMPORTANT]
> **This repository contains strictly source code and tools**. It **does not contain any copyrighted game files** (ISO images, the `SLES_538.57` executable, IRX modules, `ZZDATA*.BIN` archives, or audio streams), nor the multi-gigabyte C++ code generated from them. You need **your own legal copy** of the original PS2 game to generate code and play.

---

## How It Works

Instead of emulating the PlayStation 2 console at runtime, this project translates the Emotion Engine binary (`SLES_538.57`) into high-performance native C++20 code:

| Layer | Original PS2 Hardware | Native PC Replacement |
|---|---|---|
| **EE CPU** | 294 MHz MIPS R5900 128-bit Multimedia CPU | Statically recompiled C++ code running on host x86-64 |
| **VU0 / VU1** | Vector Units 0 & 1 | Ahead-of-time (AOT) microcode compilation & host SIMD vector math |
| **GS** | Graphics Synthesizer | Modern OpenGL / Vulkan hardware renderer with resolution scaling |
| **IOP** | I/O Processor (MIPS R3000A) | High-Level Emulation (HLE) services for disc, pad, audio, and memory cards |
| **SPU2 / Audio** | Sound Processing Unit 2 | Native audio engine driven by the game's LIBSD calls |
| **Input** | DualShock 2 | DirectInput, XInput, and SDL2 gamepad & keyboard support |
| **Disc I/O** | 4x DVD-ROM Drive | Direct streaming from extracted host files (`NFS/ZZDATA*.BIN`, `ZDIR.BIN`) |

---

## Repository Structure

```text
nfs-mw-pc/
├── config/                  # Recompiler configuration (recomp.template.toml, funcmap.csv)
├── docs/                    # Technical documentation, STATUS.md, and ROADMAP.md
├── patches/                 # Modular patches applied to upstream PS2Recomp runtime
├── scripts/                 # Windows build and execution scripts (PowerShell)
├── src/                     # Game overrides (nfs_overrides.cpp), native hooks, headers
├── tools/                   # Validation, analysis, and ELF inspection utilities
├── .gitignore               # Strict exclusion of game files and build artifacts
├── .recomp.json             # Recomp project metadata specification
└── README.md                # Project overview and instructions
```

---

## Build Requirements

1. **Windows 10/11 x64**
2. **Visual Studio 2022** (Desktop development with C++)
3. **CMake** (3.20 or newer)
4. **Ninja**
5. **Git**
6. **Python 3.10+**

---

## Quick Start

1. Verify that the extracted PS2 game disc folder is located in the parent directory:
   `../Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/`
2. Check your build environment:
   ```powershell
   ./scripts/check_tools.ps1
   ```
3. Run the full compilation pipeline:
   ```powershell
   ./scripts/build.ps1
   ```
4. Launch the recompiled PC port:
   ```powershell
   ./scripts/run.ps1
   ```

---

## Documentation

- [STATUS.md](docs/STATUS.md) — Research log, verified findings, and component status breakdown.
- [ROADMAP.md](docs/ROADMAP.md) — Step-by-step milestones toward full gameplay.
- [ARCHITECTURE.md](docs/ARCHITECTURE.md) — Technical overview of the recompilation pipeline and subsystems.

- [CURRENT_ISSUE.md](docs/CURRENT_ISSUE.md) — Active blockers and missing evidence.
- [INVESTIGATION_GUIDE.md](docs/INVESTIGATION_GUIDE.md) — Investigation workflow, PAL checks, and planned diagnostic tools.
- [HYPOTHESES.md](docs/HYPOTHESES.md) — Current and refuted hypotheses with evidence.
- [RESEARCH_EXAMPLES.md](docs/RESEARCH_EXAMPLES.md) — Reference projects and externally reported PS2Recomp/PCSX2 issues.
