# Guide for Agents and Collaborators — NFS Most Wanted PS2 Recompilation

A native PC port of *Need for Speed: Most Wanted (2005)* (PS2, European Black Edition, `SLES-53857`) built by statically recompiling MIPS R5900 Emotion Engine code to C++20 using [PS2Recomp](https://github.com/ran-j/PS2Recomp).

This repository contains **strictly source code**, build configurations, scripts, and patches. Game assets, copyrighted binaries, and generated multi-gigabyte C++ code remain outside version control (see `.gitignore`).

---

## 1. Environment & Local Configuration

- **Local Machine Overrides**: If working on a specific developer workstation, refer to `AGENTS.local.md` (git-ignored) for local environment paths, toolchain overrides, and machine-specific safety constraints.
- **Workspace Boundary Policy**: Never exit or write outside the current workspace session directory (`e:/recompile/ps2/need for speed most wanted`) without explicit user permission. All working directories (`nfsport/`) must reside inside the workspace.
- **Shell & Tooling Policy**: Strictly use **PowerShell (`.ps1`)** for all scripts, runners, and commands. Do not use `cmd.exe` or `.bat`/`.cmd` files.
- **Git Push Protection**: Always require explicit user confirmation before executing any `git push` command.
- **Language Policy**: Communicate with the project owner in Ukrainian; all repository markdown documentation (`.md`) must be written in English.

---

## 2. Repository Layout & File Locations

| Change / Component | Location |
|---|---|
| Game function overrides, native hooks, diagnostics | `src/nfs_overrides.cpp` (`applyNfsOverrides`) |
| Game engine header files and native data structures | `src/*.h` |
| PS2Recomp runtime / IOP / GS / VU patches | `patches/ps2recomp-*.patch` |
| ELF function map (Name, Start, End, Size) | `config/funcmap.csv` |
| PS2Recomp configuration template | `config/recomp.template.toml` |
| Build, execution, and verification scripts | `scripts/` |
| Port status and research investigation journal | `docs/STATUS.md` |
| Development milestones and upcoming roadmap | `docs/ROADMAP.md` |
| Technical architecture and pipeline documentation | `docs/ARCHITECTURE.md` |
| Configuration validators and analysis tools | `tools/` |

---

## 3. Working with PS2Recomp Patches (`patches/`)

- Patches are applied cleanly over the pinned PS2Recomp commit using `git apply --ignore-whitespace`.
- Principle: **one patch per topic/subsystem** (e.g., timings, IOP RPC, GS presentation, audio streaming).
- Every patch must be added to the build sequence in `scripts/compilar.ps1`.
- Any code modified in PS2Recomp must be annotated with: `// NFSMW-Port: <description>`.

---

## 4. Function Interception & Hooks (`src/nfs_overrides.cpp`)

- Handlers are registered via `applyNfsOverrides(PS2Runtime& runtime)` using `runtime.replaceFunction(guestAddr, handler)`.
- If a function is not fully replaced, call into the original recompiled code through `ctx->pc` or the function lookup table.
- Diagnostics are toggled via environment variables (e.g. `NFSMW_DIAG=1`) and prefixed with tag `[nfsmw-diag]`.

---

## 5. Game Assets & Legal Constraints

- Never commit copyrighted game files to git:
  - Disc images: `*.iso`, `*.bin`, `*.img`.
  - Game archives: `*.bun`, `*.zdir`, `NFS/ZZDATA*.BIN`.
  - PS2 binary modules: `SLES_*`, `SLUS_*`, `SYSTEM.CNF`, `*.irx`.
  - Intermediate recompilation C++ outputs: `generado/`, `build/`, `out/`, `trozos/`, `logs/`.
- The original PS2 game ROM is placed locally at:
  `../Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/`
- Build scripts automatically reference this external folder without copying game data into the source repository.
