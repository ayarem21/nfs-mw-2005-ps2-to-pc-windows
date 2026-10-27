# Development Roadmap — Need for Speed: Most Wanted PC Port

This document outlines the milestones toward a fully playable, native PC port of *Need for Speed: Most Wanted (2005)* (PS2 Black Edition) via static recompilation.

---

## Phase 1: Environment, Toolchain & Code Generation 🟡
- [x] Establish safe repository environment on Drive E: with strict copyright separation (`.gitignore`).
- [x] Configure AI development rules, guidelines, and project conventions.
- [x] Scan and map all 16,488 MIPS R5900 functions in `SLES_538.57` (`config/funcmap.csv`).
- [x] Set up PS2Recomp configuration template (`config/recomp.template.toml`).
- [ ] Compile `ps2_recomp` compiler tool with MSVC 2022 on Windows x64.
- [ ] Run full C++ translation of `SLES_538.57`.
- [ ] Establish initial CMake linking pipeline with `ps2xRuntime`.

---

## Phase 2: Runtime Boot & CRT0 Initialization ⚪
- [ ] Set up EE thread scheduler and hardware registers in `src/nfs_overrides.cpp`.
- [ ] Verify CRT0 register setup and early memory allocations.
- [ ] Map SIF RPC communication (`sceSifInitRpc`, `sceSifSetRpcQueue`, `sceSifRegisterProvider`).
- [ ] Implement initial kernel stub fallbacks (`Exit`, `SleepThread`, `WakeupThread`).
- [ ] Verify execution passes early setup without memory access violations.

---

## Phase 3: Filesystem & Asset Streaming ⚪
- [ ] Implement host filesystem mapping to read extracted disc assets directly.
- [ ] Provide seamless access to `NFS/ZDIR.BIN` (file dictionary) and `NFS/ZZDATA0.BIN`..`ZZDATA3.BIN`.
- [ ] Implement asynchronous CD/DVD read stubs (`sceCdRead`, `sceCdSync`, `sceCdGetDiskType`).
- [ ] Hook EA filesystem streamers for texture packs, car geometry, and audio tracks.

---

## Phase 4: Graphics, GS & Presentation ⚪
- [ ] Host window creation via SDL2 / Windows API with OpenGL / Vulkan backends.
- [ ] Implement GS transfer queues (GIF packet parsing, PATH3 image transfers).
- [ ] VU1 microcode pipeline: ahead-of-time microcode compilation for world geometry and car shaders.
- [ ] Resolution upscaling: support native 1080p / 1440p / 4K rendering without PS2 blur or interlacing.
- [ ] Correct aspect ratio handling (4:3 and true 16:9 widescreen).

---

## Phase 5: Input & Controls ⚪
- [ ] Map DualShock 2 controller packets to modern XInput / DirectInput / SDL2 gamepads.
- [ ] Keyboard & mouse bindings for steering, acceleration, handbrake, and Speedbreaker.
- [ ] Force feedback & rumble support for modern controllers and steering wheels.

---

## Phase 6: Sound & Music ⚪
- [ ] Emulate SPU2 sound synthesis and voice mixing.
- [ ] IOP audio streaming for EA Trax, speech/police radio, and engine sound loops (`IRX281*.BUN`).
- [ ] Multi-channel audio output (stereo / 5.1 surround).

---

## Phase 7: Optimization & High Refresh Rate ⚪
- [ ] Decouple physics / engine updates from 30/60 Hz VBlank locks to support smooth 60 FPS and 120+ FPS.
- [ ] Optimize hot recompiled functions (SIMD vectorization for math/physics).
- [ ] Complete career mode verification and save game validation.
