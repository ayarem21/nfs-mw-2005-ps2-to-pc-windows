# Project Status & Research Log — NFS: Most Wanted (PS2 Recompilation)

**Target:** Native Windows x64 PC Port  
**Source Game:** *Need for Speed: Most Wanted (2005) - Black Edition* (PS2 PAL `SLES-53857`)  
**Base Recompiler:** [PS2Recomp](https://github.com/ran-j/PS2Recomp) (MIPS R5900 static recompilation to C++20)  
**Reference Implementations:** `god-of-war-recomp` (PS2 runtime architecture) & `nfsmw-nx-main` (NFS EAGL engine logic)

---

## 1. Subsystem Status Overview

| Subsystem | Component | Implementation Status | Notes |
|---|---|:---:|---|
| **EE Core** | Static Recompilation | 🟡 In Progress | `.text` analyzed: 16,488 functions mapped in `config/funcmap.csv` |
| **EE Core** | Entry Point Dispatch | 🟡 In Progress | Entry point `0x00436270` mapped in `config/recomp.template.toml` |
| **GS** | Display & Presentation | ⚪ Not Started | Planning OpenGL/Vulkan host window presentation |
| **VU0 / VU1** | Vector Microcode | ⚪ Not Started | `.vutext` (14,976 bytes) and 9 `.DVP.overlay` blocks identified |
| **IOP / RPC** | SIF & Kernel | ⚪ Not Started | Standard PS2 SIF RPC bindings (`sceSifInitRpc`, threads) |
| **Filesystem** | Big Archive / CDVD | ⚪ Not Started | `NFS/ZZDATA0.BIN`..`3.BIN`, `ZDIR.BIN` direct file stream access |
| **Sound** | SPU2 / Streaming | ⚪ Not Started | `IRX281A.BUN` / `IRX281B.BUN` modules, interactive music & SFX |
| **Input** | DualShock 2 / Pad | ⚪ Not Started | Dual analog steering, pressure buttons, rumble via XInput/SDL2 |

*Legend: ✅ Working / Verified | 🔧 In Progress | 🟡 Initialized / Partial | ⚪ Pending*

---

## 2. Research Log & Findings

### [2026-10-27] Initial Project Setup & Binary Analysis
- **ELF Identification:**
  - Filename: `SLES_538.57`
  - Total Size: 4,919,508 bytes
  - Header: ELF 32-bit LSB (Little Endian), MIPS R5900, Entry Point: `0x00436270`
  - Primary Code Segment: `.text` at `0x00100000` (length: 3,926,464 bytes / ~3.74 MB)
- **Function Boundary Detection:**
  - Scanned `.text` using `tools/nfs_elf_analyze.py`.
  - Discovered 11,545 JAL targets and 16,488 total unique function start boundaries (including negative stack allocation frames `addiu $sp, $sp, -imm` and `daddiu $sp, $sp, -imm`).
  - Generated non-overlapping, strictly increasing function table in `config/funcmap.csv`.
- **Game Asset Layout:**
  - Game files are placed under `Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/`.
  - Core archives: `NFS/ZZDATA0.BIN` (1,011 MB), `ZZDATA1.BIN` (998 MB), `ZZDATA2.BIN` (952 MB), `ZZDATA3.BIN` (1,109 MB).
  - Directory index: `NFS/ZDIR.BIN` (35,928 bytes).
  - IOP System: `NFS/IOPRP280.IMG` (269 KB), bundles `IRX281A.BUN` (154 KB), `IRX281B.BUN` (207 KB).

---

## 3. Next Steps
1. Configure and verify local compilation of `ps2_recomp` compiler target against MSVC 2022 on Drive E:.
2. Run initial C++ generation from `SLES_538.57` into `generado/`.
3. Link generated C++ files with `ps2xRuntime` and verify build output.
4. Hook entry point in `src/nfs_overrides.cpp` to monitor initial EE CRT0 initialization.
