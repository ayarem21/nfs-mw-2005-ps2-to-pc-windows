# Development Roadmap — Need for Speed: Most Wanted PC Port

This document outlines the milestones toward a fully playable, native PC port of *Need for Speed: Most Wanted (2005)* (PS2 Black Edition) via static recompilation.

Актуальні докази й спростування: [HYPOTHESES.md](HYPOTHESES.md). Ранні завершені пункти описують історичні етапи, не гарантують повноту сучасного runtime. Критерії наступних інструментів: [INVESTIGATION_GUIDE.md](INVESTIGATION_GUIDE.md).

## Інструменти для відтворюваного дослідження (2026-12-01)

- [x] Відділити поточний стан від спростованих припущень; створити текстовий реєстр гіпотез і каталог зовнішніх випадків.
- [ ] **P1 — контекст адреси:** додати до `query_func.py` походження/упевненість символу, активні override/redirect, докази й окремі динамічні зв'язки. Машинозчитуваний реєстр ще не реалізований.
- [x] **P1 — збірка:** перевірити повний порядок патчів із pinned upstream (`e563698`) в ізольованому каталозі (`clean-recomp-check`); прибрано мовчазне ігнорування збоїв `git apply` у `compilar.ps1`. Додати походження збірки до маніфесту прогону залишається в плані.
- [x] **P2 — VU1 replay (обмежений корпус меню):** 32 семпли, перевірені без AOT; діагностика тепер розрізняє обробку й успішну перевірку. Розширення на всі поля стану, приватні черги, інші сцени й граничні budgets залишається відкритим.
- [ ] **P2 — GS replay:** реалізувати перевірений адаптер і повтор тих самих потоків/стану, зіставити заставку та меню на обох PAL-полях, згодом перший доступний заїзд.
- [ ] **P3 — діагностика:** обмежений кільцевий журнал, граф очікування потоків/RPC та вибіркові watchpoints із виміряними накладними витратами.
- [ ] **P3 — незалежні регресії:** адаптувати релевантні `ps2autotests`; перевірити delay slots, стеки, матриці, спільні ребра й CD/RPC стани за локальним шляхом виконання.

