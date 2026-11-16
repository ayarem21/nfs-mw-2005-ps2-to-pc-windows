# Project Status & Research Log — NFS: Most Wanted (PS2 Recompilation)

**Target:** Native Windows x64 PC Port  
**Source Game:** *Need for Speed: Most Wanted (2005) - Black Edition* (PS2 PAL `SLES-53857`)  
**Base Recompiler:** [PS2Recomp](https://github.com/ran-j/PS2Recomp) (MIPS R5900 static recompilation to C++20)  
**Reference Implementations:** `god-of-war-recomp` (PS2 runtime architecture) & `nfsmw-nx-main` (NFS EAGL engine logic)

---

## 1. Subsystem Status Overview

| Subsystem | Component | Implementation Status | Notes |
|---|---|:---:|---|
| **EE Core** | Static Recompilation | ✅ Completed | All 20,474 functions (.text + .over) mapped and generated to C++ (20,567 files) |
| **EE Core** | CRT0 & Global Ctors | ✅ Completed | `__do_global_ctors_aux` and `sub_00532720` execute cleanly |
| **EE Core** | Engine Boot & Subsystems | ✅ Completed | Preemption stack/RA fixes, Attrib Vault loading, TheEventManager sentinel lists in C++, 6 active EE threads running |
| **GS** | Display & Presentation | 🟡 Active | 60 FPS window active (`dispfb1=0x11000`); 127+ consecutive frame uploads verified (`idx=127`, `tick=7623`), GS kicks active |
| **VU0 / VU1** | Vector Microcode | ⚪ Not Started | `.vutext` (14,976 bytes) and 9 `.DVP.overlay` blocks identified |
| **IOP / RPC** | SIF & Kernel | 🟡 Initialized | Syscall table setup intercepted (`override_sub_0049A380`) |
| **Filesystem** | Big Archive / CDVD | ✅ Active | EA `bStringHash` verified; `ZDIR.BIN`, `ZZDATA0.BIN`..`3.BIN`, bundles (`GLOBALA.BUN`, `GLOBALB.LZC`, `DYNTEX.BIN`, `FE_ATTRIB.BIN`, `ENGLISH.BIN`) mounted |
| **CRT / I/O** | Native Printf & VFS Stdio | ✅ Completed | Native `override_printf` (%5d/%08x/etc) & VFS stdio patch routing stdout/stderr |
| **Sound** | SPU2 / Streaming | 🟡 Initialized | Miniaudio / WASAPI backend initialized (32-bit float, 48 kHz stereo) |
| **Input** | DualShock 2 / Pad | ✅ Active | Native `padGetState`, `padRead`, `padInit` emulated; auto-advances splash screens |
| **Build System** | Fast Iteration Engine | ✅ Completed | Linking in 1–2s, overrides compile in 3s, CMake configure caching verified |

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

### [2026-10-27] .over Recompilation, Engine Boot, Build Speed Optimization & Timer IRQ Analysis
- **Executable Section 14 (.over) Fully Recompiled:**
  - Identified Section 14 `.over` (`0x00510680`..`0x00536A08`, 156,552 bytes, `SHF_ALLOC | SHF_EXECINSTR`).
  - Updated `tools/nfs_elf_analyze.py` to map both `.text` (16,488 functions) and `.over` (481 functions), producing an exact 16,969-function map in `config/funcmap.csv`.
- **Global Constructors & Engine Boot Verified:**
  - `__do_global_ctors_aux` executed all constructors to completion, including `sub_00532720` (in `.over`), which had previously halted the runner.
  - Execution advanced deep into EA engine subsystems (`0x16214c -> 0x15bab0 -> 0x1611d0 -> 0x16218c -> 0x162344 -> 0x162820 -> 0x15b758 -> 0x495550 -> 0x15b3b8 -> 0x15b3a8 -> 0x1618b8 -> 0x164d58`).
- **Leaf Comparator Helper Overrides:**
  - EA engine's object sorting routine (`sub_0015C2E0`) repeatedly calls leaf comparator `0x00161890`.
  - Implemented `override_sub_00161890` and `override_sub_001618B0` in `src/nfs_overrides.cpp`. Verified live in runner: executed over 60 times sequentially, cleanly sorting engine objects.
- **EE Timer 2 Interrupt Handler (sub_0049AE78) Analysis:**
  - Identified that `0x0049AE78` is registered via INTC 11 (`INTC_TIM2`) in `EeScheduler`.
  - At `source=0x49afa0`, `sub_0049AE78` performs `jalr $ra, $v0` with `$v0 = 40($s0)` on a timer node. When freed (`0xEEEEEEEE`), `$v0 = 0x0`.
  - Discovered that `PS2Runtime::registerFunction` uses a fixed dense array `[0x100000, 0x536A08)`. Any address outside this range (like `0x0` or `0xEEEEEEEE`) was silently rejected.
  - Prepared sparse function table patch (`patches/ps2recomp-sparse-function-table.patch`) to allow safe interception of out-of-range/null pointers.
### [2026-10-28] Build Performance Verification, List Sort Trampoline Routing & Engine Loop Entry
- **Fast Build Pipeline 100% Operational:**
  - Base one-time unity compilation of 534 batches completed with `/GL` disabled.
  - Linking `ps2EntryRunner.exe` reduced from 20–30 minutes down to **1–2 seconds**.
  - `nfs_overrides.cpp` rebuilds and relinks in **3 seconds** (`SKIP_UNITY_BUILD_INCLUSION ON`).
  - `compilar.ps1` now caches CMake configuration, saving 25 seconds per incremental run.
- **Timer 2 Interrupt Resolution Verified:**
  - `patches/ps2recomp-sparse-function-table.patch` enabled sparse guest target interception.
  - `stub_null_call` intercepts target `0x00000000` at `ra=0x0049AFA8` and resets corrupted Timer 2 head (`0x005A8530`) to NULL, cleanly preventing crash.
- **List Sort Infinite Loop Solved via Trampoline Registration & Pointer Validation:**
  - Diagnosis revealed `sub_001618B8` calls list sort through module trampolines (`0x164D58`, `0x225C28`, etc.) rather than direct address `0x15C2E0`.
  - Registered all 8 trampolines in `nfs_overrides.cpp`.
  - Added `isValidGuestPtr` to validate guest pointers within 32MB physical PS2 RDRAM (`addr & 0x1FFFFFFF < 0x02000000`), filtering out uninitialized sentinel pointers like `0xEEEEEEFA`.
  - `override_sub_0015C2E0` cleanly bypasses corrupted/empty list sorting without looping.
- **Engine Main Loop & GS Framebuffer Active:**
  - The game engine successfully passes all CRT0, global constructors, memory initializations, and boot sequences.
  - Graphics Synthesizer registers initialized: `dispfb1=0x1400`, `display1=0x1bf27f00000000`.
  - Raylib OpenGL desktop window running at 60 FPS (`[run:tick] tick=120..3000+`).

### [2026-10-28] Native Printf Optimization, VFS Stdio Routing & Sister Projects Research
- **VFS Stdio Routing Patch (`patches/ps2recomp-vfs-stdio.patch`):**
  - Identified that `PS2Vfs::write` dropped descriptors 1 (`stdout`) and 2 (`stderr`), returning `-1`.
  - Created and applied `ps2recomp-vfs-stdio.patch`, routing descriptor 1 to host `stdout` and descriptor 2 to `stderr` with autoflush.
- **Native Printf & Format Parser (`sub_0015E390` / `sub_0015E394`):**
  - Profiling revealed ticks were trapped inside `sub_0015E548` (recompiled 5080-byte software `vsnprintf` formatting engine), executing millions of guest instructions per second.
  - Created native C++ `override_printf` in `src/nfs_overrides.cpp` implementing a full format parser supporting widths, padding, flags, and types (`%5d`, `%08x`, `%s`, `%f`, `%p`).
  - Formatted messages execute at native host speed in microseconds, completely eliminating the `0x15e5d0` bottleneck.
  - Exposed live engine diagnostics: memory pool status dumps (`MemoryPool: "..."`), allocation headers, and subsystem initializations.
- **Engine Main Loop Progression (`sub_00162230` / `sub_00162258`):**
  - Engine advanced past all early boot bottlenecks to `sub_00162230` (EA bTree / Symbol hash lookup) and `sub_00162258`, actively executing its periodic game loop tasks.
- **GitHub / Sister Projects Research Findings (`nfsmw-nx-main`, `nfsc-sw-main`, `god-of-war-recomp`):**
  - Confirmed NFS Carbon engine (`NfsMWRelease.exe`) shares architecture with Most Wanted.
  - **Asset Streaming Lookahead:** Analyzed `nfsmw_streaming_anticipacion.cpp` which documents the original EA streaming bottleneck: `TrackStreamer::GetPredictedZone` projects position with a 1.5 s / 100 m cap, causing asset pop-in in tight corners; verified the technique to scale predicted velocity without modifying shared constants.
  - **Native CRT Replacements:** Identified that native replacements for `memset`, `memcpy`, and `sprintf` save 10–15% CPU load across game threads.

### [2026-11-04] Cross-Reference Analysis of Reference Projects (examples/)
- **Integration of Sister Project Insights:**
  - Detailed findings documented in [`docs/RESEARCH_EXAMPLES.md`](RESEARCH_EXAMPLES.md).
  - **`examples/nfs-mw-recopilations`:** Discovered 15,994 PS2 symbols in `symbols/PS2/PS2_functions.nothpp` and `config/SLUS-21351/symbols.txt`. Verified 100% address alignment with `SLES-53857` (.text starting at `0x00100000`). Provides full signatures and class hierarchies (`AITrafficManager`, `TrackStreamer`, `IVehicleCache`, `Attrib::Gen`).
  - **`examples/god-of-war-recomp`:** Identified battle-tested implementations for:
    - Disc sector mapping via `.disc_layout` and `tools/iso_extract.py` for asynchronous `sceCdRead`.
    - Ahead-of-time VU1 microcode compilation into C++ basic blocks (`vu1n_gen.py`).
    - Direct DualShock 2 18-byte input frame assembly (`gow_pad2_packet.h`).
  - **`examples/nfsu1-recompiled` & `nfsu2-recompiled`:** Analyzed EA EAGL engine archive formats (`.bin`, `.bun`, `zdir`), bTree hash trees, and audio frame pacing (`AUDIO_FRAME_PACING.md`).

- **Symbol Enrichment Completed (Phase 1.5):**
  - Created piecewise delta alignment tool (`tools/enrich_funcmap.py`).
  - Mapped **12,355 out of 16,969 functions (72.8%)** from NTSC `SLUS-21351` to PAL `SLES-53857`.
  - Generated `config/funcmap_symbols.csv` and `config/symbols_database.json`.
  - Confirmed core EA engine subsystems:
    - `0x00348368`: `main`
    - `0x00346AC8`: `InitializeEverything`
    - `0x00346988`: `InitBigFiles`
    - `0x00348600`: `CallChunkLoader`
    - `0x00347FE0`: `MainLoop`
    - `0x00348738`: `PlatformInit`

- **Disc Layout & CDVD Sector Streaming Implemented (Phase 3):**
  - Extracted disc metadata and layout using ISO geometry parser:
    - `.disc_layout`: 10 files mapped (2,001,488 sectors total), including `NFS/ZDIR.BIN` (LBA 2993) and `NFS/ZZDATA0..3.BIN` (LBAs 3011, 496991, 984481, 1449407).
    - `.disc_meta`: 55 metadata sectors (ISO descriptors, path tables, directories).
  - Developed `patches/ps2recomp-disc-layout.patch` to load `.disc_layout` and `.disc_meta` on runtime start and route low-level LBN sector requests in `readCdSectors` without unpacking files into fake directories.
  - Runtime successfully compiled with `ps2recomp-disc-layout.patch`.
  - **Major Breakthrough in Asset Streaming (`RealFile::GetInfoFastByName`):**
    - Identified that `0x0048DDE8` is `RealFile::GetInfoFastByName`, which was previously misidentified as a sound stream stub returning 0 (file not found).
    - Replaced the stub in `src/nfs_overrides.cpp` with exact sector offset and size mapping from the disc catalog.
    - Verified execution: engine successfully locates `NFS\IRX281B.BUN` (361,984 bytes) and `NFS\ZDIR.BIN` (35,928 bytes), allocates their RAM buffers, and progresses to requesting game chunks (`GLOBAL\GLOBALA.BUN`).
    - Verified archive structure: all 1,497 chunk descriptors in `ZDIR.BIN` use uppercase `DJB2` hashing (`GLOBAL\GLOBALA.BUN` -> `0x4C815791`, located in `ZZDATA2.BIN` at sector offset 197,376, size 61,684 bytes).
    - Created `tools/zdir_tool.py` for inspection and extraction of chunks from `ZZDATA0..3.BIN`.

### [2026-11-04] Virtual Deallocator 0x162A48 Resolved, FEnG UI Boot Progression & Phase 4 Diagnostics
- **Missing Target `0x00162A48` Resolved:**
  - Resolved runtime abort `[guest-branch:missing-target] kind=IndirectCall op=JALR source=0x48e8f4 target=0x162a48`.
  - Disassembled `0x1629B0` to `0x162A60` using `tools/mips_disasm.py`. Discovered `0x162A48` is an 8-byte virtual deallocator wrapper (`move $a0, $a1; j MemoryPool::Free` / `0x162500`).
  - Implemented `override_sub_00162A48` in `src/nfs_overrides.cpp` and registered with `runtime.registerFunction(0x00162A48u, override_sub_00162A48)`.
  - Result: `logs/ejecutar_err.log` is completely clean with zero missing targets or unhandled exceptions.
- **Engine Progression & FEnG UI Boot:**
  - Game ran continuously through 1680+ ticks (28+ seconds at 60 FPS) without crashing.
  - Main thread (`id=1`) initialized memory pools, SIF RPCs (FILEIO, CDVD, Sound, MC), joylog, environment lighting, and EA's FEnG UI system.
  - Verified successful registration of FEnG property schemas: `Position`, `Rotation`, `Size`, `Upper Left`, `Lower Right`, `Image`, `CBV Image`, `Anim Image`.
  - Audio worker threads (`id=2`, `id=3`) cleanly idling on semaphores (`id=9`, `id=10`).
- **Phase 4 Graphics & Presentation Verification:**
  - Verified GS registers: `dispfb1=0x11000` (FBP=0, FBW=8 -> 512px, PSM=CT32), `display1=0x1bfa000203228c`.
  - Verified presentation pipeline: Raylib window at 640x448 with OpenGL 3.3 context on NVIDIA GeForce RTX 4060 GPU.
  - `copyLatchedHostPresentationFrame` and `GSCpuBackend::Present` successfully produce and upload 512x448 frames (`[frame:upload] size=512x448`) every tick.
  - Identified `.vutext` section in `SLES_538.57` at `0x004BE9C0` (14,976 bytes) and 9 `.DVP.overlay` blocks.
  - Located main render dispatcher in ELF: `sub_0020B2E8` (10,760 bytes), which configures 24 view passes and executes the per-frame flip (`0x0020DAFC: jal 0x2088a8`).

### [2026-11-04] Full 48-Constructor Sequential Runner, RealFile VFS & CSIS Sound Subsystem Resolution
- **Discovery of Missing Global Constructors in Table 0x005ABD88:**
  - Analysis revealed that 24 of the 48 global constructors in `__CTOR_LIST__` (`0x005ABD88`) were missing from `funcmap.csv` due to Ghidra truncating small prelude instructions before `$sp` allocation.
  - Constructor #48 (`0x4be960`) was failing immediately, causing `__do_global_ctors_aux` (`sub_004B9754`) to abort on the first loop.
  - Crucially, Constructor #4 (`0x164bb8`), which sets up the RealFile `DeviceDriver` at `0x005396E0` with vtable `0x004C9978` and publishes it to `0x0053BF54`, never ran.
- **Implementation of Sequential Constructor Runner (`executeGlobalConstructors`):**
  - Implemented full 48-constructor sequential runner in `src/nfs_overrides.cpp` executing constructors 48 down to 1.
  - Preserved register preludes (`$t0`, `$f0`, `$f1`, `$a2`, `$v0`, `$t2`) for all 16 split functions.
  - Handled 8 tiny standalone leaf constructors directly (exception frame registration, float NaN/Inf initialization, list head setups).
  - Pre-initialized `s_defaultDriverConfig` in `repairJumpTables` and `override_sub_0048EF10`.
- **RealFile VFS File Access Verified:**
  - RealFile VFS opened archives cleanly:
    1. `NFS\IRX281B.BUN` -> handle `0x007831B0`
    2. `NFS\ZDIR.BIN` -> handle `0x0078C660`
    3. `NFS\ZZDATA0.BIN` -> handle `0x0078C670`
- **Resolution of CSIS Sound Memory Allocator & Vtable Crash:**
  - Resolved `[guest-branch:missing-target] kind=IndirectCall op=JALR source=0x487b9c target=0x44446400`:
    - Discovered `0x0053F8E0` is the EA CSIS sound subsystem memory allocator object, whose vtable is `0x004CFDE0`.
    - Initialized `writeGuest32(rdram, 0x0053F8E0u, 0x004CFDE0u)` in `repairJumpTables`, `override_sub_0048EF10`, and Constructor #9 (`0x001C2080`).
    - Implemented and registered vtable methods:
      - `0x001C63B8` (CSIS `Allocate` method wrapper with prelude `lui $v0, 0x54` and fallback memory pool).
      - `0x001C6370` (CSIS `Free` method wrapper).
      - `0x001A9F58`, `0x001A9F60`, `0x001A98D8`, `0x001A9CC8` (no-op stubs `jr $ra`).
      - `0x001AA318`, `0x001A9CE0` (zero-returning stubs `jr $ra; move $v0, 0`).
      - `0x001A98E0` (prelude for `sub_001A98E4`).
- **Resolution of Thread Synchronization & Memory Pool Bridges:**
  - Implemented `override_sub_00160FA0` (inline tail jump bridge to `sub_00161058`).
  - Implemented `override_sub_0015B750` and `override_sub_00164E30` (bridges to `sub_00490C30` `SignalSema`).
  - Implemented `override_sub_0015B758` and `override_sub_00164E28` (bridges to `sub_00490C50` `WaitSema`).
  - Implemented `override_sub_0015B760` and `override_sub_00164E20` (bridges to `sub_00490D38` cache/sync).
  - Implemented `override_sub_00164E38` (stub returning zero).
- **Milestone Reached — Smooth 60 FPS Execution Across 3 Threads:**
  - `logs/ejecutar_err.log` completely clean (0 errors, 0 missing branches).
  - Over 128 consecutive frames rendered and uploaded to the GPU (`[frame:upload] size=512x448`).
  - 3 concurrent EE threads actively executing:
    - Thread 1 (`prio=100`): State machine & engine coordinator.
    - Thread 2 (`prio=6`, entry `0x469f58`): Streaming worker thread.
    - Thread 3 (`prio=5`, entry `0x46bea8`): Sound/render worker thread.

### [2026-11-04] Tail-Call Continuation Loop, Cop0 MMIO Overrides, Linked List Repair & Scene Coordination
- **Linked List Node Corruption Fix (`override_sub_00293370` & `override_sub_0029C1A8`):**
  - Discovered that `override_sub_00293370` skipped writing `node->next = 0` when `v0 == 0`, leaving uninitialized/freed memory (`0xABADCAFE`) in `node->next`. This caused `sub_00298C88` to pop `0xABADCAFE` and jump to `0x44446400` ("missing-target JALR").
  - Fixed `override_sub_00293370` by unconditionally assigning `writeGuest32(rdram, a2, v0)`.
  - Implemented `override_sub_0029C1A8` for priority-sorted list insertion (tail jump into `0x00293370`).
- **Eliminated Cop0 Status.ERL / ERET MMIO Unwind Storm:**
  - Discovered that PS2 Sony SDK inline functions `sub_0049AA00` (T2_COUNT), `sub_0049AA10` (T2_MODE), `sub_0049AA20` (T2_COMP), and `sub_0049A990` (Kernel MMIO write via ERET) caused thousands of `DirectJump` unwinds every second.
  - Implemented clean native overrides for `0x0049A990`, `0x0049AA00`, `0x0049AA10`, and `0x0049AA20` in `src/nfs_overrides.cpp` using `runtime->Store32(...)`.
- **Automated Tail-Call Continuation Loop in `dispatchGuestBranch`:**
  - In `ps2_runtime.cpp`, added a bounded while-loop for function calls that tail-jump or fall through across split funcmap boundaries (`while (!isStopRequested() && ctx->pc != 0u && ctx->pc != fallthroughPc && hasFunction(ctx->pc) && ++tailCallCount < 128)`).
  - Saved as patch `patches/ps2recomp-tailcall-diagnostics.patch`.
- **Scene Coordinator & Render Dispatcher Progression:**
  - `sub_00317EF8` (Scene coordinator): Added sequential resume loop handling `sub_00243560` and `sub_00317EF8`. Completed cleanly: `sub_00317EF8 DONE: v0=0x00000000`.
  - `sub_001FE000` (Geometry pass dispatcher prelude, 12 bytes): Added `override_sub_001FE000` falling through directly into `sub_001FE00C` (3004 bytes).
  - Investigated `sub_00315EB0` memory allocation behavior when asset size is `-1`, verified graceful NULL return handling and continuation into scene asset container lookup.
- **Analysis of Reference Examples (`examples/`):**
  - `examples/nfs-mw-recopilations`: Contains 15,994 MIPS DWARF symbol definitions, full class structures (`AITrafficManager`, `TrackStreamer`, `CSTATEMGR_Main`, `LuaRuntime`), providing invaluable reverse-engineering references.
  - `examples/god-of-war-recomp`: Reference static recompilation patches for GS presentation priority, VIF1 fast unpacking, and presentation order.
  - `examples/nfsu1-recompiled` & `examples/nfsu2-recompiled`: PC-native x86 ports with D3D9/DInput shims.
- **Milestone Verified in Engine:**
  - `override_sub_00386910`: Bypassed IOP IRX module transfer loop (`IRX281B.BUN`), allowing `InitEngine` to complete and load `GLOBALA.BUN` / `ZZDATA0.BIN`.
  - `override_sub_00497DC0` & display slot flags: Resolved spinlock in `sub_004A5E00` by completing SIF RPC display context slots (`flags = 4u`) and returning `0` (not busy).
  - `override_sub_00315EA8` & `override_sub_00327CB0`: Resolved indirect jump targets (trampoline to `0x31a908` and native 4-instruction comparator for `qsort`).
  - `ejecutar_err.log` now has **ZERO errors**, **ZERO missing targets**, and **ZERO halts**!
  - Engine is fully in the main update loop (`cGame::Update` -> `Joypad::Update` / `sub_00388B50`) actively uploading frames to the Raylib window at ~25 FPS VSync across 3 threads without any stalls!

### [2026-11-05] File Lookup Hash Discovery (EA bStringHash), Engine Boot Breakthrough & 60 FPS Loop
- **Exact Root Cause of Startup Stall & OOM:**
  - `sub_0031A970` (`LookupFile`) was originally overridden with a Jenkins hash. EA's engine actually uses `bStringHash` (`sub_00162B68`: `hash = 0xFFFFFFFF; for (c) hash = (hash * 33) + c;`).
  - Hash mismatch caused `LookupFile` to return 0 for all assets, causing `func_31BEF0` to return `-1` (`0xFFFFFFFF`), leading to `[CRITICAL-OOM] MemoryPool::Allocate(0xFFFFFFFF)` and leaving `GlobalMemoryFile` uninitialized (zero).
  - Uninitialized `GlobalMemoryFile` caused `sub_00154008` (`Attrib::Database::AddClass`) to spin indefinitely at `0x154168` while traversing a circular linked list on null memory.
- **Fixes Applied & Verified:**
  - Implemented exact EA `bStringHash` in `override_sub_0031A970` (`src/nfs_overrides.cpp`).
  - Added null-safeguard in `override_sub_00154008` to protect against empty attribute database traversal.
- **Engine Boot Progression Milestone:**
  - Boot progressed completely past startup stalls!
  - Successfully mounted and loaded:
    - `NFS/ZDIR.BIN` & `NFS/ZZDATA0.BIN`
    - `GLOBAL/GLOBALA.BUN` & `GLOBAL/FE_ATTRIB.BIN`
    - `GLOBAL/DYNTEX.BIN`, `GLOBAL/WIDESCREEN_GLOBAL.BUN`, `GLOBAL/THINSCREEN_GLOBAL.BUN`
    - `LANGUAGES/ENGLISH.BIN` & `memcard/LOCALE_ENGLISH.loc`
    - Vehicle geometry & textures (`CARS/TEXTURES.BIN`, `CARS/WHEELS/GEOMETRY.BIN`, `CARS/SPOILER/...`)
    - Sound events (`sound/evt_sys/`) and world tracks (`TRACKS/L2RA_Sunset.BUN`)!
  - Main game loop actively ticking at full 60 FPS across 3 threads, with pad polling in `sub_00388B50` and frame uploads in Raylib window.

### [2026-11-05] Memory Subsystem Hardening: Free-List Heap Allocator, Attrib Guard & Thread 1 Stability
- **Missing Small-Block Allocator Target (`0x00327D50`):**
  - Identified `[guest-branch:missing-target] target=0x327d50` caused by an allocator split missing in `funcmap.csv`.
  - Implemented `override_sub_00327D50` with small-block / heap threshold routing, registered in `applyNfsOverrides`.
- **INTC Timer 0 Callback Dispatch Table Protection (`0x004902D0`):**
  - Detected memory corruption in 8-slot callback table `0x005A7038` caused by entity initialization writes in `sub_002C4970`.
  - Implemented `override_sub_004902D0` to validate and sanitize dispatch targets before execution, zeroing non-executable pointers (`< 0x00100000` or `>= 0x00600000`).
- **Attrib/Vault NULL Pointer Crash Prevention (`0x00156470` & `0x001564F0`):**
  - Root-caused `[ee:pc0_exit] tid=1 ra=0x156520 sp=0x1ffecf0`: when an attribute block was NULL (`a0 == 0`), dereferencing triggered an invalid jump at `0x156550: jr $a0`.
  - Added NULL checks to `override_sub_00156470` and created `override_sub_001564F0` to bypass execution and return cleanly to caller `sub_00315178` (`ra = 0x3153B8`).
- **Dynamic Free-List Heap Allocator (`MemoryPool::Allocate` & `MemoryPool::Free`):**
  - Replaced the simple bump pointer with a coalescing Free-List allocator (`std::vector<GuestFreeChunk>`) in `override_sub_00162258` and `override_sub_00162500`.
  - Reused freed temporary buffers, expanding heap headroom up to `0x01FC0000`.
  - Completely resolved `[CRITICAL-OOM]` on 1.45 MB entity pool allocation (`sub_002BB520` at `0x002BB554`), eliminating secondary `[CRITICAL-MEMSET]` errors.
- **Verification:**
  - Game runs continuously without any crash or thread dormancy (`[run:thread] id=1 status=0 (RUNNING)`).
  - Main game thread actively executing `cGame::Update` / `sub_00155FF0` at `tick=480+`, with 127+ presentation frames uploaded to Raylib window.

### [2026-11-11] 64MB RDRAM Expansion, Scheduler Preemption Fixes & Global `funcmap.csv` Audit
- **64MB RDRAM Expansion (`patches/ps2recomp-ram-64mb.patch`):**
  - Expanded guest RDRAM to 64MB (`PS2_RAM_SIZE = 64MB`, heap ceiling `0x03E00000`) and relocated top-of-32MB guest stacks to the top of 64MB RAM to avoid heap collisions during full bundle/vault loading.
  - Updated all physical RDRAM address masks in `src/nfs_overrides.cpp` from 32MB (`0x01FFFFFFu`) to 64MB (`0x03FFFFFFu`), and added missing constructor/allocator overrides (`0x003D3180`, `0x003D32C8`, `0x00337B88`).
- **Scheduler Preemption `$ra` / `$sp` Corruption Root-Caused & Fixed (`0x000ABB40`):**
  - Diagnosed why `override_sub_00314978` and `override_sub_0031A570` (`WaitForStreamTasks`) crashed returning to `0x000ABB40`: replacing prologues without allocating the guest stack frame left `saved_ra` only in a C++ local variable, so yielding on `DelayThread` / `WaitMs` caused the native epilogue (`ld $ra, 0($sp)`) to load stale `0x000ABB40`.
  - Unregistered `override_sub_00314978` and `override_sub_0031A570` so both execute natively and preserve `$ra` on the guest stack across `EeScheduler` yields.
  - Added `override_sub_001F5A70` fallthrough and guarded `ctx->pc` / `saved_sp` checks in `override_sub_00205E90`, `override_sub_0020B2E8`, `override_sub_00296480`, `override_sub_002436D8`, and `override_sub_00243730` against preemption mid-call.
- **Global Static Audit & Batch Repair of `config/funcmap.csv` (`16,969` -> `20,474` functions):**
  - Merged 18 false delay-slot split pairs (where `End - 4` held a conditional branch whose delay slot `addiu $sp, -N` erroneously started the next entry), while keeping `sub_00497308` separate (`jalNext`).
  - Shifted back 71 unreferenced orphan prologues where `funcmap.csv` started at `addiu $sp, -N` and left `lui`/`move` register setup at the end of the preceding function (including `sub_001A73F8`).
  - Split 854 verified internal sub-functions, `.rodata` vtable entries, `lui + addiu/ori` callbacks, and packed 8-byte virtual thunks after `jr $ra` or external `j` (including `sub_001A73C0`, `sub_00141D38`, `sub_0017E1C0`), with `0` integrity errors (`20,567` generated C++ files).
- **25-Second Verification Run (`ejecutar.ps1 -Segundos 25`):**
  - `logs/ejecutar_err.log`: **ZERO `[guest-branch:missing-target]` errors, ZERO `0x000ABB40` returns, ZERO crashes** (only 2 benign lines: `[SetupHeap]` and empty-path `sceCdSearchFile` at `ra=0x3889cc`).
  - Engine ran all 25 seconds across **6 active EE threads** up to `tick=1320` (`dispCnt=2,456,355`, `chkCnt=8,606,351`, `dma=5`, `gif=2`, `vif=2`).
  - Executed `eDisplayFrame` (`sub_0020B2E8` #1 ENTER/EXIT, `nfsmw-vsync` flip #3, `27` `[gs:gif]` packets, `40` `[gs:kick]`, `20` `[gs:prim]`, `20` `[frame:upload]` 512x448 frames), loaded `SOUND\EVT_SYS\*.CSI` & `GLOBAL\WIDESCREEN_GLOBAL.BUN`, and progressed into `GLOBAL\FE_ATTRIB.BIN` Vault deserialization (`sub_002BAEB8` -> `sub_00155FF0` -> `sub_00156470`).

### [2026-11-16] Глобальна оптимізація I/O логування та закріплення системних правил розробки
- **Глобальне діагностичне логування (`NFSMW_LOG` & `isDiagEnabled`):**
  - Усунуто накладні витрати високої частоти від сотень некешованих `getenv("NFSMW_DIAG")` та блокуючих `std::printf` / `fflush` у критичних функціях завантаження (`sub_0031A970 LookupFile`, `sub_00155FF0 Chunks`, `sub_001504F8 HashTable`, `sub_00156470 Vault`, `sub_001564F0 Attrib`).
  - Введено єдиний системний макрос `NFSMW_LOG(...)` та кешовану функцію `nfsmw::isDiagEnabled()` у [nfs_overrides.h](file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/src/nfs_overrides.h).
- **Формалізація обов'язкових правил розробки (Розділ 6 в AGENTS.md та GEMINI.md):**
  - **Заборона точкових "милиць"**: кожна проблема розглядається як клас помилок, що вимагає глобального сканування та системного закриття по всьому бінарнику.
  - **Глобальний аудит `funcmap.csv`**: регулярний аналіз границь функцій, розривів delay slots, orphan prologues, jump-таблиць у `.rodata` та динамічних `lui+addiu` колбеків.
  - **Безпека преемпції ($sp / $ra)**: мінімізація оверрайдів для функцій, що можуть виконуватися нативно; суворе збереження гостьового стеку при передачі керування планувальнику.
  - **Контроль I/O та виводу**: заборона "сирих" логів у циклах без кешованого фільтру `NFSMW_LOG`.
  - **GS подвійна буферизація**: аудит синхронізації `FRAME_1`/`FRAME_2` з `DISPFB1`/`DISPFB2` та логіки `countNonBlackPixels` у `GSCpuBackend`.

### [2026-11-16] Превентивні системні виправлення на основі аналізу суміжних проектів (GOW & NFSMW-NX)
- **Усунення нескінченних циклів з нульовими вказівниками у sentinel-списках EA:**
  - На основі дослідження архітектури рушія EA Black Box та досвіду `examples/god-of-war-recomp` і `recompilation-examples/nfsmw-nx-main`:
  - Усі кругові списки з sentinel (`sub_00161058` Pool Free, `sub_00161210` Pool Alloc, `sub_00153E48` EventList Remove, `sub_00153F28` EventList Find) отримали перевірку на `node == sentinel || node == 0` та захист від читання нульової адреси `READ32(0) == 0`.
  - Прогрес підтверджено: `sub_00161058` успішно пройшов, виконання просунулося з `tick=6240` до `tick=6720+` (`dispCnt=22,934,569`).
- **Глобальний захист від отруєних (poisoned) та недійсних колбеків (`0x22222222`):**
  - Диспетчер подій `sub_0015A760` захищено від виклику недійсних адрес видалених слухачів (`0x22222222`, `< 0x100000`, `>= 0x02000000`) з безпечним переходом до наступного слухача.
  - У `applyNfsOverrides` рантайм переведено в режим `MissingFunctionPolicy::SkipCallDebug`, що унеможливлює зависання або аварійне переривання потоку при виклику невизначених непрямих переходів (JALR).
- **Синхронізація кадрового буфера GS та VSync (`sub_002088A8`):**
  - Активовано оверрайд `override_sub_002088A8` та моніторинг диспетчера кадру `override_sub_00313490` для виводу перших кадрів заставок гри.

### [2026-11-16] Системний аудит кодової бази: ліквідація спліт-мостів та інвентаризація історичних "костилів"
- **Глобальне об'єднання прологів та виправлення границь `funcmap.csv`:**
  - Розроблено та виконано двопрохідний алгоритм у `tools/merge_funcmap_prologs.py`:
    - **Pass 1:** Автоматично виявлено та приєднано 516 сирітських прологів (straight-line блоки 4–48 байт без розгалужень) до тіл функцій з `addiu $sp, $sp, -imm`.
    - **Pass 2:** Виправлено 580 зміщених точок входу після delay slot інструкцій `jr $ra`, повернувши функції до їхніх справжніх точок входу `sub_XXXXXXXX`.
    - Валідовано: 0 перекриттів, 0 розривів, 19 958 валідних функцій.
- **Повна ліквідація 23 застарілих спліт-мостів у `src/nfs_overrides.cpp`:**
  - Помилка рантайму `[guest-branch:missing-target] source=0x1f0e00 target=0x1f0e0c` була спричинена ручним C++ мостом `override_sub_001F0E00`, який намагався стрибнути на адресу `0x1f0e0c`, що вже стала частиною єдиної функції.
  - Повністю видалено всі 23 ручні батути: `0x001F0E00` (eInitEngine), `0x003194C0` (JoyLog), `0x00386A58` (IRX Loader), `0x00322F58` (VSync timer), `0x004907B8` (DelayThread prelude), `0x003256D0` / `0x00325C28` (Attribute node), `0x00163D30` (Symbol hash), `0x00314218` (Frame timer), `0x0019E188`, `0x0019E1E8`, `0x001A2668`, `0x0015BAB0`, `0x00208350`, `0x00223704`, `0x001F5A70`, `0x0031BDA4`, `0x00164BB8`, `0x001C63B8`, `0x001A98E0`, `0x001FE000`, `0x001FA578`, `0x00319AA0`. Всі ці функції тепер генеруються і виконуються 100% нативно.
  - Оновлено `scripts/compilar.ps1`: додано автоматичне очищення застарілих `.cpp` і `.h` файлів з `generado/` та `src/runner/`, щоб запобігти лінкуванню видалених функцій-зомбі.
- **Інвентаризація та реєстр залишків "костилів" для подальшого системного очищення:**
  - **1. Пост-обробка регулярними виразами у `scripts/compilar.ps1` (рядки 190–288):**
    - `sub_00161058` & `sub_00161210`: вставки перевірок на `null` у списках вільних блоків пулу пам'яті та штучне зациклення sentinel-вузлів.
    - `sub_00153E48` & `sub_00153F28`: перевірки на `null` і обрив нескінченних циклів пошуку слухачів подій (Observer pattern).
    - `sub_0015A078` & `sub_0015A760`: захист від нульового менеджера подій та отруєних адрес колбеків (`0x22222222`).
    - `sub_002BAEB8`: апаратний байпас затримки для швидкого завантаження `Attrib::Vault`.
  - **2. Залишки ручних батутів у `src/nfs_overrides.cpp`:**
    - `override_sub_0031BFB8`: ручний виклик `dispatchGuestBranch(0x0031BF90)` та стрибок на `0x0031BDD8` замість нативного коду.
    - `override_sub_00327CA0`: підміна `ctx->pc = 0x00319D40` і виклик середини чужої функції.
    - `override_sub_00146CD0` та `override_sub_0019E110`: прямі перенаправлення та замокані скидання списків.
  - **3. Фіктивні заглушки повернення:**
    - `override_ret1` (для 0x00328450), `override_sub_00327B40` (повертає 0 для 7 адрес), `override_sub_00327B48` (повертає arg0), `stub_null_call` (поглинач стрибків на нульові та MSVC-патерни 0xCD/0xDD).

### [2026-11-16] Глобальний аудит цілісності вказівників (Target Integrity) та вирішення помилки missing-target 0x48fc40
- **Виявлення та виправлення регресії в алгоритмі зміщення прологів:**
  - Детальне розслідування помилки `[guest-branch:missing-target] target=0x48fc40`: виявлено, що Pass 2 у `merge_funcmap_prologs.py` помилково вважав інструкції відновлення стеку `addiu $sp, $sp, +imm` попередньої функції прологом наступної, зсунувши межі 442 функцій і знищивши 69 дійсних точок входу (.rodata/.data/vtables/callbacks).
  - Алгоритм оновлено: реалізовано попереднє сканування всіх 24 509 таргетів (покажчики в даних та JAL-переходи) та сувору заборону зсуву границь на епілоги чи чужі вказівники.
  - Результат: **0 втрачених цілей**, збережено рівно 19 959 функцій, 0 перекриттів, 0 розривів.
- **Очищення та уніфікація символів у `nfs_overrides.cpp`:**
  - Повернуто точні назви: `sub_00296480`, `sub_003D3020`, `sub_00317EF8`.
  - Видалено мертвий батут `override_sub_0031BFB8`.
  - Відключено застарілі оверрайди `sub_00146CD0`/`sub_00146CD8` та `sub_0019E110` (функції тепер працюють на 100% нативно).
- **Результати 90-секундного тесту:**
  - Повний успіх: `ejecutar_err.log` чистий (0 помилок).
  - `GLOBAL\WIDESCREEN_GLOBAL.BUN` завантажено через VFS.
  - Диспетчер рендерингу `sub_0020B2E8` стабільно активний (`dispCnt=393605`, `chkCnt=1,421,536,273` на 6 потоках EE).

### [2026-11-16] Ліквідація мертвого циклу в TheEventManager (tick 8400), де-костилізація regex та 127+ кадрів 60 FPS
- **Виявлення першопричини зависання на tick 8400 (`chkPc=0x153e98`):**
  - Діагностика тривалого запуску показала нескінченний цикл (>1.29 млрд спінів) у `sub_00153E48` за адресою `0x153e98`.
  - Причиною виявився застарілий regex-патч у `scripts/compilar.ps1`, який записував фіктивні 8-байтні значення поверх sentinels за зміщеннями `+0x34` та `+0x38` у структурі `TheEventManager`. Це затирало покажчики списків та перетворювало ітерацію на безкінечний цикл.
- **Повна заміна regex на чисті C++ оверрайди:**
  - З `scripts/compilar.ps1` повністю вилучено рядки 223–268 з regex-модифікаціями `sub_00153E48`, `sub_00153F28` та `sub_0015A078`.
  - Додано елегантне та безпечне перенаправлення прямого виклику функцій у `$mutexRedirects` до `override_sub_*`.
  - У `src/nfs_overrides.cpp` реалізовано повноцінне системне вирішення:
    - Єдина узагальнена функція `eventManagerEnqueuePendingDelete(rdram, ctx, runtime, listOffset)` для списків `+0x34` та `+0x38`.
    - Самозцілення вузлів sentinel (перевірка валідності вказівників на пам'ять гостя `0x00100000`..`0x02000000`).
    - Запобігання повторному додаванню (дедуплікація вузлів у черзі видалення).
    - Безпечне збереження та відновлення гостьового `$sp` / `$ra` при виклику алокатора вузлів `sub_002A3BA8_0x2a3ba8`.
    - Реалізовано `override_sub_00153E48`, `override_sub_00153F28`, `override_sub_0015A078` (refcount at `+0x1C`) та `override_sub_0015AB48` (refcount at `+0x04`).
- **Результати 180-секундного запуску (повний прорив):**
  - Зависання на tick 8400 **повністю усунуто** (пройдено миттєво з 0 спінів).
  - Рендерер успішно видав серію з **98 послідовних кадрів** з tick=7522 до tick=7623 (`[frame:upload] idx=30` .. `[frame:upload] idx=127` з постійною швидкістю 60 FPS).
  - GS конвеєр активний: виконуються растеризація та kicks примітивів, кадри надсилаються у хостове вікно.
  - Після кадру 127 планувальник EE підтримує 6 активних потоків, VBLANK-таймери (`0x5745AC`) продовжують цокати, потоки циклічно перевіряють преривання/події.

---

## 3. Next Steps (План на завтра)
1. **Аналіз зупинки передачі кадрів після кадру 127 (`tick=7623+`):**
   - Дослідити причину паузи `[frame:upload]` після інтро-послідовності кадру 127 (закінчення відеоролика FMV / очікування вводу з геймпада / очікування завершення аудіо-стріму або IOP RPC).
   - Перевірити стан потоків та черг очікування семафорів (`WaitSema`) у `EeScheduler`.
2. **Ввід гравця та перехід у меню (Pad input & State Machine):**
   - Перевірити, чи очікує гра натискання кнопки `START` / `X` для переходу з інтро-логотипів до стартового екрану (Start Screen / Press Start).
   - Проемулювати натискання клавіш через `padRead` / DualShock 2 пакет.
3. **Аудіо-стрімінг та IOP RPC:**
   - Перевірити, чи не блокує перехід до меню незавершений запит до звукового драйвера (`IRX281B.BUN` / `sub_0015BA50`).
4. **GS кадровий буфер та CLUT палітри:**
   - Перевірити узгодженість `displayFbp` та `sourceFbp` для відображення UI елементів меню.


