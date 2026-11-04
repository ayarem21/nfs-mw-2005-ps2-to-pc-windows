# Architecture & Technical Design — NFS: Most Wanted PC Port

This document details the architectural layout, components, and recompilation pipeline for the native PC port of *Need for Speed: Most Wanted (2005)*.

---

## 1. High-Level Architecture

Unlike standard emulation, which interprets or dynamically recompiles (JIT) instructions at runtime with substantial overhead, **static recompilation** translates the entire MIPS R5900 Emotion Engine binary into native C++ ahead of time:

```text
[Original PS2 ELF: SLES_538.57]
              │
              ▼
   [PS2Recomp Static Translator]
              │
              ├── Analyzes functions, branches, delay slots
              ├── Generates readable, optimized C++20 code
              │
              ▼
[Generated C++ Sources (generado/)] ────┐
                                        │
[NFS Overrides (src/nfs_overrides.cpp)] ├──► [MSVC / Clang Compiler] ──► [Native nfs_mw.exe (PC)]
                                        │
[PS2Recomp Runtime (ps2xRuntime)] ──────┘
```

---

## 2. PS2 Hardware Replacement Layers

| Layer | Original PS2 Functionality | PC Port Implementation |
|---|---|---|
| **EE Core** | 294 MHz MIPS R5900 128-bit Multimedia CPU | Recompiled C++ functions running natively on host x86-64 CPU |
| **VU0** | Coprocessor 2 (vector math / matrix transforms) | Translated inline to host SIMD (SSE/AVX) and C++ vector math |
| **VU1** | Vector Unit 1 (geometry generation & microcode) | Microcode translated ahead-of-time (AOT) to C++ and host GPU shaders |
| **GS** | Graphics Synthesizer (VRAM, rasterizer, blending) | Modern OpenGL / Vulkan renderer with host GPU texture mapping |
| **IOP** | I/O Processor (MIPS R3000A at 36.8 MHz) | Native C++ HLE service dispatch for CDVD, Pad, Memory Card, SPU2 |
| **SPU2** | Sound Processing Unit 2 (48 channels, PCM) | Modern audio backend (SDL Audio / WASAPI / OpenAL) driven by LIBSD |
| **Disc I/O** | 4x DVD-ROM drive | Direct streaming from host filesystem (`NFS/ZZDATA*.BIN`, `ZDIR.BIN`) |

---

## 3. Function Overrides & Hooking System (`src/nfs_overrides.cpp`)

The port uses a non-intrusive override mechanism:
1. Recompiled game code calls other recompiled functions via direct calls or lookup tables.
2. At startup, `applyNfsOverrides(PS2Runtime& runtime)` registers targeted function replacements:
   ```cpp
   runtime.replaceFunction(guestAddress, customNativeHandler);
   ```
3. Handlers can inspect parameters, modify game state, log diagnostics, or bypass problematic loops (such as hardware busy-wait loops or missing IOP hardware interrupts).

---

## 4. PS2Recomp Patch System (`patches/`)

To keep changes to the upstream PS2Recomp engine modular and maintainable:
- All modifications to `PS2Recomp/` (runtime, compiler, IOP) are captured as standalone git patches (`patches/*.patch`).
- During compilation, `scripts/compilar.ps1` applies each patch cleanly over the pinned PS2Recomp commit using `git apply --ignore-whitespace`.
- Every change in a patch is tagged with `// NFSMW-Port: <description>`.

---

## 5. Memory Management & Address Space

The PS2 Emotion Engine operates with 32 MB of main RDRAM mapped from `0x00000000` to `0x01FFFFFF`.
- The port allocates a contiguous 32 MB host buffer (`rdram`).
- Guest addresses are masked using `addr & 0x01FFFFFFu` to ensure full memory safety and avoid out-of-bounds page faults.
- Fast inline accessors (`readGuest32`, `writeGuest32`) provide type-safe interaction between native C++ and recompiled game structures.

---

## 6. Build Performance & Iteration Architecture

Recompiling a large PS2 game produces over 16,000 translation units. Without optimization, linking times can exceed 20–30 minutes per iteration. The port employs a 3-layer acceleration strategy:

1. **Incremental Code Generation (`ps2recomp-incremental-codegen.patch`):**
   - The recompilation compiler checks if newly generated C++ file content matches the existing file byte-for-byte.
   - If identical, the write is skipped, preserving file modification timestamps and preventing Ninja from invalidating thousands of compiled `.obj` files.
2. **Fast Linking & Disabled Whole-Program Optimization (`ps2recomp-fast-link.patch`):**
   - MSVC compiler flags `/GL` (Whole Program Optimization), `/LTCG` (Link-Time Code Generation), and `/OPT:ICF` (Identical COMDAT Folding) are disabled in `ReleaseMode.cmake`.
   - All translation units compile to native machine code in parallel across all CPU cores, allowing `link.exe` to finish linking in seconds rather than performing whole-program analysis on 16,970 symbols.
3. **Unity Build Isolation (`SKIP_UNITY_BUILD_INCLUSION ON`):**
   - `nfs_overrides.cpp` is excluded from the 534 generated unity batches via CMake source properties.
   - Modifying game overrides recompiles strictly 1 translation unit, reducing subsequent iteration cycles to **3–5 seconds**.

---

## 7. Dual Executable Sections & Sparse Function Dispatch

### Section 14 (`.over`) Handling
Unlike standard PS2 ELFs with a single `.text` executable section, *Need for Speed: Most Wanted* contains a secondary executable section:
- **`.text`**: `0x00100000`..`0x004BD3C0` (16,488 functions) — engine core, CRT0, middleware.
- **`.over`**: `0x00510680`..`0x00536A08` (481 functions, 156,552 bytes) — global constructors, overlay routines, physics helpers.
The ELF scanner (`tools/nfs_elf_analyze.py`) analyzes both segments, producing an exact 16,969-function mapping.

### Sparse Function Table
The upstream PS2Recomp runtime stores functions in a dense flat array `g_ps2RecompiledFunctionTable` covering `[tableBase, tableEnd)`.
- Non-dense guest targets (such as NULL calls `0x00000000`, poison markers `0xEEEEEEEE`, or stubs outside the main table) are handled through a sparse fallback map (`g_sparseOverrides`).
- Unhandled indirect branches can be routed via `MissingFunctionPolicy::SkipCallDebug`, enabling non-fatal diagnostics and uninterrupted engine boot.