Усі незавершені пункти вище є планом. Детальні входи, критерії приймання й обмеження доказів — у [довіднику](INVESTIGATION_GUIDE.md).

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
- [x] Exported `config/funcmap_symbols.csv` and `config/symbols_database.json` from the aligned reference symbols.
- [x] Перебудовано локальний граф викликів і кеш статичних посилань. Метадані Ghidra імпортуються окремо від зв’язків C++.
- [x] Проаналізовано `SLES_538.57` у Ghidra 12.2 з розширенням R5900, експортовано TOML, CSV і JSON та імпортовано XREF-и. [Довідник CLI](../../tools/recomp_helper/README.md)
- Аналіз PS2 ELF ведеться через Ghidra напряму. REA 7.0.0 на Windows відхиляє цей ELF. Для нативного EXE порту REA доступна як опційна перевірка PE-імпортів. [Довідник CLI](../../tools/recomp_helper/README.md)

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
- [x] Підтверджено шлях презентації 512×448 через `GSCpuBackend::Present` і `copyLatchedHostPresentationFrame`. Частота нових кадрів вимірюється в Phase 7.
- [x] Vector microcode identified: `.vutext` segment at `0x004BE9C0` (14,976 bytes) and 9 `.DVP.overlay` blocks.
- [x] Engine render dispatcher identified: `sub_0020B2E8` (10,760 bytes) configuring 24 view passes and per-frame flip (`0x0020DAFC`).
- [x] Geometry pass dispatcher prelude resolved (`override_sub_001FE000` chained to `sub_001FE00C`).
- [x] Automated tail-call continuation loop in `dispatchGuestBranch` (`patches/ps2recomp-tailcall-diagnostics.patch`).
- [x] Scene coordination loop & scheduler preemption safety verified (`sub_00314978` / `sub_0031A570` native `$ra` preservation, `eDisplayFrame` #1, `27` GIF packets, `20` GS prims, `20` 512x448 frame uploads).
- [x] Global systematic diagnostic gating (`NFSMW_LOG`, cached `isDiagEnabled()`) in `nfs_overrides` for `[nfsmw-vault]`, `[nfsmw-chunks]`, `[nfsmw-hash]`, and `LookupFile`, eliminating I/O throttling during asset/vault deserialization.
- [x] Історично зафіксовано послідовні завантаження 512×448 (`[frame:upload] idx=30..127`, `tick=7522..7623`) та активність GS. Це не вимір 60 нових кадрів/с; перевірка частоти — Phase 7, H-003.
- [x] Root-cause and eliminate texture aliasing artifact (removed `13440 -> 12896` DMA packet alias).
- [x] Eliminate "artifact squares" presentation bug (removed bogus 16-bit candidate override for FBP=0), eliminate diagonal white streak, restore wrapped font glyphs, and render clean authentic EA copyright text ("© 2005 Electronic Arts Inc. All Rights Reserved.") with verified upright glyph quads.
- [x] Advance past initial boot loading / Attrib Vault deserialization into MainLoop (`0x00313740`): eliminated 40s linear scan bottleneck in `StoreRaceList` via $O(1)$ hash indexing (`FindVaultContaining`), successfully exited `InitEngine`, executing 240+ live frames.
- [x] Integrate Scratchpad RAM routing (`0x70000000..0x70004000`) and successfully open first FEng UI screen (`loading_boot.fng`, `screenObj=0x00C77E70`) with active GIF/VIF1 DMA packet submission.
- [x] Resolve FrontEnd vtable dispatch missing targets (`0x001E9738`, `0x001EAD70`, and FEng leaf methods); complete decompress of `FRONTEND\FRONTB.LZC` and instantiate `Loading.fng` (`screenObj=0x022376A0`).
- [x] Eliminate FEng animator keyframe OOM loop freeze in `sub_001E9738` / `sub_001E973C`, continuous 360+ frame rendering (`tick=6960+`).
- [x] Reverse-engineer BootFlow lifecycle: mapped `sBootFlowPAL` (`0x0056E830`), `ScreenFactoryData` (`0x0056F750`), and isolated root cause of `flowState=3` wait lock on missing `MC_Bootup.fng`.
- [x] Unblock sound initialization freeze in `sub_001E7A08` (`SOUND\MixMaps\MAPOUTPUT.mxb`): verified `MAPOUTPUT.mxb` is Little-Endian on disc, removed obsolete `override_sub_001E7A08` / `1EB890` / `1EBA40` stubs and `$mutexRedirects` entry, restoring native MixMap execution without `sub_001E8710` stall.
- [x] Implement cascading auto-advance in `override_sub_00243368` (`cFrontEndManager::PushScreen`): successfully skipped `MC_Bootup.fng`, `LS_EAlogo.fng`, `LS_PSA.fng`, `MW_LS_AttractFMV.fng` via `BootFlowManager::ChangeToNextBootFlowScreen` (`sub_00267A18`) up to `MW_LS_Splash.fng`.
- [x] Відкрито `MW_LS_Splash.fng` (`cFrontEndManager::PushScreen` returned `v0=0x00634344`), активні EE-потоки та pad polling. Частота циклу не підтверджує частоту нових кадрів.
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
- [x] Виправлення VU1 pipeline hazard (`ISUB` + `JR vi2` у [`ps2_vu1_lower.cpp`](file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRuntime/src/lib/vu/ps2_vu1_lower.cpp)): таймаути знижено з `75–86/с` до `0`, `MainMenu.fng` виконує 2.6k–3.5k `MSCAL`/кадр (41k–51k трикутників).
- [ ] **[NEXT]** Main Menu 2D UI & Interactive Navigation (`MainMenu.fng`):
  - Перевірити 2D-шар за планом нижче. Окремо перевірити синтез аналогового натиску (`0xFF`) в `updateNfsPadData` для `Cross`/`Circle`/`Triangle`/`Square`, щоб відтворювати перехід у підменю та заїзд.
- [ ] **[NEXT]** Global `funcmap.csv` vtable/prologue split audit & cleanup:
  - Split embedded virtual methods (`0x001E9738`, `0x001EAD70`, `0x00140B18`, `0x001D5230`, etc.) in `config/funcmap.csv` and eliminate redundant C++ duplicates from `src/nfs_overrides.cpp`.
- [ ] Resolution upscaling: support native 1080p / 1440p / 4K rendering without PS2 blur or interlacing.
- [ ] Correct aspect ratio handling (4:3 and true 16:9 widescreen via FOV scaling).

### План відновлення текстур і правильного кадру

Шляхи `ps2xRuntime/…` та `ps2xTest/…` нижче відносні до робочого дерева `nfsport/PS2Recomp`. Зміни рантайму оформлювати окремими тематичними `patches/ps2recomp-*.patch` поверх зафіксованої ревізії, описувати в `patches/README.md` і перевіряти через `scripts/compilar.ps1`. Логи, локальні дампи й згенерований код зберігати в межах робочої папки поза Git. Записувати гіпотезу, прогін і результат у [STATUS.md](STATUS.md).

1. **Захопити еталонні сцени.** У PCSX2 із тим самим `SLES_538.57`, PAL та нативною роздільністю записати багатокадровий GS dump і PNG для заставки з `Press START`, `MainMenu.fng` із BMW та 2D-пунктами і першого доступного заїзду з текстурами автомобіля, дороги та HUD. Підібрати в порті ті самі стани за екраном, введенням і flip. В `gs_frontend.cpp` використати наявні події діагностики й `SnapshotVram` для короткого захоплення. Для програвання з середини сцени потрібні початкова VRAM, GS/PCRTC-регістри й стан парсера. Якщо захоплення починається до ініціалізації GS, цей стан відтворюється з потоку. PCSX2 dump програвати офіційним GS Dump Runner. Для подачі того самого потоку до порту підготувати адаптер під його формат і спочатку звірити синтетичний кадр. [PCSX2 GS Dump Runner](https://pcsx2.net/docs/advanced/gsdumprunner/)
2. **Знайти, на якому етапі зникає перша текстура.** Почати з одного відсутнього елемента меню, одного матеріалу BMW та відомого індексованого шрифту як контролю. У `src/nfs_overrides.cpp` через кешований `NFSMW_LOG` звірити `override_sub_001A4900`, наявність пакета/текстури й прив’язку до матеріалу. Якщо примітива немає, простежити FEng і його дані до VIF1 або першої команди відмальовування. Якщо є, порівняти послідовність GIF, фізичні індекси у VRAM, CLUT, колір семпла та кінцевий піксель. Якщо PCSX2 також відтворює дефект із потоку порту, шукати першу розбіжність до GS. Якщо PCSX2 правильно відмальовує той самий потік з ідентичним початковим станом, дослідити парсер, растеризацію або презентацію порту.
3. **Виправляти передачі за порядком GS-команд.** У `ps2xRuntime/src/lib/ps2_memory.cpp`, `ps2_vif1_interpreter.cpp`, `gs/ps2_gif_arbiter.cpp` і `gs/gs_frontend.cpp` звірити PATH1 (`XGKICK`), PATH2 (`DIRECT/DIRECTHL`) та PATH3 (GIF DMA). Захопити порядок, `BITBLTBUF`/`TRXPOS`/`TRXREG`/`TRXDIR`, `NLOOP` і кількість байтів до та після фрагмента. Зіставити `GS::processGIFPacket` і швидкий `tryProcessNativeImageUploadPacket` на однакових передачах. У трасування також включити прямі DMA-шляхи `tryProcessNativeGifImageUploadChain` та `tryProcessNativeGifPackedChain`. У `gs/gs_cpu_backend.cpp` перевірити `BeginTransfer` і `UploadImage` синтетичними тестами в `ps2xTest/src/ps2_gs_tests.cpp`. Покрити розрив `IMAGE` між пакетами, продовження після `DIRECT`, зайвий padding, завершену/деактивовану передачу і ненульові `DSAX/DSAY`. Для `PSMCT24`/`PSMZ24` окремо порівняти один 48-байтовий блок і три 16-байтові фрагменти. Якщо підтвердиться втрата 1–2 байтів при розриві пікселя, зберігати залишок у стані активної передачі й очищати при її завершенні, новому `TRXDIR` та reset.
4. **Звірити адресацію VRAM, палітру і кеш.** У `gs/ps2_gs_memory.cpp` і `include/runtime/gs/ps2_gs_psm*.h` звірити `DBP/DBW/DPSM` запису з `TBP0/TBW/PSM` читання. Покрити `PSMT8`, `PSMT4`, `PSMT8H`, `PSMT4HL/HH`, `PSMCT16/16S`, `PSMCT24/32`, межі сторінок і читання текстури з області render target. У `GSCpuBackend::LoadClut`, `LoadClutUnlocked` та `getOrDecodeTexture` перевірити `CLD`, `CBP`, `CSA`, `CSM1/2`, `TEXCLUT` і `TEXA`. Спочатку звірити прямий семплер, далі ввімкнути кеш і порівняти результати після запису CPU, Host→Local, Local→Local, рендеру в ту саму область і `TEXFLUSH`. Контролі додавати у відповідні тести `ps2xTest/gs_cache/`. Якщо відтворюється застарілий семпл, виправити облік покритих адрес і стану CLUT, включно зі спільними бітами різних PSM. [PCSX2 GSClut](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/GS/GSClut.cpp) · [Кеш і write masks у paraLLEl-GS](https://themaister.net/blog/2024/07/03/playstation-2-gs-emulation-the-final-frontier-of-vulkan-compute-emulation/)
5. **Перевірити відмальовування та scanout.** Якщо семпл правильний, у `GSCpuBackend::DrawTriangle` і `DrawSprite` звірити UV або STQ/Q, контекст, `CLAMP`, `TFX/TCC`, alpha/depth tests, blend та маску запису. Порівняти загальний шлях і `FastMode` на тому самому примітиві. Якщо VRAM після draw правильна, звірити `FRAME_1/2` з `DISPFB1/2`, `DISPLAY`, `PMODE`, `SMODE2`, формати й порядок flip `0x002088A8` у `latchHostPresentationFrame`, `PresentFromLocalMemory` та `applyFieldPresentation`. Для діагонального `Press START` спершу звірити вершини і `XYOFFSET` до растеризації. Для вертикального тремтіння й обрізки звірити кадр у VRAM, парність поля і видиму область, а потім перевірити їх на виході вікна.
6. **Прийняти виправлення на всіх сценах.** Додати синтетичний тест на першу доведену розбіжність і повторно програти еталонні потоки. Критерій для порту — читабельний 2D-шар меню, правильні текстури BMW, дороги й HUD, стабільні поля заставки та коректна область показу. Порівнювати відповідні області кадру та стан регістрів, а допустиму різницю від деінтерлейсингу чи округлення фіксувати явно. Адреси `13716`/`13712` придатні для історичного контрольного прикладу. Загальне виправлення має проходити з іншими адресами VRAM, PSM і розбиттям DMA.

Для кожного порівняння PCSX2 і порту залишити в `STATUS.md` короткий запис із посиланнями на два сирі захоплення. Записати сцену й введення, останню подію, де результати збіглися, першу розбіжність і найменшу наступну перевірку. Окремо вказати, чи результат підтверджено на грі, у синтетичному тесті або лише аналізом коду.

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

## Phase 7: Optimization, Performance & High Refresh Rate 🟡

### План стабільних 50 FPS

**Ціль — 50 нових кадрів гри за секунду, з бюджетом 20 мс на кадр у PAL.** Перші контрольні сцени — `MW_LS_Splash.fng` і `MainMenu.fng`, далі перший доступний заїзд. PAL VBlank, завершення GS-кадру та показ у вікні мають окремі лічильники. Якщо еталонний PS2 у певній сцені готує кадр на кожне друге поле, зафіксувати штатний cadence і окремо підтвердити 20 мс для обробки кадру. Перехід цієї сцени на 50 нових кадрів потребуватиме перевірки ігрового таймінгу.

1. **Додати ідентифікатор завершеного кадру.** У `src/nfs_overrides.cpp` зафіксувати фактичний flip `0x002088A8` один раз після завершеного переходу display buffer. У `gs_frontend.cpp` (`latchHostPresentationFrame`) зв’язати flip і готовність відповідного кадру GS та провести ID разом із `PresentationFrame` до `UploadFrame` й `EndDrawing` у `ps2_runtime.cpp`. Рахувати унікальні показані ID, повтори, пропуски й час між новими ID. Поточні `changed` (зміни пікселів) і `[perf:ee-frame]` (повернення диспетчера `0x00313490`) залишити для діагностики. Перевірити, що повторне копіювання чи показ того самого буфера не збільшує ID, а два завершені кадри з однаковими пікселями мають різні ID. Для interlaced окремо записувати парність fields.
   Синтетична перевірка передачі ID й полів пройшла. Узгоджений пакет кадру в `submitDisplayFlip` (`ps2recomp-gs-committed-frame-packet.patch`) та `override_sub_002088A8` (`ra=0x0020DB04`) дав перший вимір у `MainMenu.fng` (`20261201T085638Z-27d65c33`): **54 нових ID (`1,302 ID/с`), 0 показів без ID** (1 198 парне поле, 1 212 непарне). Питання автентичності `DISPFB1/2=0x11000` лишається для звірки з PCSX2. Докази в [журналі](STATUS.md#2026-12-01-узгоджений-пакет-кадру-gs-і-перший-вимір-fps-у-mainmenufng).

2. **Зняти базу Release та відновити облік очікувань.** Використати наявний `ps2EntryRunner.exe` через `scripts/ejecutar.ps1` із `NFSMW_PERF=1` та `NFSMW_BENCH_MAIN_MENU=1`. Другий прапорець блокує автоматичні `START`/`CROSS` після `[perf:menu] MainMenu.fng ready`. Вибрати щонайменше три 30-секундні повні інтервали після входу в сцену, без дампів і докладних логів, з однаковим введенням та зіставним навантаженням. Зберегти версію збірки, CPU/GPU, відеорежим, FPS, p50/p95 інтервалу кадрів, повтори/пропуски, EE/VU1/GS і очікування на критичному шляху. У `EeScheduler.cpp`, `Kernel/Syscalls/System.cpp` та оверрайдах `0x002088A8`, `0x002082E0`, `0x00208350` звірити гостьовий `0x0054B8EC`, нативний `0x002085A0`, `FINISH`/IRQ і реальні точки відновлення. Якщо замір покаже дублювання лічильника через оверрайди, відновити нативні очікування по одному, коли готовність GS і преемпція підтверджені. [PS2Recomp PR #396](https://github.com/ran-j/PS2Recomp/pull/396) · [PS2Recomp issue #423](https://github.com/ran-j/PS2Recomp/issues/423)
3. **Рекомпілювати гарячий мікрокод VU1.** Цей прототип можна почати паралельно з налагодженням ID. Порівнювати час, стан VU1 і GIF з інтерпретатором. Виграш у частоті нових кадрів перевірити після готовності виміру у вікні. Для `PC=0x0000` у `MainMenu.fng` вже збережено 16 КіБ фактично завантаженого коду, контекст TOP/ITOP і видані пари. Перший кандидат для аудиту — спостережена ділянка `0x22D0–0x2620`. Визначити точні межі з урахуванням гілок, delay slot і конвеєра. [Докази захоплення](STATUS.md#2026-12-01-захоплення-мікропрограми-vu1-у-mainmenufng) У `ps2xRuntime/src/lib/vu/ps2_vu1_core.cpp`, `ps2_vu1_upper.cpp`, `ps2_vu1_lower.cpp` та `include/runtime/ps2_vu1.h` додати виконання згенерованих C++ блоків з повним зіставленням слів мікрокоду і PC. Покрити робочі інструкції, підтримати переходи з delay slot, готовність VI/VF, ACC, Q/P та видимість прапорців. Залишити точний інтерпретатор для непідтриманих блоків, невідомого коду та зміни покоління за `MPG`. Код ідентифікувати за байтами, хеш використовувати для пошуку. [Локальний генератор GoW](../../examples/god-of-war-recomp/tools/vu1/vu1n_gen.py) · [PCSX2 microVU](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/x86/microVU.h)
   - *Стан на 2026-12-01:* 7 гарячих блоків/підпрограм (`0x22D0`, `0x1F50`, `0x1C58`, `0x1778`, `0x0F90`, `0x1348`, `0x14A0`) реалізовано й перевірено 1:1 (0 промахів у `20261201T094350Z-1fb340d2`). Наступні кандидати серед гарячих циклів `program-1.bin` — `0x0220`, `0x10A8`, `0x06B8` (занотовано в резерв). Це історичний вимір. Актуальний пріоритет — локалізація MAC-регресії автоматичного AOT (див. P2 нижче); пізніший вимір інтерпретатора — ~90,8 нс/пару.
4. **Перевірити точність і виграш VU1 перед увімкненням.** У `ps2xTest/src/ps2_vu1_tests.cpp` та режимі `NFSMW_VU1_VERIFY_TRACE` порівняти два виконання з того самого початкового стану. Зіставити PC і цикли, VI/VF/ACC, Q/P, прапорці, відкладені записи, пам’ять та байти/порядок `XGKICK`. У режимі порівняння довести побічні ефекти до GS один раз. Виміряти чистий час VU1 без трасування та покриття швидкого шляху. Повторити меню і підменю, де в попередніх експериментах фіксувалася помилка часу життя вузла FEng. [Попередні VU1 експерименти](STATUS.md)
5. **Зменшити вартість наступного виміряного вузького місця.** У `gs_cpu_backend.cpp` заміряти raster, transfer, декодування, scanout і копії окремо. Якщо після VU1 домінує скалярний `FastMode 3`, перевірити SIMD або батчинг на еталонних потоках Phase 4. Якщо CPU GS лишається поза бюджетом, випробувати один GPU-бекенд через `GSRasterBackend` (`include/runtime/gs/gs_backend.h`), `gs_frontend.cpp` і `ps2xRuntime/CMakeLists.txt`. Почати з програвання GS потоку та одного профілю 1×. Для варіанту, що приймає сирий GIF, під’єднати впорядковану подачу з `GifArbiter` і прямі DMA-шляхи з Phase 4. Передавати також MMIO/PCRTC та події синхронізації. Перевірити `FINISH`, Local→Host/FIFO, читання VRAM, feedback/CLUT і scanout до вимкнення CPU-шляху в робочому запуску. Якщо вузьке місце зміститься в EE, профілювати його власний час із виключенням вкладених VU1/GS. [Локальний експеримент GoW з PCSX2 GS](../../examples/god-of-war-recomp/docs/PCSX2_GS.md) · [Інтеграція paraLLEl-GS у BT3_PC](https://github.com/c1b3r0s/BT3_PC/blob/main/README.md)
6. **Перевірити 50 FPS і темп гри.** На тій самій машині повторити Release-прогони з пункту 2. Для сцен, що подають 50 кадрів/с, перевірити надходження нового ідентифікатора в кожний очікуваний PAL-інтервал після прогріву. Окремо записати p95 інтервалів, пропуски дедлайнів і результати для сцен з іншим штатним cadence. Перевірити, що швидкість анімації, фізика, введення, звук і результати графічних тестів збігаються з еталоном. Винос VU1/GS в інший потік розглядати за трасою критичного шляху, з обмеженою чергою й підтвердженим порядком DMA, `FINISH`, VBlank і читань пам’яті.

### Архітектурний план 25/50+ FPS (P0–P6, узгоджено 2026-12-01)

Поточний бюджет кадру `MainMenu.fng` (`~395,7 мс/кадр ≈ 205,1 VU1 + 114,1 GS + 76,5 решта`):

| Пріоритет | Робота | Цільовий бюджет / ефект | Статус |
|---|---|---|---|
| **P0** | Узгоджена по-кадрова timeline (`EE`, `VIF1/UNPACK`, `VU1 excl`, `XGKICK/GS`, `GIF`, `presentation copy`), cadence оригіналу | Закрито (`20261201T145753Z-630a39d6`): `396,7 мс/кадр` = `185,2 VU1` + `99,7 XGKICK/GS` + **`95,0 VIF1 UNPACK/overhead`** + `13,4 Present` + `1,0 outside` + `0,4 GIF` + `~2,0 EE r3d` | 🟡 Timeline готова; cadence оригіналу ще перевірити |
| **P1** | Повний автономний `VU1 replay` і `GS replay` для перевірки 1:1 без boot | `VU1 replay` готовий (`32/32 MainMenu.fng 1:1`, `ps2x_tests 444/455`); ще потрібен `GS replay` | 🟡 In Progress |
| **P2** | Автоматичний VU1 AOT зі статичним розкладом | Локальний генератор: 117/180 блоків, інкрементальний білд завершено. Replay AOT on: 443/455 проти 444/455 off; MAC mismatch samples 8/18/19. Прогін нового EXE: 2,454 ID/с; виграш не доведено. | 🔴 Прототип: спочатку виправити MAC, лишити opt-in |
| **P3** | Впорядкований асинхронний транспорт GS (окремий потік після GIF arbitration, володіння даними, обмежена черга, fences) | Перекриття `VU1` і `GS` без гонитвоподібних залежностей | ⚪ Pending |
| **P4** | GPU compute GS (перевірка `paraLLEl-GS` / Vulkan compute спочатку на GS replay 1×) | Ціль GS: `5–15 мс` замість `~114 мс` | ⚪ Pending |
| **P5** | Presentation без зайвого пошуку `needsCandidateSearch`, `SnapshotVram` і readback | `12,2 мс` → `1–3 мс` | ⚪ Pending |
| **P6** | `EE` / `VIF1` / `dispatch` / `locks` за результатами P0 | Вкласти залишок у `5–10 мс` | ⚪ Pending |

### Контрольні прогони і звіти

Команди нижче запускати з кореня `nfs-mw-pc` у PowerShell. Тривалість запуску має залишити щонайменше 30 секунд після мітки готовності меню.

```powershell
& .\scripts\ejecutar.ps1 -Segundos 120 -RecordRun -MainMenuBenchmark
python -B .\scripts\run_report.py report --stdout .\logs\pal-mainmenu-hold.log --stderr .\logs\pal-mainmenu-hold-err.log --out .\logs\runs\pal-mainmenu-hold-report --windows 30
```

Кожен записаний прогін створює `logs/runs/<id>/` із `stdout.log`, `stderr.log`, `manifest.json`, `report.json` і `summary.md`. Маніфест містить SHA-256 EXE, ELF і завершених логів, параметри й підсумок завершення. `-MainMenuBenchmark` вмикає `[perf:*]` та утримання головного меню. Для повторного звіту з архівованих входів передай `report --run-dir <папка> --windows 30`. Звіт відбирає вікна після мітки готовності меню до першого `OpenScreen` іншого екрана й пропускає початкове вікно кожного лічильника. `displays` рахує виклики показу, `pixel_changes` — зміни пікселів, а `completed_game_frames` підсумовує нові ID в обраних вікнах. Для історичних логів без цих лічильників значення лишається `null`. Рядки `[perf:frame-id]` містять ID, парність і проміжок між послідовними новими ID.

Перед збіркою зміненого коду потрібен шлях MSVC/Ninja, який дотримується правил робочої папки. У `scripts/common.ps1` поточний `Enter-VsEnvironment` викликає `cmd.exe` і `vcvars*.bat`. Для нового прогону слід використати підготовлене середовище MSVC в PowerShell та перевірити також команди лінкування в згенерованих правилах Ninja. Артефакти й тимчасові файли спрямовувати в межі робочої папки на `E:`.

### Подальші задачі продуктивності

- [ ] Decouple physics / engine updates from 30/60 Hz VBlank locks to support smooth 60 FPS and 120+ FPS.
- [ ] Optimize hot recompiled functions (SIMD AVX2 vectorization for matrix math, collisions, and vehicle physics).
- [ ] Benchmark and optimize memory bandwidth: replace heavy guest memory loops with native vector implementations (`memcpy`, `memmove`, `memset`).
- [ ] Complete career mode verification and save game validation.

---

## Continuous Research: Ecosystem Benchmarks & GitHub Recompilation Optimizations 🔍
Conduct regular cross-reference research against state-of-the-art static recompilation projects on GitHub (`god-of-war-recomp`, `spiderman2-recomp`, `jak-project`, `zelda64-recomp`, and NFS reference ports `nfsmw-nx-main`, `nfsc-sw-main`, `nfsu2-sw-main`):

### 1. Build & Toolchain Side (Iteration Speed & Scalability)
- [x] **Fast Incremental Iteration:** Verified 3–4 second rebuilds via `SKIP_UNITY_BUILD_INCLUSION ON` and CMake cache persistence.
- [ ] **No-Rebuild Guard (`fast-build.ninja` + ізоляція PCH):** вимкнути `VerifyGlobs`/`RERUN_CMAKE` при звичайних ітераціях у `compilar.ps1`, тримати діагностичні правки в `.cpp` (без змін `.h`, що входять у `cmake_pch`), а надалі винести `generado/` в окрему статичну бібліотеку без спільного PCH з `ps2_runtime`.
- [ ] **Alternative Linkers:** Evaluate `lld-link` (LLVM) or `mold` on Windows as a replacement for MSVC `link.exe` to achieve sub-second final link times.
- [ ] **Compiler Caching (`sccache`):** Benchmark configuring `sccache` with a dedicated NVMe cache directory on Drive `E:\recompile\deps\sccache` for zero-recompile cache hits.
- [ ] **Clang-CL Toolchain:** Test compilation with `clang-cl` to compare compile speed and auto-vectorization capabilities against MSVC.

### 2. Runtime & Game Performance Side (Execution Speed & Modernization)
- [ ] **Asset Streaming Lookahead:** Implement prediction velocity scaling in `TrackStreamer::GetPredictedZone` (as proven in `nfsmw-nx-main`) to eliminate late scenery section arrivals and facade pop-in in sharp corners.
- [ ] **Native CRT Replacements:** Hook high-frequency memory routines (`memset`, `memcpy`, `sprintf`) in `src/nfs_overrides.cpp` to eliminate recompiled software loops and save 10–15% CPU load across engine threads.
- [ ] **VU Microcode Vectorization:** Research how `god-of-war-recomp` and PCSX2 translate VU0/VU1 microcode blocks directly into modern host GPU compute shaders or AVX2 SIMD loops.
- [ ] **IOP/SIF Context Switch Reduction:** Analyze asynchronous RPC batching in open-source PS2 runtimes to minimize thread synchronization overhead during background CDVD streaming.
- [ ] **Widescreen & High Refresh Rate Logic:** Study proven 60+ FPS game patches from PS2 widescreen/60fps archives to isolate the exact EE game variables controlling physics step rates and camera damping.


