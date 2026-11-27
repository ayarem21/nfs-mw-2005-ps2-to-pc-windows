# Development Roadmap — Need for Speed: Most Wanted PC Port

This document outlines the milestones toward a fully playable, native PC port of *Need for Speed: Most Wanted (2005)* (PS2 Black Edition) via static recompilation.

---

## Phase 1: Environment, Toolchain & Code Generation ✅
- [x] Establish safe repository environment on Drive E: with strict copyright separation (`.gitignore`).
- [x] Configure AI development rules, guidelines, and project conventions.
- [x] Scan and map all 16,488 MIPS R5900 functions in `.text` (`tools/nfs_elf_analyze.py`).
- [x] Discover and scan 481 functions in executable Section 14 `.over` (`0x00510680`..`0x00536A08`).
- [x] Generate complete function mapping table (`config/funcmap.csv`) — expanded from 16,969 to 20,474 functions via delay-slot merge, orphan-prologue recovery, and internal thunk/vtable splitting.
- [x] Set up PS2Recomp configuration template (`config/recomp.template.toml`).
- [x] Compile `ps2_recomp` compiler tool with MSVC 2022 on Windows x64.
- [x] Run full C++ translation of both `.text` and `.over` sections into `generado/` (20,567 C++ files).
- [x] Expand guest RDRAM to 64MB (`patches/ps2recomp-ram-64mb.patch`) with top-of-RAM stack relocation to prevent heap collisions during full bundle loading.
- [x] Establish CMake & Ninja linking pipeline with `ps2xRuntime`.
- [x] Implement build speed optimizations: disabled `/GL`, `/LTCG`, and `/OPT:ICF` for fast multi-core compilation.
- [x] Implement incremental codegen patch (`ps2recomp-incremental-codegen.patch`) to preserve timestamps.
- [x] Isolate `nfs_overrides.cpp` from unity batches (`SKIP_UNITY_BUILD_INCLUSION ON`) for 3–5 second rebuild cycles.

---

## Phase 1.5: Symbol Enrichment & Code Identification ✅ (Completed)
- [x] Parse `examples/nfs-mw-recopilations/symbols/PS2/PS2_functions.nothpp` (15,994 symbols).
- [x] Match function virtual addresses with `config/funcmap.csv` using piecewise delta alignment (`0x0`, `+0x148`, `+0x140`).
- [x] Generate enriched funcmap with clean C++ identifiers (`AITrafficManager::*`, `TrackStreamer::*`, `Attrib::Gen::*`, `bTree::*`): 12,355 functions mapped (72.8% coverage).
- [x] Exported `config/funcmap_symbols.csv` and `config/symbols_database.json` for diagnostic traces and decompilation analysis.

---

## Phase 2: Runtime Boot & CRT0 Initialization ✅ (Completed)
- [x] Hook CRT0 entry point (`0x00436270`) and verify register setup.
- [x] Override EA PS2 BIOS syscall table probe (`override_sub_0049A380`).
- [x] Complete all global constructors in `__do_global_ctors_aux` (including `.over` ctor `sub_00532720`).
- [x] Boot into EA engine `main` (`0x0016214C`) and verify memory allocator startup.
- [x] Implement leaf comparator overrides (`override_sub_00161890`, `override_sub_001618B0`) for engine object sorting (`sub_0015C2E0`).
- [x] Diagnose EE Timer 2 interrupt handler (`sub_0049AE78`, INTC 11) and out-of-range dispatch behavior.
- [x] Deploy sparse function table patch (`ps2recomp-sparse-function-table.patch`) to safely intercept null/freed pointers (`0x0`, `0xEEEEEEEE`).
- [x] Complete EE thread scheduler initialization and early IOP RPC handshakes (`sceSifInitRpc`).
- [x] Implement native `override_printf` and `ps2recomp-vfs-stdio.patch` to route game logging to host stdout and eliminate `sub_0015E548` bottleneck.
- [x] Verify execution passes early engine subsystems to start the game loop (`[run:tick] tick=120..3000+`).
- [x] Resolve virtual deallocator wrapper `0x00162A48` (`MemoryPool::Free`), eliminating all guest missing branch target crashes.
- [x] Complete boot progression into EA FEnG UI subsystem with property schema registrations.

---

## Phase 3: Filesystem & Asset Streaming ✅ (Completed / Verified)
- [x] Implement `.disc_layout` manifest and LBA sector serving for seamless `sceCdRead` integration (`patches/ps2recomp-disc-layout.patch`).
- [x] Extract metadata sectors (ISO descriptors, path tables, directory records) into `.disc_meta` (55 sectors).
- [x] Map all 10 disc files (`SLES_538.57`, `SYSTEM.CNF`, `NFS/ZDIR.BIN`, `NFS/ZZDATA0.BIN`..`ZZDATA3.BIN`, `NFS/IRX281*.BUN`) to exact LBNs.
- [x] Unblock EA `bFile` asset loader: replaced mislabeled sound stub `0x0048DDE8` with `RealFile::GetInfoFastByName`, resolving exact LBN and byte sizes.
- [x] Verify game engine runtime loads `NFS/IRX281B.BUN` (361,984 bytes) and `NFS/ZDIR.BIN` (35,928 bytes), allocating buffers and querying chunks (`GLOBAL\GLOBALA.BUN`).
- [x] Reverse-engineered EA chunk hashing: verified all 1,497 archive descriptors use uppercase `DJB2` hashing across `ZZDATA0..3.BIN`.
- [x] Implemented chunk inspection & extraction tool: `tools/zdir_tool.py`.
- [ ] Hook EA filesystem streamers (`TrackStreamer`, `CarStreamer`) for texture packs, car models, and audio banks.

---

## Phase 3.5: Codebase Cleanup & De-crutching (Системне очищення від "костилів") ✅ (Completed)
- [x] Run global prologue audit & merge with strict target pointer preservation (`tools/merge_funcmap_prologs.py`): 515 preambles merged, 29 genuine preambles adjusted, 0 callable targets lost across all 19,959 functions.
- [x] Eliminate 24 obsolete split-bridge overrides from `src/nfs_overrides.cpp` (allowing `eInitEngine`, `JoyLog`, `IRXLoader`, and timers to run 100% natively).
- [x] Add auto-cleanup of obsolete `sub_*` files in `scripts/compilar.ps1` to prevent linking zombie functions.
- [x] Remove obsolete manual branch trampolines in `src/nfs_overrides.cpp`:
  - [x] `override_sub_0031BFB8` (removed dead trampoline).
  - [x] `override_sub_00146CD0` / `override_sub_00146CD8` (unregistered; runs natively in C++).
  - [x] `override_sub_0019E110` (unregistered; runs natively in C++).
- [x] Refactor post-processing regex replacements in `scripts/compilar.ps1`:
  - [x] Replace `sub_00161058` & `sub_00161210` code injection with clean, safe memory pool sentinel initialization (`sanitizePoolFreeList`, `override_sub_00161058`, `override_sub_00161210`).
  - [x] Replace `sub_00153E48` & `sub_00153F28` event queue regex hacks with clean, robust C++ overrides (`override_sub_00153E48`, `override_sub_00153F28`).
  - [x] Migrate `sub_0015A078` & `sub_0015AB48` refcount deletion and event manager null checks to native C++ overrides (`override_sub_0015A078`, `override_sub_0015AB48`).
- [x] Migrate all remaining regex code-injection patches in `scripts/compilar.ps1` to clean C++ overrides in `src/nfs_overrides.cpp` + `$mutexRedirects`:
  - [x] `sub_00161058` → `override_sub_00161058` (`src/nfs_overrides.h` + `$mutexRedirects`, removes regex loop & bounds patches).
  - [x] `sub_00161210` → `override_sub_00161210` (pre-entry & post-lock `sanitizePoolFreeList`, clean unpatched `$gen` file in `$runner`).
  - [x] `sub_002BAEB8` → `override_sub_002BAEB8` (`src/nfs_overrides.h` + `$mutexRedirects`, hardware delay loop bypass in C++).
  - [x] `sub_0015A760` → `override_sub_0015A760` (host-safe observer notification loop guarding poisoned vtables/targets, clean `$gen` file in `$runner`).
- [x] Audit and eliminate dummy return stubs registered in `applyNfsOverrides`:
  - [x] `override_sub_00327B40` / `override_sub_00327B48` (unregistered `0x00327A08`, `0x00327B40`, `0x00327B48` — cleanly split in `funcmap.csv` and running natively).
  - [x] `override_ret1` (removed unused dead code; `0x00328450` already split in `funcmap.csv` and running natively).

---

## Phase 4: Graphics, GS & Presentation 🟡 (Active / In Progress)
- [x] Host window creation via Desktop GLFW / Win32 backend with OpenGL device context.
- [x] GPU hardware detection verified: NVIDIA GeForce RTX 4060 Laptop GPU.
- [x] Presentation pipeline verified: `copyLatchedHostPresentationFrame` and `GSCpuBackend::Present` running at 512x448 @ 60 FPS.
- [x] Vector microcode identified: `.vutext` segment at `0x004BE9C0` (14,976 bytes) and 9 `.DVP.overlay` blocks.
- [x] Engine render dispatcher identified: `sub_0020B2E8` (10,760 bytes) configuring 24 view passes and per-frame flip (`0x0020DAFC`).
- [x] Geometry pass dispatcher prelude resolved (`override_sub_001FE000` chained to `sub_001FE00C`).
- [x] Automated tail-call continuation loop in `dispatchGuestBranch` (`patches/ps2recomp-tailcall-diagnostics.patch`).
- [x] Scene coordination loop & scheduler preemption safety verified (`sub_00314978` / `sub_0031A570` native `$ra` preservation, `eDisplayFrame` #1, `27` GIF packets, `20` GS prims, `20` 512x448 frame uploads).
- [x] Global systematic diagnostic gating (`NFSMW_LOG`, cached `isDiagEnabled()`) in `nfs_overrides` for `[nfsmw-vault]`, `[nfsmw-chunks]`, `[nfsmw-hash]`, and `LookupFile`, eliminating I/O throttling during asset/vault deserialization.
- [x] Continuous 60 FPS video/intro sequence verified: 127 consecutive 512x448 frame uploads (`[frame:upload] idx=30..127`, `tick=7522..7623`), active GS rendering pass and rasterization kicks.
- [x] Root-cause and eliminate texture aliasing artifact (removed `13440 -> 12896` DMA packet alias).
- [x] Eliminate "artifact squares" presentation bug (removed bogus 16-bit candidate override for FBP=0), eliminate diagonal white streak, restore wrapped font glyphs, and render clean authentic EA copyright text ("© 2005 Electronic Arts Inc. All Rights Reserved.") with verified upright glyph quads.
- [x] Advance past initial boot loading / Attrib Vault deserialization into MainLoop (`0x00313740`): eliminated 40s linear scan bottleneck in `StoreRaceList` via $O(1)$ hash indexing (`FindVaultContaining`), successfully exited `InitEngine`, executing 240+ live frames.
- [x] Integrate Scratchpad RAM routing (`0x70000000..0x70004000`) and successfully open first FEng UI screen (`loading_boot.fng`, `screenObj=0x00C77E70`) with active GIF/VIF1 DMA packet submission.
- [x] Resolve FrontEnd vtable dispatch missing targets (`0x001E9738`, `0x001EAD70`, and FEng leaf methods); complete decompress of `FRONTEND\FRONTB.LZC` and instantiate `Loading.fng` (`screenObj=0x022376A0`).
- [x] Eliminate FEng animator keyframe OOM loop freeze in `sub_001E9738` / `sub_001E973C`, continuous 360+ frame rendering (`tick=6960+`).
- [x] Reverse-engineer BootFlow lifecycle: mapped `sBootFlowPAL` (`0x0056E830`), `ScreenFactoryData` (`0x0056F750`), and isolated root cause of `flowState=3` wait lock on missing `MC_Bootup.fng`.
- [x] Unblock sound initialization freeze in `sub_001E7A08` (`SOUND\MixMaps\MAPOUTPUT.mxb`): verified `MAPOUTPUT.mxb` is Little-Endian on disc, removed obsolete `override_sub_001E7A08` / `1EB890` / `1EBA40` stubs and `$mutexRedirects` entry, restoring native MixMap execution without `sub_001E8710` stall.
- [x] Implement cascading auto-advance in `override_sub_00243368` (`cFrontEndManager::PushScreen`): successfully skipped `MC_Bootup.fng`, `LS_EAlogo.fng`, `LS_PSA.fng`, `MW_LS_AttractFMV.fng` via `BootFlowManager::ChangeToNextBootFlowScreen` (`sub_00267A18`) up to `MW_LS_Splash.fng`.
- [x] Successfully push and instantiate `MW_LS_Splash.fng` (`cFrontEndManager::PushScreen` returned `v0=0x00634344`), continuous 60 FPS loop with active EE threads and pad polling.
- [x] GS Framebuffer Presentation & Color Decoding (`patches/ps2recomp-gs-framebuffer-fallback.patch`):
  - Додано масив `knownFramePsmByFbp[512]` у `GS`/`GSPresentationRequest` — сторінки `fbp=0`/`128` більше не декодуються як 16-бітні сині смуги при тимчасовому офскрін-рендерингу в `fbp=404 (PSMCT16S)`.
  - Реалізовано `COLCLAMP` (`state.colclamp & 1u`) та прибрано хардкод `minY_v < 1000.0f` у `GSCpuBackend`.
- [x] GS Texture Upload & 128-Byte Bundle Alignment:
  - Виправлено `MemoryPool::Allocate` (`override_sub_00162258`/`230`) для декодування вирівнювання `(allocFlags >> 6) & 0x1FFC` (`FRONTB.LZC` вирівняно до 128 байт за `0x06348400`, усунено 16-байтний зсув CLUT і текстур).
  - Виправлено системні помилки транслятора й рантайму (`patches/ps2recomp-isa-and-runtime-fixes.patch`: `COP1_S_SQRT`, `MMI_PSLLH/PSRLH/PSRAH`, `PADDUH/PSUBUH`, `PSLLVW/PSRLVW/PSRAVW`, `PABSW/PABSH`, `VU0 VRNEXT/VSQI/VSQD`, 31-bit `rand()`, `FE_TONEAREST` у VU1 XGKICK).
  - Верифіковано чистий рендер копірайту/логотипа (`frame_2..180.bmp`, `nb=33010`) та повної заставки `MW_LS_Splash.fng` (BMW M3 GTR, `frame_238..latest.bmp`, `nb=185370`).
- [x] Splash Screen to Main Menu Transition (`MW_LS_Splash.fng` -> `MainMenu.fng`):
  - Root-caused broken input pipeline: `0x004A6AD8` (`strcmp`) was mistakenly overridden with `override_strncpy` (corrupting the 138 action strings at `0x004EA1D8+` into `"ACTION_F"` during `qsort` at `0x002A3F90`) and Sony newlib `0x004A73C8` (`fflush`) was falsely overridden with `override_strlen`.
  - Fixed `0x004A6AD8u -> override_strcmp` and unregistered `0x004A73C8u`: `InputMapping::ctor` (`0x003004B8`) builds 56 action nodes, `HandleJoy` dispatches START (`0x0800`), `sub_00267A18` skips `MC_Main.fng` and opens `MainMenu.fng` (`pkg=0x060E06B0`, 3D BMW M3 GTR backdrop `nb=185445`).
- [ ] **[NEXT]** Main Menu 2D UI & Interactive Navigation (`MainMenu.fng`):
  - Verify 2D FEng overlay rendering on top of the 3D `MainMenu` backdrop and add DualShock 2 analog pressure byte (`0xFF`) synthesis in `updateNfsPadData` for face buttons (`Cross`/`Circle`/`Triangle`/`Square`).
- [ ] **[NEXT]** Global `funcmap.csv` vtable/prologue split audit & cleanup:
  - Split embedded virtual methods (`0x001E9738`, `0x001EAD70`, `0x00140B18`, `0x001D5230`, etc.) in `config/funcmap.csv` and eliminate redundant C++ duplicates from `src/nfs_overrides.cpp`.
- [ ] Implement GS transfer queues (GIF packet parsing, PATH3 image transfers — частково пов'язано з BLOCKER вище).
- [ ] VU1 microcode pipeline: adapt `tools/vu1/vu1n_gen.py` (from `god-of-war-recomp`) for ahead-of-time microcode compilation of `.vutext` and 9 `.DVP.overlay` blocks.
- [ ] Render Target architecture & Texture Cache: replace 4MB PS2 VRAM model with OpenGL textures/FBOs.
- [ ] Resolution upscaling: support native 1080p / 1440p / 4K rendering without PS2 blur or interlacing.
- [ ] Correct aspect ratio handling (4:3 and true 16:9 widescreen via FOV scaling).

---

## Phase 5: Input & Controls ⚪
- [ ] Implement `libpad2` 18-byte DualShock 2 packet assembler (adapted from `gow_pad2_packet.h`).
- [ ] Map modern XInput / DirectInput / SDL2 gamepads to DualShock 2 buttons, analog sticks, and pressure values.
- [ ] Keyboard & mouse bindings for steering, acceleration, handbrake, and Speedbreaker.
- [ ] Force feedback & rumble support for modern controllers and steering wheels.

---

## Phase 6: Sound & Music 🟡 (Initialized)
- [x] Miniaudio / WASAPI audio device initialized successfully (32-bit float, 48000 Hz, stereo).
- [ ] Emulate SPU2 sound synthesis and voice mixing.
- [ ] IOP audio streaming for EA Trax, speech/police radio, and engine sound loops (`IRX281*.BUN`).
- [ ] Multi-channel audio output (stereo / 5.1 surround).

---

## Phase 7: Optimization, Performance & High Refresh Rate ⚪
- [ ] Decouple physics / engine updates from 30/60 Hz VBlank locks to support smooth 60 FPS and 120+ FPS.
- [ ] Optimize hot recompiled functions (SIMD AVX2 vectorization for matrix math, collisions, and vehicle physics).
- [ ] Benchmark and optimize memory bandwidth: replace heavy guest memory loops with native vector implementations (`memcpy`, `memmove`, `memset`).
- [ ] Complete career mode verification and save game validation.

---

## Continuous Research: Ecosystem Benchmarks & GitHub Recompilation Optimizations 🔍
Conduct regular cross-reference research against state-of-the-art static recompilation projects on GitHub (`god-of-war-recomp`, `spiderman2-recomp`, `jak-project`, `zelda64-recomp`, and NFS reference ports `nfsmw-nx-main`, `nfsc-sw-main`, `nfsu2-sw-main`):

### 1. Build & Toolchain Side (Iteration Speed & Scalability)
- [x] **Fast Incremental Iteration:** Verified 3–4 second rebuilds via `SKIP_UNITY_BUILD_INCLUSION ON` and CMake cache persistence.
- [ ] **Alternative Linkers:** Evaluate `lld-link` (LLVM) or `mold` on Windows as a replacement for MSVC `link.exe` to achieve sub-second final link times.
- [ ] **Compiler Caching (`sccache`):** Benchmark configuring `sccache` with a dedicated NVMe cache directory on Drive `E:\recompile\deps\sccache` for zero-recompile cache hits.
- [ ] **Clang-CL Toolchain:** Test compilation with `clang-cl` to compare compile speed and auto-vectorization capabilities against MSVC.

### 2. Runtime & Game Performance Side (Execution Speed & Modernization)
- [ ] **Asset Streaming Lookahead:** Implement prediction velocity scaling in `TrackStreamer::GetPredictedZone` (as proven in `nfsmw-nx-main`) to eliminate late scenery section arrivals and facade pop-in in sharp corners.
- [ ] **Native CRT Replacements:** Hook high-frequency memory routines (`memset`, `memcpy`, `sprintf`) in `src/nfs_overrides.cpp` to eliminate recompiled software loops and save 10–15% CPU load across engine threads.
- [ ] **VU Microcode Vectorization:** Research how `god-of-war-recomp` and PCSX2 translate VU0/VU1 microcode blocks directly into modern host GPU compute shaders or AVX2 SIMD loops.
- [ ] **IOP/SIF Context Switch Reduction:** Analyze asynchronous RPC batching in open-source PS2 runtimes to minimize thread synchronization overhead during background CDVD streaming.
- [ ] **Widescreen & High Refresh Rate Logic:** Study proven 60+ FPS game patches from PS2 widescreen/60fps archives to isolate the exact EE game variables controlling physics step rates and camera damping.


