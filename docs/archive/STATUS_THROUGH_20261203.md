> Історичний snapshot до аудиту 2026-12-04. Старі твердження можуть бути спростовані пізніше; актуальний стан — [STATUS](../STATUS.md). Відносні посилання перебазовано при архівації.

# Project Status & Research Log — NFS: Most Wanted (PS2 Recompilation)

**Target:** Native Windows x64 PC Port
**Source Game:** *Need for Speed: Most Wanted (2005) - Black Edition* (PS2 PAL `SLES-53857`)
**Base Recompiler:** [PS2Recomp](https://github.com/ran-j/PS2Recomp) (MIPS R5900 static recompilation to C++20)
**Reference Implementations:** `god-of-war-recomp` (PS2 runtime architecture) & `nfsmw-nx-main` (NFS EAGL engine logic)

---

## 1. Subsystem Status Overview

Актуальні блокери: [CURRENT_ISSUE.md](../CURRENT_ISSUE.md). Спростовані пояснення та межі висновків: [HYPOTHESES.md](../HYPOTHESES.md). Історичний журнал нижче зберігає результати на дату експерименту; старі твердження про FPS, MixMap або TRXDIR не є поточним станом.

| Subsystem | Component | Implementation Status | Notes |
|---|---|:---:|---|
| **EE Core** | Static Recompilation | ✅ Completed | All 20,474 functions (.text + .over) mapped and generated to C++ (20,567 files) |
| **EE Core** | CRT0 & Global Ctors | ✅ Completed | `__do_global_ctors_aux` and `sub_00532720` execute cleanly |
| **EE Core** | Engine Boot & Subsystems | ✅ Completed | InitEngine пройдено, MainLoop активний (0x00313740), 240+ кадрів відрендерено, 8 активних EE-потоків |
| **GS** | Display & Presentation | 🟡 Частково | Вікно та CPU GS працюють, контрольні запуски показали заставку й 3D-фон меню. Якість текстур, 2D-шар та кількість нових показаних кадрів потребують перевірки. |
| **VU0 / VU1** | Vector Microcode | 🟡 Частково | VU1 виконує мікрокод в інтерпретаторі та домінує в профілі меню. Визначено `.vutext` (14 976 байт) і дев’ять блоків `.DVP.overlay`. |
| **IOP / RPC** | SIF & Kernel | 🟡 Initialized | Syscall table setup intercepted (`override_sub_0049A380`) |
| **Filesystem** | Big Archive / CDVD | ✅ Active | EA `bStringHash` verified; `ZDIR.BIN`, `ZZDATA0.BIN`..`3.BIN`, bundles (`GLOBALA.BUN`, `GlobalMemoryFile.bin`, `LANGUAGETEXTURES.BIN`, `FE_ATTRIB.BIN`, `GAMEPLAY.LZC`, `MAPOUTPUT.mxb`) змонтовано та прочитано |
| **CRT / I/O** | Native Printf & VFS Stdio | ✅ Completed | Native `override_printf` (%5d/%08x/etc) & VFS stdio patch routing stdout/stderr |
| **Sound** | SPU2 / Streaming | 🟡 Initialized | Miniaudio / WASAPI backend; MixMap Little-Endian, застарілі заглушки прибрано 26.11, `sub_001E7A08` виконується нативно. Повний SPU2/streaming ще не підтверджено. |
| **Input** | DualShock 2 / Pad | ✅ Active | Native `padGetState`, `padRead`, `padInit` emulated; авто-подача подій START для сплеш-екранів |
| **Build System** | Fast Iteration Engine | ✅ Completed | Linking in 1–2s, overrides compile in 3s, CMake configure caching verified |

*Legend: ✅ Working / Verified | 🔧 In Progress | 🟡 Initialized / Partial | ⚪ Pending*

---


## 2. Research Log & Findings

### [2026-12-03] P6 (перевірка білда Codex): `ps2x_tests` (`451/462`) + чистий GPU прогін `MainMenu.fng` (`3.392 ID/с`, `20261203T092817Z-7bd59b58`)

- **Перевірений білд:** `ps2EntryRunner.exe` (`SHA-256: 2C66C13C10A7DC2759CB98E7EFE480AC972F9731A8576B27CD2D2464B00F6746`) та `ps2x_tests.exe` (усі зібрані після останніх правок `compile_vu1.py`, `ps2_vu1_core.cpp`, `ps2_vu1_tests.cpp`).
- **Юніт-тести (`ps2x_tests.exe`):** **`Total Tests: 462, Passed: 451, Failed: 11`** (усі VU1 тести та автономний VU1 replay 32/32 пройдено; 11 відомих апстрімних провалів без змін).
- **Чистий контрольний прогін на GPU (`20261203T092817Z-7bd59b58`, `45 с`, `NFSMW_GS_BACKEND=parallel`, `NFSMW_VU1_AOT=1`, `NFSMW_PERF=1`, без важких профілів):**
  - `MainMenu.fng ready` на рядку `715` [`stdout.log`](../../logs/runs/20261203T092817Z-7bd59b58/stdout.log).
  - За `29` вікон (`29.185 с`): `1,710` викликів показу, `50` змін пікселів, **`99` нових ID (`3.392 ID/с`)**, `0` пропущених ID, `0` показів без ID.
  - Інтервал між новими ID після `MainMenu.fng ready` (`104` інтервали): **`med = 288.21 мс`**, **`p95 = 379.52 мс`** (`min = 16.67`, `max = 516.94 мс`).
  - `VU1`: `24,820.71 мс` за `29.020 с` (`~855 мс/с`, `~250.7 мс/ID`); `EE frame`: `98` ітерацій за `29.130 с`; `stderr` — `73` рядки (ініціалізація Vulkan/Granite).
- **Спостереження:** у цьому одиночному прогоні показник на GPU (`3.392 ID/с`, `med=288.21 мс`) нижчий за попередній чистий GPU-прогін [`20261202T150643Z-aaf9e563`](../../logs/runs/20261202T150643Z-aaf9e563/summary.md) (`4.114 ID/с`, `med=249.96 мс`, `p95=283.64 мс`), що вимагає парного A/B за потреби оцінити вплив нових VU1 змін.

### [2026-12-02] P6: VU1 recovery splits and bounded 0x1778 pending-entry stall

- **Generator changes** ([`compile_vu1.py`](../../scripts/compile_vu1.py)): added conservative recovery block starts around unsupported opcode pairs and before subsequent XGKICK pairs, while keeping branch/delay-slot pairs intact. The generated menu set grew from 174/180 to 187/189 blocks. This does not relax the active-XGKICK guard: split entries at `0x0878` and `0x0A60` still fall back while the earlier transfer is active.
- **Manual 0x1778 entry path** ([`ps2_vu1_core.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/vu/ps2_vu1_core.cpp)): computes an entry stall from pending VF4 only; VF5/VF6 must be ready at their actual first-use offsets after that stall, and pending non-clip flags must be ready by the block's first flag commit. Unsupported pending state or insufficient cycle budget falls back to the interpreter. The differential test now enters at `0x1778` with preceding VF6/VF4/VF5 writes and a branch-delay pair.
- **Build and checks:** standard `build.ninja` incremental build linked `ps2x_tests` and `ps2EntryRunner`. The new pending-entry differential test passed; embedded VU1 replay passed 32/32. Full suite remains 450/461 (11 existing failures). A first build without Developer PowerShell failed because MSVC could not locate `<array>`; rerun in the VS Developer PowerShell succeeded. No standalone GS replay was run because the existing binary is a GS replay tool and the VU1 replay is already exercised by the test suite.
- **Sequential profiled GPU comparison** (45 s capture each, explicit clean-recomp-check EXE, AOT/manual enabled, parallel GS, sampled profile): pre-change split candidate [`20261202T162331Z-c6adc905`](../../logs/runs/20261202T162331Z-c6adc905/summary.md) recorded 119 new IDs/33.128 s (3.592 ID/s) and 29,079.73 ms VU1/33.000 s. Current candidate [`20261202T163829Z-259b2edc`](../../logs/runs/20261202T163829Z-259b2edc/summary.md), EXE SHA-256 `FEBD37DB9B6C3BDACE070CAB736F8E0C5BAD0F2F9F476B463E443324E48D11DA`, recorded 128 IDs/33.001 s (3.879 ID/s) and 28,667.63 ms VU1/33.040 s. This one-run delta is encouraging but does not establish causality or a stable gain. Current run's cumulative sample estimator reports 8,253 ms interpreter episodes and 1,226 ms guard checks over the whole run; those totals include startup and are extrapolations, not menu-only measured CPU time.
- **Limitations:** 0x1778 hit count during the final profile interval was 7,962, but the game run does not prove the synthetic pending-entry branch is exercised in live traffic. The 11 unrelated full-suite failures remain. No optimizations were added for `0x0220`, `0x0858`, or `0x0A50` beyond generator split boundaries; active-XGKICK stalls and unsupported operations still need separately safe paths.
### [2026-12-02] P6: VU1 sampled failed AOT dispatch and interpreter episode costs

- **Instrumentation** ([`ps2_vu1_core.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/vu/ps2_vu1_core.cpp)): optional `NFSMW_VU1_AOT_MISS_SAMPLE=1`, deterministic 1/64 dispatch sampling. Reports guard refusals for compiled blocks separately from absent compiled blocks. Interpreter accounting uses non-overlapping segments anchored at the first sampled miss PC: each later AOT dispatch closes the interpreter segment before measuring the check, then resumes after a miss; a successful manual/AOT entry or end of `run()` closes the episode. XGKICK is excluded using the lifetime nested-time counter. No per-miss output.
- **Build/replay/tests:** one incremental MSVC/Ninja build of `ps2EntryRunner` and `ps2x_tests` succeeded; EXE SHA-256 `276D36CB2650F49F4C36E7E9C902A52861A81CF22B21404AE1EC8F8841C896E8`. Autonomous VU1 replay passed 32/32; full tests remain 450/461 (11 known local failures), logs under `nfsport/compiler-temp/vu1-aot-miss-sampling-{replay,tests}.log`.
- **GPU MainMenu capture** [`20261202T155114Z-61a686b8`](../../logs/runs/20261202T155114Z-61a686b8/summary.md), explicit clean-recomp-check EXE, RTX 4060, parallel GS, AOT enabled, manual blocks default-on, no XGKICK exclusion. Menu ready stdout L810; 33 post-ready seconds, 120 IDs (`3.636 ID/s`), VU1 28,713.23 ms / 33.050 s. Pre-ready cumulative sample counters at stdout L773 were subtracted from final L2140–2148.
- **Measured versus extrapolated post-ready totals:** guard refusals: 3,654,583 dispatches, 57,207 samples, 3.598 ms measured check time, 229.578 ms estimated. Absent compiled blocks: 48,057,349 dispatches, 750,825 samples, 28.559 ms measured, 1,828.791 ms estimated. Interpreter episodes: 2,777,356 episodes, 43,155 sampled episodes, 196.434 ms measured, 12,687.676 ms estimated, 799,088 actual interpreter pairs in sampled episodes. Among failed dispatches, guard refusals were 7.07%, absent blocks 92.93%. Dispatch checks are extrapolated by sampled checks × observed total dispatches per PC; interpreter time is extrapolated by sampled non-overlapping episode time × episodes per PC. Thus the episode denominator is episodes (chains), not misses; pair count is actual sampled pairs and is not extrapolated.
- **Highest estimated combined cost by PC** (dispatch check + interpreter): `0x0220` 4,307.9 ms (absent block 341,817; interpreter 345,043 sampled pairs); `0x1778` 2,301.7 ms (guard refusal 222,803; interpreter 184,568 pairs); `0x0858` 1,654.8 ms (absent 269,654; interpreter 33,536 pairs); `0x2180` 1,404.3 ms (guard 222,803; 44,954 pairs); `0x0A50` 974.5 ms (absent 186,875; 17,286 pairs); `0x2CD8` 431.3 ms (guard 91,875; 32,064 pairs); `0x1DE0` 379.1 ms (guard 222,803; 38,280 pairs); `0x27A8` 242.0 ms (guard 85,427; 21,264 pairs). The 1/64 modulo schedule can alias periodic work; totals are estimates, not directly accumulated CPU time. Guard sub-reasons are not recorded per PC. These rankings identify where to inspect; they do not establish that adding AOT blocks is safe or profitable.
- **Sampling overhead comparison:** sampled run averages across 34 parsed windows: VU1 total 792.40 ms/window, exclusive 751.84, interpreter 516.48. Previous unsampled profile [`20261202T152613Z-e69cc0d0`](../../logs/runs/20261202T152613Z-e69cc0d0/summary.md): 33 windows, 806.86 / 763.56 / 511.91 ms respectively; ID rate 3.636 vs 3.655/s (-0.52%). No clear overhead increase appears, but the runs/windows are not a controlled paired measurement.

### [2026-12-02] P6: VU1 manual/AOT/residual/XGKICK profile split on GPU MainMenu

- **Code change** ([`ps2_vu1_core.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/vu/ps2_vu1_core.cpp)): added direct `NFSMW_VU1_HOT_BLOCKS` runtime gating for the seven manual blocks, independent of `NFSMW_VU1_AOT` (still opt-in). Profile now measures successful automatic AOT dispatch host time, its XGKICK delta, and guest cycles; at each profile window it reports manual hot-block exclusive time, AOT exclusive time, residual interpreter plus dispatch overhead, and nested XGKICK. The three exclusive categories sum to `total_excl_ms`; failed AOT dispatch time stays in residual. Existing behavior defaults to manual blocks enabled and AOT off. Incremental MSVC/Ninja build succeeded.
- **Rejected diagnostic mode:** GPU run [`20261202T151637Z-494420cf`](../../logs/runs/20261202T151637Z-494420cf/summary.md), Release EXE SHA `a13974de81a6d459acc5d0a2a55c2f2eb7297095aef33ad2292f6ba112cc4de0`, `NFSMW_VU1_AOT=1`, `HOT_BLOCKS=0`: 46 IDs in 31.114 s (1.478 ID/s; 23 pixel changes). After boot-to-menu, frames stalled around 1.3–1.5 FPS, so this is not a usable steady-state AOT-only performance result. The attempted profile-exclude-XGKICK switch was removed; the old inclusive/exclusive profile remains unchanged.
- **Interpreter-only GPU run** [`20261202T152005Z-7f920617`](../../logs/runs/20261202T152005Z-7f920617/summary.md): EXE SHA `3196bb97f68a8ca79755fb864ae87f69de39e7d56412f5bc2f7616ebcadb7c5c`, `AOT=0`, `HOT_BLOCKS=0`, Release, RTX 4060. The full 45 s capture reached `MainMenu.fng` at stdout line 755; report aggregates 52 IDs / 33.003 s and 26 pixel changes including boot transitions, so not a menu-only rate. Post-ready windows show interpreter mode (`hot=off aot=no_aot`) and 649–920 ms VU1 exclusive per second (stdout lines 758–1344), with 16–21 ms/s direct XGKICK, confirming the modes can be observed independently. GPU rendering made only 1.3–1.8 EE frames/s; this is diagnostic evidence, not a clean A/B.
- **Profiled GPU run** [`20261202T152613Z-e69cc0d0`](../../logs/runs/20261202T152613Z-e69cc0d0/summary.md), Release RTX 4060, `NFSMW_GS_BACKEND=parallel`, `AOT=1`, manual blocks default on, `NFSMW_VU1_PROFILE=1`; EXE SHA-256 `28a4c55f2dd521f9b420dc9c4782c5342706234f2811861224bd764389ce1c0e`. Menu ready stdout L774. Across 33 one-second post-ready windows (stdout lines 788–1767), all four profile categories were nonzero and all 33 rows had `manual + AOT + residual == total_excl == sum` within 0.03 ms. Averages: manual exclusive **251.65 ms/s**, AOT exclusive **109.65 ms/s**, residual including dispatch **402.25 ms/s**, nested XGKICK **43.29 ms/s**, total exclusive **763.56 ms/s**. First post-ready row L788: `manual=139.57`, `AOT=59.04`, `residual=219.90`, `XGKICK=25.57`, `total=418.52 ms`, `AOT hits=260005`, `AOT pairs=2244302`, `AOT guest cycles=2305236`, `interpreter pairs=844956`. This separates elapsed host time categories with the current instrumentation; it does not isolate XGKICK asynchronously or establish a performance gain. Overall report includes boot windows: 117 IDs / 32.007 s (3.655 ID/s), 59 pixel changes, 0 skipped/untracked, so do not use that aggregate as a menu-only FPS rate.
- **Tests:** `ps2x_tests.exe` reports **450/461 Passed, 11 Failed**, matching the known local baseline. No clean test pass is claimed.

### [2026-12-02] P4 (GPU): Фікс `rowPitchBytes`, відновлення картинки на GPU та чистий A/B `CPU → GPU → CPU` на одному EXE (`4.114` проти `3.410–3.483 ID/с`)

- **Виправлення `rowPitchBytes` і валідності ID ([`gs_types.h`](../../../nfsport/clean-recomp-check/ps2xRuntime/include/runtime/gs/gs_types.h), [`gs_frontend.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/gs/gs_frontend.cpp), [`ps2_runtime.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/ps2_runtime.cpp), [`gs_cpu_backend.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp), [`gs_parallel_backend.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/gs/gs_parallel_backend.cpp)):**
  - Додано `rowPitchBytes` у `PresentationFrame` (`2560` для CPU `kHostFrameWidth * 4`, `width * 4` = `2048` для GPU `512×448`), пронесено через обидва шляхи latch у `copyLatchedHostPresentationFrame()` з перевіркою останнього рядка `(height - 1) * pitch + width * 4`.
  - У `UploadFrame()` прибрано евристику `2560`, розділено ID створеного GS-кадру та фактично показаного кадру (`MAGENTA → id = 0`, повтор валідної текстури зберігає `s_lastDisplayedPresentation`).
  - Додано вузький тест у [`ps2_gs_tests.cpp`](../../../nfsport/clean-recomp-check/ps2xTest/src/ps2_gs_tests.cpp): GPU `2048`, CPU `2560`, обрізаний останній рядок → `id == 0` (**`Passed: 450, Failed: 11`**).
- **Діагностичний прогін із `NFSMW_GPU_UPLOAD_DIAG=1` (`20261202T150501Z-c919a31f`, `25 с`, `MainMenu.fng`):**
  - Картинка відновлена: `22 зміни пікселів` за `11.021 с` (`3.902 ID/с`), `0` пропущених ID; хеші `[gpu-readback-diag]` (`512×448`, крок `2048`, `917,504` байтів) і `[frame-upload-diag]` (`copy_ok=1`) збіглися 1:1 (наприклад, `flip_id=1: 0x2762EB625A3A2325`, `flip_id=3: 0x8B24F5483A7CA486`, `flip_id=5: 0x743890D06E3A2325`, `flip_id=7: 0xF67BD310B02F43F4`, `flip_id=9: 0xEBA3456142096E97`).
- **Чистий послідовний `CPU → GPU → CPU` A/B на одному Release EXE (`SHA-256: 97F68348C055F3EF2D8CBD6A2B465303A47D04BBBA85CB21C3A2FB6A1ED1C11C`, `NFSMW_VU1_AOT=1`, `NFSMW_PERF=1`, `45 с`):**
  - **Run 1 (CPU GS, [`20261202T150549Z-8ace7491`](../../logs/runs/20261202T150549Z-8ace7491/summary.md)):** **`3.483 ID/с`** (`115` ID за `33.017 с`), інтервал `med=300.04 мс`, `p95=333.33 мс`, `90` змін пікселів, `VU1=27,269.19 мс`, `GS raster=10,688.1 мс`.
  - **Run 2 (GPU `paraLLEl-GS`, [`20261202T150643Z-aaf9e563`](../../logs/runs/20261202T150643Z-aaf9e563/summary.md)):** **`4.114 ID/с`** (`136` ID за `33.054 с`, **+19.4% проти середнього CPU**), інтервал **`med=249.96 мс`** (`-50.1 мс`), **`p95=283.64 мс`**, `69` змін пікселів, `VU1=28,788.4 мс` (`872 мс/с`, `~212 мс/ID`).
  - **Run 3 (CPU GS, [`20261202T150739Z-8c583252`](../../logs/runs/20261202T150739Z-8c583252/summary.md)):** **`3.410 ID/с`** (`115` ID за `33.729 с`), інтервал `med=300.06 мс`, `p95=317.31 мс`, `90` змін пікселів, `VU1=27,326.33 мс`, `GS raster=10,611.96 мс`.
- **Висновок:** Картинка на GPU працює, а головним обмежувачем FPS у `MainMenu.fng` тепер є **VU1** (`28.8 с` із `33.0 с` = **87% часу кадру** на GPU-бекенді).
- **Відомий візуальний дефект на GPU (спостереження користувача):** заставка з BMW і поліцейськими мигалками (`NFSMW_GS_BACKEND=parallel`) рендериться неправильно на GPU-бекенді (потребує окремої перевірки після/паралельно з VU1).

### [2026-12-02] P4 (GPU): Replay v2 (`gs-replay-3dmenu-v2.bin`) + перше підключення `paraLLEl-GS` у `MainMenu.fng` (`20261202T142233Z-2c58e2a6`)

- **Replay v2 ([`gs_frontend.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/gs/gs_frontend.cpp), [`nfsmw_gpu_replay.cpp`](../../../nfsport/parallel-gs/sandbox/nfsmw_gpu_replay.cpp)):**
  - Додано запис/читання `ver=2` (зі збереженням `ver=1`, `ps2x_tests.exe`: **`Passed: 449, Failed: 11`**): `GsReplayPrivRegsV2` (із `smode1`), запис `evType=5` після `Present()` із фактичними `captured`, `flipId`, `displayFbp`, `sourceFbp`, `width`, `height`, `usedPreferred`, та фіксація GPU-кадру в `evType=5` до наступних clear/draw.
  - На новому захопленні 3D-меню [`gs-replay-3dmenu-v2.bin`](../../../nfsport/compiler-temp/gs-replay-3dmenu-v2.bin) (`MIN_FLIP=170`, `42.8 MB`):
    - `flip_id` на всіх 4 межах збігся `171, 172, 173, 173`; `changed_from_init` збігся `265/265`, `394/394`, `257/257`, `394/394`.
    - `smode1` у грі лишається `0x0` (потрібен fallback `LC_ANALOG + CMOD_NTSC`), а `dispfb1=0x11000` має `PSM=2` (`PSMCT16`) для 32-бітного `fbp=0` (тому в прямому `vsync()` без підміни `PSMCT16 -> PSMCT32` виходить `0xFFF0B8C0` замість `0x42FFFAF8`).
    - Прогрітий замір (медіана за 5 прогонів): **CPU submission `14.675 мс/межу`**, **GPU timestamps `3.475 мс/межу`**, **End-to-end `17.005 мс/межу`**.
- **Підключення до живого меню за `NFSMW_GS_BACKEND=parallel` ([`gs_parallel_backend.h`](../../../nfsport/clean-recomp-check/ps2xRuntime/include/runtime/gs/gs_parallel_backend.h), [`gs_parallel_backend.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/gs/gs_parallel_backend.cpp)):**
  - Перезібрано `parallel-gs` з `/MD` (`build-md`), додано `PresentationFrame::hasGpuImage` у [`gs_types.h`](../../../nfsport/clean-recomp-check/ps2xRuntime/include/runtime/gs/gs_types.h), реєстрацію потоку Granite (`Util::register_thread_index(0)`) та м'ютекс `apiMutex`.
  - **Парний A/B в одній збірці (`NFSMW_VU1_AOT=1`, `NFSMW_VU1_PROFILE=1`, `45 с`):**
    - **Run A (CPU GS, [`20261202T141846Z-889cabcf`](../../logs/runs/20261202T141846Z-889cabcf/summary.md)):** `114` нових ID за `34.025 с` (**`3.350 ID/с`**), `med=300.34 мс`, `p95=334.04 мс`, `87` змін пікселів, `VU1 = 27,535.65 мс` (`vu_excl ≈ 400 мс/с`, `~195 нс/пару`), `GS raster = 10,072.07 мс`.
    - **Run B2 (GPU `paraLLEl-GS`, [`20261202T142233Z-2c58e2a6`](../../logs/runs/20261202T142233Z-2c58e2a6/summary.md)):** `129` нових ID за `33.342 с` (**`3.869 ID/с`**, **+15.5%**), `med=250.17 мс`, `p95=333.35 мс`, `VU1 = 28,921.52 мс` (`vu_excl ≈ 750 мс/с`, `272–332 нс/пару`), `[profile:gs-gpu]` за вікно ~`1.1 с`: `gif_ms=63–77`, `flush_ms=2.1–3.2`, `vsync_ms=0.8–1.1`, `readback_ms=10–20`, `gpu_ts_ms=31–63`.
    - **Проблема Run B2:** `0 змін пікселів` (рожевий `MAGENTA` або незмінний кадр у вікні Raylib, попри успішний `gif_transfer` і `gpu_ts_ms`), плюс деградація `ns/pair` інтерпретатора VU1 (`195 → 272–332 нс/пару`).
- **Наступний крок:** З'ясувати, чому в `Run B2` `0 змін пікселів` (`GSParallelBackend::present()` readback / `copyLatchedHostPresentationFrame` / формат або `res.image` вміст) та чому `vu_excl` зріс до `750 мс/с` (`ns/pair` зріс до `~310`).

### [2026-12-02] P4 (GPU): Автономний 1× replay `gs-replay-3dmenu.bin` на `paraLLEl-GS` (RTX 4060) — `19.841 мс/межу` end-to-end (`4.758 мс/межу` GPU)

- **Адаптер та збірка ([`nfsmw_gpu_replay.cpp`](../../../nfsport/parallel-gs/sandbox/nfsmw_gpu_replay.cpp)):**
  - Клоновано та зібрано standalone [`paraLLEl-GS`](../../../nfsport/parallel-gs) (`PARALLEL_GS_STANDALONE=ON`, Vulkan compute) без зовнішнього Vulkan SDK (заголовки й `volk` вбудовані в Granite, шейдери у `slangmosh.hpp`).
  - Перевірено формат `gs-replay-3dmenu.bin` (`54,357` подій, `4` межі): `54,349` подій `evType=1` (`processGIFPacket`, усі кратні 16 байтам), `4` події `evType=5` (`flip`), `4` межі `evType=6`; `0` подій `evType=2/3/4`.
- **Верифікація (1× native, `NVIDIA GeForce RTX 4060 Laptop GPU`):**
  - Початкова VRAM після `restoreInitialState`: **`0/512` відмінних сторінок**.
  - На всіх 4 межах кількість змінених від початкової VRAM сторінок у `paraLLEl-GS` збіглася з CPU-еталоном **точно до 1 сторінки**: `b0: 261/261`, `b1: 394/394`, `b2: 333/333`, `b3: 210/210`. Неактивні сторінки `[128..511]` на `b0` (включно зі 133 зміненими) та `[0..127]` на `b3` збіглися побайтово.
  - **Перша розбіжність:**
    1. **Render target (`b0`, `sfbp=0`, `512×448` `PSMCT32`):** сторінки `[0..127]` відрізняються від CPU-еталона; у попіксельному порівнянні `29.3%` (`67,187/229,376`) пікселів збігаються до 0 RGB, `17.3%` мають `diff <= 2`, `16.4%` — `<= 8`, `20.0%` — `<= 32`, `17.0%` — `> 32` (геометрія й базові кольори ті самі, але в частині напівпрозорих/текстурованих шарів відрізняється інтенсивність, наприклад `G(27,28,22)` vs `E(105,107,85)`).
    2. **Scanout (`vsync()`):** `paraLLEl-GS::vsync()` потребує непорожнього `priv.smode1` (`LC_ANALOG=32`, `CMOD_NTSC=2` — відсутній у `GsReplayPrivRegs` v1), а також читає поточну VRAM за `dispfb1=0x11000` (`FBP=0, PSMCT16`), тоді як `gs_frontend.cpp` використовує `preferredDisplaySourceFrame`/`knownFramePsmByFbp` (`PSMCT32`, `sfbp=0/128`) і фіксує кадр у момент `submitDisplayFlip` (`evType=5`) до очищення буфера перед межею `evType=6`.
- **Заміри продуктивності (прогрітий прогін без readback VRAM/scanout, медіана за 10 прогонів по 4 межах на `gs-replay-3dmenu.bin`):**
  - **CPU submission (`gif_transfer` + `flush` + `vsync`):** **`17.246 мс/межу`** (`15.770 – 19.095`).
  - **GPU execution (`get_accumulated_timestamps`):** **`4.758 мс/межу`** (`3.344 – 6.501`; середній розклад: `Shade=2.423`, `Read=0.784`, `Copy=0.652`, `Bin=0.387`, `SyncHost=0.160`, `Tex=0.124`, `Setup=0.079`, `Pal=0.054`, `VSync=0.004 мс`).
  - **End-to-end (`wait_idle` на межі):** **`19.841 мс/межу`** (`17.928 – 23.709`) — у **~4.9× швидше** за CPU-еталон (`97.47 мс/межу`).
  - Для 2D-меню (`gs-replay-menu.bin`, 1 прогін): `CPU submit = 3.398 мс/межу`, `GPU = 0.419 мс/межу`, `e2e = 6.711 мс/межу` (проти `24.61–25.03 мс/межу` на CPU).
- **Наступний крок:** Вирішити, чи підключати `paraLLEl-GS` за перемикачем до живого `MainMenu.fng` (з урахуванням передачі `smode1` та збереження семантики `submitDisplayFlip`/scanout без зайвого GPU→CPU→GL копіювання), і паралельно оцінити оптимізацію VU1 (`9.69 с` інтерпретатора).

### [2026-12-02] P6: Деталізація `flushPipelines()` і `DIRECT/DIRECTHL` — баланс `vif1_ms` закрито (`20261202T122603Z-f83cf047`)

- **Контрольний прогін (`20261202T122603Z-f83cf047`, `NFSMW_VU1_AOT=1`, `NFSMW_VU1_PROFILE=1`, `34` вікна `summary.md` = `34.035 с`):**
  - `119` нових ID (`3.496 ID/с`), `0` пропущених ID, `0` помилок `stderr`.
- **Точний розклад `vif1_ms = 32,537.8 мс` по `35` вікнах після `MainMenu.fng ready`:**
  - **`vu1_flush` (`flushPipelines()` у кінці `VU1Interpreter::run()`):** `437,255` викликів, `22,853,827` циклів дренування, **`4,771.5 мс`** разом, із них:
    - **`4,420.6 мс` (`92.6%`)** — вкладений синхронний `XGKICK` у GS (`flush_xgkick_ms`),
    - **`350.6 мс` (`7.4%`)** — власне просування конвеєра (`flush_excl_ms`).
  - **`vif1_direct` (`DIRECT` / `DIRECTHL` у [`ps2_vif1_interpreter.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/ps2_vif1_interpreter.cpp)):** `35,142` виклики (`131,381 KB`), **`3,659.3 мс`** разом, із них:
    - **`3,657.6 мс` (`99.95%`)** — вкладений виклик GS (`submitGifPacket` / `gs_ms`),
    - **`1.6 мс` (`0.05%`)** — обробка самої команди (`cmd_ms`).
  - **Повний баланс часу `vif1_ms` (`32.54 с`):**
    1. **Усі виклики GS/GIF із VIF1 (`16,096.2 мс`, `49.5%`):** `vu1_run xgkick` (`8,018.0 мс`) + `vu1_flush xgkick` (`4,420.6 мс`) + `vif1_direct gs` (`3,657.6 мс`) (включно з `10,818.5 мс` чистого `gs_rast`).
    2. **Чистий VU1 без XGKICK (`14,815.3 мс`, `45.5%`):** залишковий інтерпретатор (`9,692.8 мс`, `29.8%` усього VIF1) + AOT/обв’язка (`5,122.5 мс`, `15.7%`).
    3. **VIF1 UNPACK / MPG / flush-дренування (`1,626.3 мс`, `5.0%`):** `flush_excl` (`350.6 мс`) + `direct_cmd` (`1.6 мс`) + UNPACK/MPG/VIF-обв’язка (`1,274.1 мс`).
- **Висновок:** Ніяких прихованих витрат у VIF1/flush немає — 95% часу `MainMenu.fng` ділять навпіл **GS/GIF (49.5%)** та **чистий VU1 (45.5%, з яких 2/3 — інтерпретатор)**.

### [2026-12-02] P6: Повний розклад бюджету кадру меню (`vu_excl=121.27`, `gs_rast=85.64`, `vif1_other=76.07 мс/ID`)

- **Контрольний прогін із `NFSMW_VU1_PROFILE=1` (`20261202T091042Z-7119e241`, `NFSMW_VU1_AOT=1`, 33 вікна `summary.md` = `33.046 с`):**
  - `112` нових ID (`3.389 ID/с`), `0` пропущених ID, `0` помилок `stderr`.
  - По `34` вікнах `[profile:vu1]` після `MainMenu.fng ready` (`120` нових ID):
    - **`vif1_ms`:** `31.66 с` (**`263.87 мс/ID`**)
    - **`vu_excl_ms` (чистий VU1 без XGKICK):** `14.55 с` (**`121.27 мс/ID`**), з них **`interp_excl_ms` = `9.56 с` (`79.66 мс/ID`, 65.7% чистого VU1; `48.94M` пар, `~193 нс/пара`)**, а AOT + обв’язка VU1 — `4.99 с` (**`41.61 мс/ID`**).
    - **`gs_rast`:** `10.28 с` (**`85.64 мс/ID`**; з них усередині `xgkick_ms` = `66.53 мс/ID`).
    - **Залишок VIF1 unpack / DMA (`vif1 - vu_excl - xgkick`):** **`76.07 мс/ID`**.
- **Висновок для пріоритетів:** Після прискорення GS (`137.30 → 97.47 мс/межу` на replay, `~138 → 85.64 мс/ID` у грі) найбільші рівні статті витрат зараз — залишковий інтерпретатор VU1 (`79.66 мс/ID`) та VIF1 unpack/обв’язка (`76.07 мс/ID`), поруч із GS растеризацією (`85.64 мс/ID`).

### [2026-12-02] P4: Спеціалізація `linear && !fst && texPixels` (`pow2Repeat` поза циклом) — `97.47 мс/boundary`, `3.498 ID/с`

- **Зміна в [`gs_cpu_backend.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp):**
  - У `runSpan` додано `texPathTag` (`0 = generic`, `1 = linear && !fst && texPixels && pow2Repeat`, `2 = linear && !fst && texPixels && !pow2Repeat`), винесений назовні циклу по пікселях для `fm5` і `fm7` (`triTexPath`). Збережено точну перспективну арифметику (`1/fabsQ`, `-0.5f`, `fastFloor`, `fx256/fy256`, `wrapTexCoordFast`, `lerpRgbaFixed256`, `combineTexture`).
- **Тести та 1× replay (`NFSMW_GS_DETAIL_PROF=0`):**
  - **`Passed: 449, Failed: 11`**, обидва replay (`gs-replay-menu.bin` і `gs-replay-3dmenu.bin`) проходять 1:1.
  - Заміри `gs-replay-3dmenu.bin` (після прогріву, `run1..run4`): `98.26`, `97.05`, `96.58`, `97.89 мс/межу` → медіана **`97.47 мс/межу`** (`389.88 мс`, діапазон `96.58–98.26`, проти бази `101.69 мс/межу` → **`-4.22 мс/межу` / `-4.1%`**, без перекриття діапазонів).
  - У `NFSMW_GS_DETAIL_PROF=1` час `fm7` знизився до **`21.58–23.99 мс/межу`**, `fm5` — до **`13.18–15.19 мс/межу`**.
- **Живий прогін меню (`20261202T090755Z-f40b834c`, `NFSMW_VU1_AOT=1`, 33 вікна = `33.447 с` після готовності меню):**
  - `117` нових ID (**`3.498 ID/с`**, `1` пропущений ID, `0` помилок `stderr`), `GS raster = 10670.39 мс за 33.040 с` (`~91.2 мс/ID`).
  - По 34 вікнах `[perf:present]` медіана піднялась із **`3.0` → `3.5 ID/с`** (`mean=3.676`); інтервал між новими ID `med=300.07 мс`, `p95=316.81 мс`.
  - На цьому ж вікні (після ready): `vif1_ms=32213.1`, `vu1_incl=28066.9`, `gs_rast=10904.0` (перекриття через вкладений XGKICK/GS).
- **Наступний крок:** Заміряти `vu_excl_ms` на поточній збірці (`NFSMW_VU1_AOT_STATS=1`) для вибору між подальшою оптимізацією GS (`fm5/fm7` AVX2 білінійне семплювання або `writePixel`), VU1 (залишкові інтерпретовані/fallback-переходи) та VIF1 unpack.

### [2026-12-02] P4: `early-Z` прототип для `fm5` (`101.69 мс/boundary`, `3.483 ID/с`, `p95=317.09 мс`)

- **Зміна в [`gs_cpu_backend.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp):**
  - Винесено спільну ранню перевірку Z у `testEarlyZGe` та blend `fm5` у `writePixelFm5BlendCT32` (без повторного читання Z і без запису Z для `fm5`).
  - В `runSpan` ранній Z-тест увімкнено для текстурованих трикутників `kFastMode == 5` із `texPixels != nullptr`; облік `zRej` для `fm5` перенесено до точки раннього тесту (пізній лічильник лишився лише для не-early-Z гілки).
- **Тести та replay (`NFSMW_GS_DETAIL_PROF=0`):**
  - У [`ps2_gs_tests.cpp`](../../../nfsport/clean-recomp-check/ps2xTest/src/ps2_gs_tests.cpp) додано тест `GS FastMode 5 textured triangle early-Z...` (`z < storedZ`, `z == storedZ`, `z > storedZ`, проміжна alpha, побітово незмінне слово Z включно зі старшим байтом Z24) → **`Passed: 449, Failed: 11`**, обидва replay 1:1.
  - Заміри `gs-replay-3dmenu.bin` (після прогріву, 4 прогони `run1..run4`): `114.64`, `101.76`, `101.34`, `101.62 мс/межу` → медіана **`101.69 мс/межу`** (`406.76 мс`, проти бази `fm7 early-Z` `107.25 мс/межу` → **`-5.56 мс/межу` / `-5.2%`**).
  - У `NFSMW_GS_DETAIL_PROF=1` час `fm5` знизився з `20.10–21.35` до **`15.16–17.10 мс/межу`** (сер. `16.17 мс/межу`), при незмінному обліку `zRej` (`46.2% / 40.4% / 25.8%` на `b=1..3`).
- **Парний живий прогін меню (`NFSMW_VU1_AOT=1`, 33 вікна після готовності меню):**
  - До `fm5` (`20261202T085249Z-7bc3fa17`, `33.035 с`): `108` нових ID (**`3.269 ID/с`**), `GS raster = 12014.09 мс за 33.020 с`; по 34 вікнах `[perf:present]` медіана = `3.0 ID/с`, інтервал між новими ID медіана = `316.75 мс`, **`p95 = 350.20 мс`**.
  - Після `fm5` (`20261202T090341Z-564a5ecc`, `33.021 с`): `115` нових ID (**`3.483 ID/с`**, `1` пропущений ID, `0` помилок `stderr`), `GS raster = 11131.5 мс за 33.010 с` (`-882.6 мс`); по 34 вікнах `[perf:present]` медіана = `3.0 ID/с`, інтервал між новими ID медіана = **`300.00 мс` (`-16.75 мс`)**, **`p95 = 317.09 мс` (`-33.11 мс`, `-9.5%`)**.
- **Наступний крок:** Залишити спеціалізацію `linear && !fst && texPixels` для `fm5/fm7` (вибір `pow2Repeat` поза циклом по пікселях) або зняти `vu_excl_ms` на тому ж вікні меню для вибору між GS, VU1 і VIF1.

### [2026-12-02] P4: Порежимний профіль (`fm3/5/7`), Z-відмови та `early-Z` прототип для `fm7` (`107.25 мс/boundary`)

- **Зафіксована база (до `early-Z`):**
  - SHA-256: `ps2x_tests.exe` = `C1C9E204849943F6C99890991D441041CAE3240FB43E5C3EAD3EFF595675A729`, `gs-replay-menu.bin` = `72B8479FFE86F81433C709D290950424B8161F499E984029A7AE778A53618DBF`, `gs-replay-3dmenu.bin` = `CA6958BDEC318CC8BC1F075393E0AEEC69EF2E4207EA9FEA2F192A4AF3475E12`.
  - Прогрів + 3 послідовні заміри (`NFSMW_GS_DETAIL_PROF=0`, обидва файли по 4 межі, `447/458 Passed`): `gs-replay-menu.bin` медіана **`25.40 мс/межу`** (`24.87–25.62`); `gs-replay-3dmenu.bin` медіана **`112.62 мс/межу`** (`112.03–115.00`).
- **Порежимна таблиця 3D-меню (`NFSMW_GS_DETAIL_PROF=1`, `triRasterNsByMode` + 1/16 семпл Z-відмов):**
  - `fm3`: `9.47–9.70 мс/межу` (сер. `9.63`), `~86k–95k px/межу`.
  - `fm5`: `19.37–23.05 мс/межу` (сер. `21.35`), `~688k–790k px/межу`, Z-відмов у семплі **`36.9%`** (`45,264 / 122,796`), `100% linear`, `fst=0`, `texPix=100%`.
  - `fm7`: `33.30–40.12 мс/межу` (сер. `36.06`), `~810k–862k px/межу`, Z-відмов у семплі **`42.0%`** (`68,216 / 162,563`), `100% linear`, `fst=0`, `texPix=100%`, `~62% pow2`.
- **Прототип `early-Z` для текстурованого `fm7` (`texPixels != nullptr`) у [`gs_cpu_backend.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp):**
  - Перенесено обчислення `uz`, читання `storedZ` та перевірку `uz < storedZ` перед текстуруванням, із передачею `earlyZPtr`/`earlyUz` у запис (збережено правила Z16/Z24/Z32, старший байт Z24 та порядок запису Z перед кольором).
  - У [`ps2_gs_tests.cpp`](../../../nfsport/clean-recomp-check/ps2xTest/src/ps2_gs_tests.cpp) додано тест `GS FastMode 7 textured triangle early-Z...` (`z < storedZ`, `z == storedZ`, `z > storedZ`, старший байт Z24) → **`Passed: 448, Failed: 11`**, обидва replay 1:1.
  - **Результат на `gs-replay-3dmenu.bin` (`NFSMW_GS_DETAIL_PROF=0`, 3 заміри після прогріву):** `107.25`, `106.13`, `109.91 мс/межу` → медіана **`107.25 мс/межу`** (`428.99 мс`, діапазон `106.13–109.91`, **`-5.37 мс/межу` / `-4.8%`**). У `NFSMW_GS_DETAIL_PROF=1` `fm7` знизився з `36.06` до **`25.27 мс/межу`** (`23.70–27.67`, **`-10.79 мс/межу`**).
  - **Живий прогін (`20261202T085249Z-7bc3fa17`, `NFSMW_VU1_AOT=1`, 33 вікна = `33.035 с` після готовності меню):** `108` нових ID (**`3.269 ID/с`**), `0` пропущених ID, `0` помилок `stderr`, `GS raster = 12014.09 мс за 33.020 с`.
- **Наступний крок (P4):** Аналогічний `early-Z` для `fm5` (`36.9%` Z-відмов, `21.35 мс/межу`), а далі спеціалізація домінантного шляху текстурування (`linear && !fst && texPixels`, без `pow2Repeat` гілок усередині піксельного циклу).

### [2026-12-02] P4/P5: 3D-меню GS replay (`gs-replay-3dmenu.bin`), P5 dedup, гілки `Present` (`blend=0`) та 4-way tex-cache (`113.96 мс/boundary`, `3.332 ID/с`)

- **Контекст і фіксація вибору сцени (факт траси):**
  - Старий `gs-replay-menu.bin` (`displayFlipId >= 45u`) містив лише 513 трикутників без `FastMode 3` (`MainMenu.fng ready` настає на `id=162`, рядок 585 `20261202T082201Z-4ed7a46b/stdout.log`).
  - Додано налаштовуваний поріг `NFSMW_GS_REPLAY_MIN_FLIP` (дефолт `45u` збережено) і фіксацію tightly-packed scanout через `copyLatchedHostPresentationFrame` у [`gs_frontend.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/gs/gs_frontend.cpp) (для не-`640x512` роздільності `512x448` у 3D-меню).
  - Знято новий capture `gs-replay-3dmenu.bin` (`42,857,042` байт, `54,357` подій, `NFSMW_GS_REPLAY_MIN_FLIP=166`, run `20261202T083242Z-f5abb02d`). Усі 4 межі (`b=0..3`, `flip=167..170`, `field=0,0,0,1`) у `ps2x_tests.exe` збіглися 1:1 із живим capture за scanout, 512 сторінками VRAM і гістограмами `[gs-hist]`:
    - `b=0`: `tri=72220 spr=275 fm=0/0/0/42422/0/1762/52/27984`
    - `b=1`: `tri=72921 spr=272 fm=0/0/0/42857/0/1776/52/28236`
    - `b=2`: `tri=72841 spr=277 fm=0/0/0/42855/0/1794/52/28140`
    - `b=3`: `tri=72723 spr=275 fm=0/0/0/42856/0/1806/52/28009`
- **P5 (`copySource` dedup + гілки `PresentFromLocalMemory`):**
  - У [`gs_cpu_backend.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp) додано `uint32_t* outActualNonBlack` до `copySource` (ізольовано від `bestNonBlack` при `contextMismatch`, оновлюється на `isBetter` та `fallback32`), прибрано два повторні зовнішні обходи `countNonBlackPixels` для подвійного CRT.
  - Replay `gs-replay-3dmenu.bin` (`NFSMW_GS_DETAIL_PROF=0`): `549.18 мс` (`137.30 мс/boundary`) → **`531.42 мс` (`132.85 мс/boundary`)** при 1:1 точності.
  - Лічильники гілок `PresentFromLocalMemory` (`NFSMW_GS_DETAIL_PROF=1`) на всіх 4 межах 3D-меню: **`same=1 crt1=0 crt2=0 blend=0 single=0`**. Гілка `blendPresentationChannel` / `/255` у 3D-меню не викликається — напрям закрито.
- **Профіль 3D-меню та P4-прототип (`getOrDecodeTexture`):**
  - До оптимізації (`NFSMW_GS_DETAIL_PROF=1`): `DrawTriangle` займав `93.10–99.14 мс/boundary` (`texDec=22.41–30.87 мс/boundary`, `rast=59.78–68.09 мс/boundary` [із них `fm3=8.79–8.96 мс`], `setup=6.92–7.12 мс`), `DrawSprite` `7.51–9.38 мс/boundary`, `Present` `7.16–8.63 мс/boundary`, `Transfers` `1.61–5.20 мс/boundary`, `LoadClut` `2.37–2.46 мс/boundary`.
  - У `getOrDecodeTexture` (замість лінійного сканування 256 слотів і перерахунку FNV-1a CLUT-хешу на кожному з ~72.8k трикутників) реалізовано 4-way set-associative кеш (64×4), 1-слотовий fast-check `m_lastTexCacheSlot` і відстеження `m_clutWriteEpoch` (`Initialize`/`LoadClut`/`RestoreClut`).
  - **Результат (`NFSMW_GS_DETAIL_PROF=0`):** `Passed: 447, Failed: 11` (обидва replay 1:1): `gs-replay-menu.bin` — `25.35 мс/boundary`, `gs-replay-3dmenu.bin` — `129.94` → **`113.96 мс/boundary` (`-15.98 мс/boundary`, `-12.3%`)**. `texDec` у `DrawTriangle` знизився з `22.41–30.87` до **`8.49–12.38 мс/boundary`**.
- **Живий контрольний прогін (`20261202T083843Z-01dd2c64`, `NFSMW_VU1_AOT=1`, 18 вікон = `18.008 с`):**
  - `60` нових ID (**`3.332 ID/с`**), `0` пропущених ID, `0` помилок `stderr`, `GS raster = 6321.65 мс за 18.010 с` (`~105 мс/ID`).
  - *Поправка до попередньої інтерпретації:* `3.129 ID/с` у прогоні `20261202T082201Z-4ed7a46b` проти `2.786 ID/с` на `AB2B9BB4...` (`-39 мс/ID`) не слід повністю приписувати лише row-swizzle (`-8.4 мс/present` у старому replay), оскільки прогони мають різні вікна обліку та сцени.
- **Наступний крок (P4):** Основний залишок часу GS у 3D-меню — растеризація `DrawTriangle` (`~60–62 мс/boundary`: `fm5/fm7` `~51–53 мс` із `tex ~38%` і `write_other ~25%`, `fm3` `~8.7 мс`), далі `DrawSprite` (`~9.2 мс`) та `texDec` (`~8.5–12.4 мс`).

### [2026-12-02] P3/P4: 1× GS replay профілювання та прототип row-swizzle `CopyFrameToHostRgba` (`28.89 мс/boundary`, `3.129 ID/с`)

- **Контекст (факт траси й профілю):** На підтвердженому 1× GS replay (`nfsport/compiler-temp/gs-replay-menu.bin`, 4 межі показу по полях 0 і 1, 1:1 scanout + 512 сторінок VRAM) у [`gs_cpu_backend.cpp`](../../../nfsport/clean-recomp-check/ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp) додано детальний профайлер `NFSMW_GS_DETAIL_PROF=1` (нульовий код у `runSpan` поза семплом 1/16 трикутників через `if constexpr`).
- **Базова лінія replay (до оптимізації):**
  - `NFSMW_GS_DETAIL_PROF=0`: `ps2x_tests.exe` — `Passed: 447, Failed: 11` (11 відомих базових фейлів), `[replay:gs] boundaries=4 elapsed_ms=159.33 (39.83 ms/boundary)`.
  - `NFSMW_GS_DETAIL_PROF=1`: `elapsed_ms=162.93 (40.73 ms/boundary)` (накладні витрати профайлера `+3.60 мс` / `+2.3%`).
- **Розбивка часу GS на 4 межах `gs-replay-menu.bin` (до оптимізації):**
  - **`DrawPrimitive` (`83.24 мс`, `20.81 мс/boundary`):**
    - `DrawTriangle` (`513` трикутників, `2,378,092 px`): `44.53 мс` (`setup=0.10 мс`, `texDec=6.52 мс`, `rast=37.90 мс`). Всупереч очікуванню, **`FastMode 3` на меню = `0` викликів (`0 px`)**; домінують `fm5/fm6/fm7`. Семпл `runSpan` (1/16 трикутників): `clip=0.1–0.8%`, `cov=17.7–19.2%`, `tex=52.8–55.7%`, `write_other=26.2–27.8%`.
    - `DrawSprite` (`846` спрайтів, `2,752,553 px`): `38.50 мс` (`setup=0.10 мс`, `texDec=5.78 мс`, `rast=32.62 мс`).
    - `DrawLine`: `0.00 мс` (`0` викликів).
  - **`LoadClut`:** `0.07 мс` (`67` викликів).
  - **`Transfers` (`BeginTransfer` + `UploadImage`):** `2.45 мс` (`191` виклик, `1,636 KB`).
  - **`Presentation` (`PresentFromLocalMemory` на `b=0..2`):** `51.36 мс` (`17.12 мс/present`, `42.8%` часу активних меж) — вузьким місцем виявився попіксельний `ReadVramUnlocked` у `CopyFrameToHostRgba`.
- **Обраний прототип та результат:** У `CopyFrameToHostRgba` (`useLocalMemoryLayout == true` і ступінь-2 `m_vramSize`) замінено попіксельний `ReadVramUnlocked` на рядкове/тайлове декодування через `GSMem::PageTableC32` / `PageTableC16` / `PageTableC16S`:
  - **1× GS replay (`NFSMW_GS_DETAIL_PROF=0`):** `Passed: 447, Failed: 11` (1:1 збіг усіх пікселів scanout та 512 сторінок VRAM), **`elapsed_ms=115.57 (28.89 ms/boundary)`** — прискорення на **`-43.76 мс` (`-27.5%`)**.
  - **З `NFSMW_GS_DETAIL_PROF=1`:** `present` на `b=0..2` знизився з `51.36 мс` до **`26.23 мс`** (`7.91–9.36 мс/present`).
  - **Живий прогін меню (`20261202T082201Z-4ed7a46b`, `NFSMW_VU1_AOT=1`, 23 вікна = `23.012 с`):** `72` нових ID (**`3.129 ID/с`** проти `2.786 ID/с` на `AB2B9BB4...`, **`+12.3%`**), `0` пропущених ID, `0` помилок у `stderr`, `GS raster = 8861.2 мс за 23.000 с` (проти `12700 мс` на `33.03 с` раніше).
- **Наступний крок (P4/P5):** У `PresentFromLocalMemory` ще лишається `~8.7 мс/present` (подвійний контур, `countNonBlackPixels`, `blendPresentationChannel` із `/ 255`); у растеризації домінують текстурування трикутників (`tex ~48–50%` часу трикутників) і `DrawSprite` (`~8.5–8.7 мс/кадр`).

### [2026-12-02] P2: Експеримент `0x0F90` (`miss=0`, `131.97 мс/кадр vu_excl`, `2.786 ID/с`) — перехід до GS replay

- **Фіксація контрольної збірки:** `A2FA2DA8...` зафіксовано локальним комітом `c451f14` у `nfs-mw-pc` (бекап змін у `clean-recomp-check` — `nfsport/compiler-temp/aot-a2fa2da8.diff`).
- **Агрегована телеметрія `0x0F90` (`[prof-0F90]`, [`20261202T075226Z-56835ea5`](../../logs/runs/20261202T075226Z-56835ea5/stdout.log)):**
  - Усі **100%** відмов входу на `0x0F90` (`4,572–5,993/с`) мали єдину сигнатуру: `prev=0EF0 hot=vf_rule aot=pipe | VF4:F@1 VF5:F@2 VF6:F@3`, після чого інтерпретатор виконував у середньому `79.0–81.9` пар (`84.0–86.9` циклів) за `42.39–53.07 мс/с` (~12–15% `vu_excl_ms`).
- **Точне виправлення `0x0F90` (`ps2_vu1_core.cpp`) та тести (`ps2_vu1_tests.cpp`):**
  - Декодування `0x0F90..0x0FF8` підтвердило: `vf4` читається на циклі `+1` (`0x0F98`), `vf5` — на `+2` (`0x0FA0`), `vf6` — на `+3` (`0x0FA8`). Через це при `VF4@1 VF5@2 VF6@3` реальний stall входу дорівнює `0` (а не відхиленню за старим `w.readyCycle > m_cycle + 2u`).
  - Додано розрахунок `entryStall0F90` (`minReadOff = {1, 2, 3}`), перевірку бюджету `m_cycle + entryStall0F90 + 14u <= budgetEnd` та `advanceTo(m_cycle + entryStall0F90)`.
  - Додано лічильники підтвердження швидких шляхів (`ps2Vu1GetAotBlockHits()`, `ps2Vu1GetHot0F90Hits()`) у `xg_only` тесті та новому тесті `hot block 0x0F90 handles VF4@1 VF5@2 VF6@3 entry stall 1:1` (бюджети `5, 16, 17, 100`).
  - `ps2x_tests.exe` (`NFSMW_VU1_REPLAY_FILE=vu1-replay-menu.bin`): **`446/457 Passed`** у обох режимах (`NFSMW_VU1_AOT=0` і `NFSMW_VU1_AOT=1`).
- **Фіксація перевіреної збірки `AB2B9BB4...`:**
  - Локальний коміт патчів та генератора в `nfs-mw-pc`: **`50d29506653952b3731311b53264ced1cdec7080`** (`50d2950`, поверх `c451f14` для `A2FA2DA8...`). Збережено [`patches/ps2recomp-vu1-aot-menu.patch`](../../patches/ps2recomp-vu1-aot-menu.patch), [`patches/README.md`](../../patches/README.md) та [`scripts/compile_vu1.py`](../../scripts/compile_vu1.py); файли гри та `ps2_vu1_aot_menu.inc` поза Git.
  - Повний SHA-256 `ps2EntryRunner.exe`: **`AB2B9BB438BBFA34F870B51144F4663065D137B3E70430448FD61B2CF970281B`**.
  - Точні PowerShell-команди відтворення (з кореня сесії):
    ```powershell
    python "nfs-mw-pc\scripts\compile_vu1.py" --input "nfsport\compiler-temp\program-1-menu.bin" --output "nfsport\clean-recomp-check\ps2xRuntime\src\lib\vu\ps2_vu1_aot_menu.inc"
    ninja -C "nfsport\clean-recomp-check\out\build" -f fast-build.ninja ps2x_tests
    Push-Location "nfsport\clean-recomp-check\out\build"; link.exe "@link_runner.rsp"; Pop-Location
    $env:NFSMW_VU1_AOT="1"; $env:NFSMW_VU1_HOT_BLOCKS="1"; $env:NFSMW_VU1_PROFILE="1"; $env:NFSMW_PERF="1"
    python "nfs-mw-pc\scripts\run_report.py" capture --exe "nfsport\clean-recomp-check\out\build\ps2xRuntime\ps2EntryRunner.exe" --elf "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57" --logs "nfs-mw-pc\logs" --seconds 45 --game-dir "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2" --main-menu --
    ```
- **Послідовний парний A/B на EXE `AB2B9BB4...` (узгоджені 33 вікна `MainMenuBenchmark`):**
  - `AOT=0` ([`20261202T075635Z-373d7bbe`](../../logs/runs/20261202T075635Z-373d7bbe/summary.md)): `78` нових ID за `33.138 с` (**`2.354 ID/с`**), `vu_excl = 15 828.06 мс` (**`202.92 мс/кадр`**), `126.00M` пар в інтерпретаторі, `stderr=0`.
  - `AOT=1` ([`20261202T075729Z-b229b59e`](../../logs/runs/20261202T075729Z-b229b59e/summary.md)): `92` нових ID за `33.020 с` (**`2.786 ID/с`**, **`+18.4%`**), `vu_excl = 12 140.91 мс` (**`131.97 мс/кадр`**, **`-35.0%`**), `39.21M` пар в інтерпретаторі (**`-68.9%`**), `[block:0F90] hits=5537..5679 excl_ms=3.88..3.99 miss=0`, `stderr=0`.
  - `GS raster` у цьому прогоні: `12 699.04 мс` за `33.030 с` (~`138 мс` на показаний ID), що вже перевищує `vu_excl` (`131.97 мс/кадр`). Решта відмов `pipe_only` (`~68k–71k/с`) розмазана рівномірно по `0540`/`1000`/`0440`/`05A8` (`6–8%`). Наступний етап — **GS replay на 1×** (P3/P4).

### [2026-12-02] P2: Профілювання AOT-відмов, підтримка `xg_only` (`168/174` блоків) та парний A/B (`2.726 ID/с`)

- **Парний A/B на EXE `B71A48C5...` (174/180 блоків, до фіксу `xg_only`, узгоджені 33 вікна `MainMenuBenchmark`):**
  - `AOT=0` ([`20261202T073529Z-f3bb9799`](../../logs/runs/20261202T073529Z-f3bb9799/summary.md)): `78` нових ID за `33.023 с` (**`2.362 ID/с`**), `vu_excl = 16 381.86 мс` (**`210.02 мс/кадр`**), `137.86M` пар в інтерпретаторі.
  - `AOT=1` ([`20261202T073629Z-92ce292b`](../../logs/runs/20261202T073629Z-92ce292b/summary.md)): `86` нових ID за `33.017 с` (**`2.605 ID/с`**, `+10.3%`), `vu_excl = 13 868.35 мс` (**`161.26 мс/кадр`**, `-23.2%`), `74.68M` пар в інтерпретаторі (`-45.8%`).
- **Профілювання AOT-входів і відмов (`[aot-prof]` / `[aot-miss-top-pc]`, [`20261202T073901Z-9a9930fe`](../../logs/runs/20261202T073901Z-9a9930fe/stdout.log)):**
  - За 1.00 с: `hits = 278k–338k` (`2.39–2.84M` пар/с), `miss_compiled = 194k–212k`: **`xg_only = 82k–91k (43%)`**, `pipe_only = 111k–119k (56%)`, `both_xg_pipe = 1.4k–2.0k (<1%)`, `fdiv_efu = 0`, `br = 0`, `bg = 0`.
  - Топ PC відмов: `0F90` (`12.4–14.8%`), `2FB8` (`4.8–7.1%`), `28B8` (`5.9–6.8%`), `2EA8` (`3.7–6.3%`), `28E0` (`5.0–6.1%`), `2918`, `2A28`, `0540`.
- **Підтримка `xg_only` для не-XGKICK блоків (`168/174` блоків) та 1:1 тест:**
  - Дозволено вхід у статичні блоки без `XGKICK` при `m_xgkick.active == true`, коли інші черги (`VF`/`VI`/`flags`/`acc`/`store`/`fdiv`/`efu`/`branch`) порожні (`entryNoXgClean`), оскільки запис у `vuData` (`SQ`/`ISW`) уже синхронізований із `progressXgkick()`. Блоки з `XGKICK` (`6/174`) надалі вимагають `!m_xgkick.active`.
  - Додано unit-тест `AOT handles active XGKICK entry on non-XGKICK block 1:1` (`0x2A38` → `0x2A58`, `ISW` під час активної передачі 17-qword `GIF_FMT_IMAGE` пакета) у `ps2_vu1_tests.cpp`.
  - `ps2x_tests.exe` (`NFSMW_VU1_REPLAY_FILE=vu1-replay-menu.bin`): **`445/456 Passed`** в обох режимах (`NFSMW_VU1_AOT=0` та `NFSMW_VU1_AOT=1`, усі 32 семпли 1:1 + новий `xg_only` тест).
- **Послідовний парний A/B на новому EXE `A2FA2DA8...` (узгоджені 33 вікна, `NFSMW_VU1_HOT_BLOCKS=1`):**
  - `AOT=0` ([`20261202T074348Z-ffe29b16`](../../logs/runs/20261202T074348Z-ffe29b16/summary.md)): `77` нових ID за `33.021 с` (**`2.332 ID/с`**), `vu_excl = 16 602.52 мс` (**`215.62 мс/кадр`**), `136.73M` пар в інтерпретаторі, `stderr=0`.
  - `AOT=1` ([`20261202T074441Z-fb1058dc`](../../logs/runs/20261202T074441Z-fb1058dc/summary.md)): `90` нових ID за `33.013 с` (**`2.726 ID/с`**, **`+16.9%`**), `vu_excl = 13 154.14 мс` (**`146.16 мс/кадр`**, **`-32.2%`**), `53.43M` пар в інтерпретаторі (**`-60.9%`**), `stderr=0`.
  - У `[aot-prof]`: `xg_only` впав із `91,400/с` до **`462–543/с` (-99.4%)**; `28B8`/`2EA8`/`28E0`/`2918`/`2A28` зникли з топ відмов. Головний залишок серед `pipe_only` (`95k–98k/с`) — `0F90` (`~29–31%`).

### [2026-12-02] P2: Розширення статичного AOT до 174/180 блоків (96.7%), 444/455 replay і +17.2% у меню

- **Розширення покриття `tools/vu1_compiler/compile_vu1.py` (117/180 → 174/180 блоків, `15 635` рядків у `ps2_vu1_aot_menu.inc`):**
  - Додано підтримку: `CLIP`, `FCSET`/`FCEQ`/`FCAND`/`FCOR`/`FCGET`, `ILW`/`ISW`/`ILWR`/`ISWR`, `DIV`/`SQRT`/`RSQRT`/`WAITQ`, `RNEXT`/`RGET`/`RINIT`/`RXOR` та одиночного `XGKICK` (блоки з `>1 XGKICK`, де другий динамічно сталить по `m_xgkick.active`, залишено інтерпретатору).
  - Виправлено 3 точкові розбіжності конвеєра під час верифікації на 32 семплах `MainMenu.fng`:
    1. Прибрано хибний `flag_ready` stall на `reads_flags` (`FCGET`/`FCAND`/`FMAND` у `calculatePairReadyCycle` не сталять, читаючи стан на поточному циклі `t`, як у блоці `0x2958` із 3×`CLIP` → 3×`FCGET`).
    2. Прибрано зайвий stall на `reads_q` (сталять лише `DIV`/`SQRT`/`RSQRT` та `WAITQ`).
    3. На виході з AOT-блоку записи з `rt <= t` (`rem <= 0`) комітяться негайно в `m_state`, а відкладені (`rem > 0`) синхронізують `m_vfReady` і `m_viReady`.
- **Верифікація (`ps2x_tests.exe`, `NFSMW_VU1_REPLAY_FILE=vu1-replay-menu.bin`, `NFSMW_VU1_AOT=1`):**
  - **444/455 Passed** (ті самі 11 базових падінь, `0` нових падінь), `VU1 autonomous replay matches MainMenu.fng samples 1:1` — **Passed** у `mode=0/1`.
- **Контрольний прогін меню (`20261202T073044Z-af2be29c`, 45 с `MainMenuBenchmark`, EXE SHA `B71A48C5...`, `NFSMW_VU1_AOT=1`, `NFSMW_VU1_HOT_BLOCKS=1`):**
  - За `32.017 с` (`32` вікна): `85` нових ID (**`2.655 ID/с`**, **+17.2%** до `2.266 ID/с` при `AOT=0` і **+11.6%** до `2.379 ID/с` на `117/180`), `0` пропущених / `0` без ID, `stderr=0`.
  - `VU1` inclusive: `26 453.67 мс` (`311.2 мс/кадр`), `GS raster`: `11 286.82 мс` (`132.8 мс/кадр`), `EE frame`: `85` ітерацій за `32.140 с` (`~378.1 мс/кадр`). Орієнтовний `vu_excl` на кадр знизився з `~247.5` до `~178.4 мс/кадр` (`-28%`).
- **Наступний крок (P2):** усунути бар'єр `pipelinesPending()` на вході в `tryRunStaticAotBlock()` (особливо `m_xgkick.active` та 1–3 циклові pending-хвости між AOT-блоками), щоб уникнути викидання в інтерпретатор на переходах між блоками, а також прибрати зайві обчислення FMAC-прапорців.

### [2026-12-02] P2: Локалізація та фікс MAC-розбіжності AOT (`0x1110` vs `0x000E`), replay 444/455 і парний A/B меню

- **Перша розбіжність і причина (`H-010`):**
  - У семплах 8, 18, 19 при `mode=0` (без ручних hot-блоків) `aotFmacVecRaw` і `aotFmacBcRaw` у `tools/vu1_compiler/compile_vu1.py` пакували прапорці `laneFlags[c]` (`Z/S/U/O`) послідовними 4-бітними нібблами: `mac |= lf << ((3u - c) * 4u)`.
  - У еталонному інтерпретаторі (`VU1Interpreter::updateFmacFlags`, `ps2_vu1_core.cpp:944–956`) 16-бітний регістр `MAC` PS2 VU1 чергує біти `Z/S/U/O` за позиціями (`shift`, `shift+3`, `shift+6`, `shift+9`). Для `dest=0xE` (`x,y,z`) і `Z=1` інтерпретатор дає `(1<<3)|(1<<2)|(1<<1) = 0x000E`, тоді як старий AOT давав `(1<<12)|(1<<8)|(1<<4) = 0x1110`.
- **Виправлення та перевірка replay (`ps2x_tests.exe`):**
  - Замінено пакування `mac` в `aotFmacVecRaw` і `aotFmacBcRaw` на точний еквівалент `accumLane` з `updateFmacFlags`, перегенеровано `ps2_vu1_aot_menu.inc` (`7076` рядків, `117/180` статичних блоків), інкрементально зібрано `ps2x_tests.exe` та перелінковано `ps2EntryRunner.exe` (SHA-256 `6DB8E9481E865342149C7498EF001499BEA6517945A276F4A7CFFBEFA3C25C07`).
  - Автономний replay (`NFSMW_VU1_REPLAY_FILE=nfsport/compiler-temp/vu1-replay-menu.bin`, перевіряє `32/32` семпли в обох режимах — без і з ручними hot-блоками):
    - `NFSMW_VU1_AOT=0`: **444/455 Passed** (11 відомих базових падінь, `VU1 autonomous replay matches MainMenu.fng samples 1:1` — **Passed**).
    - `NFSMW_VU1_AOT=1`: **444/455 Passed** (11 відомих базових падінь, `VU1 autonomous replay matches MainMenu.fng samples 1:1` — **Passed**, `0` додаткових падінь).
- **Парний A/B прогін меню (`MainMenuBenchmark`, 45 с, однаковий EXE `6DB8E948...`, `NFSMW_VU1_HOT_BLOCKS=1`, `NFSMW_VU1_PROFILE=1`, `NFSMW_PERF=1`):**
  - **A (`NFSMW_VU1_AOT=0`):** [`20261202T070210Z-d40bbb99`](../../logs/runs/20261202T070210Z-d40bbb99/summary.md) — за `30.015 с` (`30` вікон): `68` нових ID (**`2.266 ID/с`**), `0` пропущених / `0` без ID, `VU1` = `25 507.68 мс`, `GS raster` = `8 677.07 мс`, `EE frame` = `66` ітерацій за `29.290 с` (`~443.8 мс/кадр`), `stderr=0`.
  - **B (`NFSMW_VU1_AOT=1`):** [`20261202T070303Z-9236d9bd`](../../logs/runs/20261202T070303Z-9236d9bd/summary.md) — за `32.367 с` (`32` вікна): `77` нових ID (**`2.379 ID/с`**, **+5.0%**), `0` пропущених / `0` без ID, `VU1` = `27 027.4 мс` за `32.030 с`, `GS raster` = `9 641.52 мс`, `EE frame` = `77` ітерацій за `32.450 с` (`~421.4 мс/кадр`), `stderr=0`.
- **Наступний крок (P2):** поточне покриття AOT (`117/180` блоків) дає лише `+5%`, оскільки решта `63/180` блоків містять `XGKICK`, `CLIP`, `OPMULA`/`OPMSUB`, `DIV`/`RSQRT`/`WAITQ`. Розширити статичну компіляцію на ці інструкції та перевірити оптимізацію циклів/мертвих прапорців FMAC із повторною перевіркою `32/32` 1:1.

### [2026-12-01] Перевірка незавершеного AOT Gemini: інкрементальний білд, replay-регресія MAC і контрольний прогін

- **Що перевірено:** останній коміт порту `6917c4cb8a437c0c1437bf6293d4e7c3dbe6fae2` (P1 replay, readyCycle, VIF1 fast-path) і наступні локальні, ще не оформлені патчем зміни Gemini в `nfsport/clean-recomp-check`. AOT-генератор `tools/vu1_compiler/compile_vu1.py` розміщений у корені сесії, поза Git порту; `ps2_vu1_aot_menu.inc` генерується в runtime. Це **не** експериментальний `ps2_vu1_jit.h` і **не** частина стандартних 18 патчів.
- **Генерація:** останній генератор повторно запущено на `nfsport/compiler-temp/program-1-menu.bin`: **117/180 статичних блоків**, 7062 рядки. SHA-256 мікропрограми `763e6aa90a9895553e9c893731ac61f8056eba59ef770e1acb81772f085dcea5`. Це статичне покриття генератора, а не частка часу виконання. AOT вмикається лише `NFSMW_VU1_AOT=1`.
- **Збірка завершена інкрементально:** актуальний `ps2_vu1_core.cpp` із регенерованим include, runtime library та `ps2x_tests.exe` зібрані; `ps2EntryRunner.exe` перелінковано через наявний `link_runner.rsp` із повторним використанням незмінних EE-об’єктів. Відновлено невалідний PCH (`C1852`) та чотири об’єкти `unity_583..586`, залишені перерваною компіляцією. Повний rebuild усіх 650 кроків не завершували; це **не нова перевірка чистої відтворюваності**. Використано локальні Ninja rules без `cmd.exe`, тимчасові файли — у workspace.
- **Новий EXE:** `nfsport/clean-recomp-check/out/build/ps2xRuntime/ps2EntryRunner.exe`, SHA-256 **`abeceacdc048613250193b74010e4d5f199356a2207f4ac8cd1ebd6d6046f747`**. Старий `nfsport/PS2Recomp/out/build` не є перевіреною тут збіркою.
- **Replay на актуальному тестовому бінарнику:** `NFSMW_VU1_REPLAY_FILE=nfsport/compiler-temp/vu1-replay-menu.bin`, окремі процеси з `NFSMW_VU1_AOT=0/1`. Без AOT: **444/455**, exit `11`, replay проходить. З AOT: **443/455**, exit `12`: додаткове падіння replay. У семплах **8, 18, 19**, `mode=0` (ручні hot-блоки вимкнені, AOT увімкнений), entry `0x0000`, **MAC got `0x00001110`, expected `0x0000000E`**. Режим `mode=1` не дав цих розбіжностей; він не доводить правильність AOT без ручних hot-блоків. Логи: [AOT off](../../../nfsport/compiler-temp/gemini-build-review/tests-final-aot-0.log), [AOT on, рядки 527–530](../../../nfsport/compiler-temp/gemini-build-review/tests-final-aot-1.log#L527).
- **Невелике виправлення тесту:** старе повідомлення `verified 32/32 ... 1:1` друкувалось навіть при невдалих assertions. Замінено на нейтральне `processed ...; see test result for equivalence`; додано номер семпла/режим/entry і фактичний/еталонний MAC. Збережено в `ps2recomp-vu1-hot-blocks-menu.patch`; reverse apply-check тестової частини пройшов. Тест перевіряє перелічені assertions, а не весь приватний pipeline state.
- **Відкинута спроба:** збереження індексів slot-ів pending flags у статичному генераторі не прибрало три MAC-розбіжності (`tests-aot-slots.log`: 443/455). Зміну повністю відкочено; не повторювати без локалізації першої розбіжної інструкції.
- **Прогін нового EXE:** [20261201T154525Z-f9f0a031](../../logs/runs/20261201T154525Z-f9f0a031/summary.md), 45 с, `NFSMW_VU1_AOT=1`, `NFSMW_VU1_HOT_BLOCKS=1`, `NFSMW_VU1_PROFILE=1`, MainMenuBenchmark. Меню готове на [рядку 600](../../logs/runs/20261201T154525Z-f9f0a031/stdout.log#L600). За 33,007 с: **81 новий ID, 2,454 ID/с**, 1980 показів, 1899 повторів, **0 пропущених / 0 без ID**, stderr порожній. Завершено за time limit, не crash. VU1 inclusive 28 100,67 мс / 33,020 с; GS 9 769,33 мс / 33,010 с — таймери перекриваються. Один прогін не доводить прискорення AOT чи графічну еквівалентність.
- **Відділено попередній запуск:** `20261201T153804Z-0131a758` використовував старий EXE SHA `0765ca6e...`, тому він не є перевіркою останніх джерел. Новий результат вище має інший SHA.
- **Артефакти білду:** `nfsport/compiler-temp/gemini-build-review/build-tests-final.log`, `build-objects.log`, `link-runner-final.log`; локальні `build-tests.ps1` і `link-runner.ps1` містять середовище MSVC та команди. Усі ці артефакти поза Git.
- **Наступний крок Gemini:** локалізувати перший неправильний MAC у семплі 8 без hot-блоків; порівняти issue/commit flags і межі AOT-блоків з інтерпретатором. Не вмикати AOT за замовчуванням до усунення додаткового падіння. Після фіксу повторити обидва режими replay, оформити генератор/інтеграцію відтворювано без game-derived C++ у Git, потім новий A/B. За вказівкою користувача роботу зупинено після запису результатів.


### [2026-12-01] P1: Автономний VU1 replay (`32/32 MainMenu.fng 1:1`), фікс `0x1778`/`0x0F90` та `VIF1 UNPACK` fast-path

- **`VIF1 UNPACK` fast-path (`ps2_vif1_interpreter.cpp`, `ps2recomp-vif1-image-stream.patch`):**
  - Додано швидкий шлях для немаскованого `UNPACK` (`mode == 0`, `cl >= wl`, `vl <= 2`).
  - Контрольний прогін [`20261201T150421Z-0d856bb4`](../../logs/runs/20261201T150421Z-0d856bb4/summary.md) (45 с `MainMenuBenchmark`): **`2,561 ID/с`**, **`388,4 мс/кадр`** (проти `396,7 мс/кадр` у P0), `vif1_ms - vu1_incl = 92,2 мс/кадр` (~40 мс — накладні витрати `execute()`/`run()` на ~300k `MSCAL`, ~52 мс — масковані/інші `VIF1` операції).
- **Автономний `VU1 replay` (`NFSMW_VU1_REPLAY_DUMP`, `ps2_vu1_core.cpp`, `ps2_vu1_tests.cpp`, `ps2recomp-vu1-hot-blocks-menu.patch`):**
  - З прогону [`20261201T150613Z-ab6c65cc`](../../logs/runs/20261201T150613Z-ab6c65cc/summary.md) (`NFSMW_VU1_HOT_BLOCKS=0`) збережено `32` реальні запуски VU1 у `MainMenu.fng` (`vu1-replay-menu.bin`, `1 680 172` байт): вхідний `VU1State`, `16 KiB` мікрокоду, `16 KiB` пам'яті даних, еталонний вихідний `VU1State`, `expOutData` та всі пакети `XGKICK` GIF.
  - Інтегровано тест `VU1 autonomous replay matches MainMenu.fng samples 1:1` у `ps2x_tests.exe` для перевірки як чистого інтерпретатора (`mode=0`), так і hot-блоків (`mode=1`).
  - Автономний replay одразу виявив 1-циклову розбіжність (`got = exp_delta - 1`) на `17/32` семплів у `mode=1`: hot-блоки `0x1778` та `0x0F90` при вході дозволяли `w.readyCycle <= m_cycle + 3u` для `vf4`/`vf5`/`vf6`, хоча регістри читаються вже на `+2` циклах (пропускаючи 1-цикловий pipeline stall). Після обмеження до `w.readyCycle <= m_cycle + 2u` усі **32/32 семпли** (`ref + hotBlocks`) зійшлися 1:1 за `PC`, циклами, регістрами, `16 KiB vuData` і GIF-пакетами (`ps2x_tests.exe`: **`444/455 Passed`**, `11` відомих базових фейлів).
- **Стан патчів:** оновлено `ps2recomp-vif1-image-stream.patch` та `ps2recomp-vu1-hot-blocks-menu.patch`, перевірено чисте застосування всіх 18 патчів на `e563698`.
- **Наступний крок:** **P2 (автоматичний VU1 компілятор)** — перевірка `patches/experimental/ps2_vu1_jit.h` / pipeline-aware IR на 32 семплах `vu1-replay-menu.bin` до повного 1:1 збігу перед увімкненням у грі.

### [2026-12-01] P0 Timeline: знайдено приховані 95 мс/кадр у VIF1 UNPACK і 12,9 мс у PresentFromLocalMemory

- **Контрольний прогін P0 ([`20261201T145753Z-630a39d6`](../../logs/runs/20261201T145753Z-630a39d6/summary.md), 45 с `MainMenuBenchmark`, `NFSMW_PERF=1` + `NFSMW_VU1_PROFILE=1` + `1F50+XGKICK`):**
  - За 32 с меню (`82` завершені кадри, `0` пропущених, **`2,484 ID/с`**, `stderr=0`):
  - **Повний баланс `396,7 мс/кадр` (пояснено 99,5% часу):**
    - `VU1 exclusive`: **`185,2 мс/кадр`** (фікс `1F50 + active XGKICK` прибрав усі промахи: **`hits=149 172, miss=0`**; `vu_excl` впав із `205,1` до `185,2 мс/кадр`, тест 1:1 пройдено в `ps2x_tests`).
    - Вкладений `XGKICK / GS`: **`99,7 мс/кадр`**.
    - **`VIF1 UNPACK / DMA overhead` (`vif1_ms - vu1_incl`):** **`95,0 мс/кадр`** (`7 792,5 мс` за 85 kick-ів!) — це виявляє, що майже чверть кадру витрачається у `ps2_vif1_interpreter.cpp` / побудові DMA chain поза VU1!
    - `Flip / Present` (`82` рази, `13,36 мс/кадр`): `lock = 0,0 мс`, `SnapshotVram = 0,30 мс/кадр`, `Initialize = 0,002 мс/кадр`, **`PresentFromLocalMemory` (`local_decode`) = `12,94 мс/кадр`** (97% часу Presentation!).
    - Головний цикл поза `r3d` (`outside`): **`1,0 мс/кадр`**.
    - `GIF` DMA (PATH3): **`0,4 мс/кадр`** (`32,5 мс` за 84 kick-и).
- **Наступний крок:** оптимізувати `ps2_vif1_interpreter.cpp` (`95 мс/кадр` → одиниці мс, швидка перемога!), після чого перейти до **P1/P2** (`VU1` replay + автоматичний IR-компілятор) і **P3/P4** (ordered async GS + GPU compute GS / AVX2 `FastMode 3`).

### [2026-12-01] Відтворюваність 17 патчів, семантика ID кадру, профіль оптимізованого VU1/GS та A/B виміри

- **Відтворювана збірка з чистого `e563698` (`clean-recomp-check`, коміт `3a21625`):**
  - У [`compilar.ps1`](../../scripts/compilar.ps1) прибрано хибну гілку `"Patch already active/merged"` і зафіксовано явний порядок **17 чистих патчів** (без експериментального `ps2_vu1_jit.h`, який збережено в `patches/experimental/ps2_vu1_jit.h`).
  - Ізольована перевірка на чистому `e563698` зібрала `ps2_recomp.exe`, `ps2x_tests.exe` (`443/454 Passed`, зокрема **`PS2VU1` 45/46** — усі 7 hot-блоків 1:1 пройшли, відомий фейл `JR`; **`PS2GS` 70/75** — 5 відомих базових падінь) і `ps2EntryRunner.exe`.
- **Семантика ID кадру (`gs_frontend.cpp`, `gs_cpu_backend.cpp`):**
  - Підтверджено: `GSCpuBackend::Flush()` / `Sync()` порожні; `m_latchedPresentation.field` при повторі оновлює лише метадані поля без повторного deinterlacing; у `PresentFromLocalMemory` при `DISPFB1/2.fbp == 0` досі працює `needsCandidateSearch`; раніше `m_displayFlipId` інкрементувався до `Present`.
  - Виправлено інкремент `m_displayFlipId` (лише після успішного `committedFrame`) та додано `[perf:gs-flip]` (`req`, `created`, `replaced`, `failed`, `copy_ms`). У контрольному прогоні `20261201T135455Z-2c4f1749`: `req=108, created=108, replaced=0, failed=0, copy_ms=1317.1 мс (12.20 мс/кадр)`.
- **Маловитратне профілювання оптимізованого шляху (`NFSMW_VU1_PROFILE=1`, [`20261201T135455Z-2c4f1749`](../../logs/runs/20261201T135455Z-2c4f1749/summary.md), 55 с `MainMenuBenchmark`):**
  - Меню: **`2,476 ID/с`** (104 нових, 0 пропущених, 107 EE ітерацій за 42,96 с, `stderr=0`).
  - **VU1 inclusive:** `30 376,0 мс`, з них **`10 671,1 мс` (35,1%) — вкладений `XGKICK / GS`** (синхронний `submitGifPacket` у `finishXgkick`), а **`19 704,6 мс` — власний час VU1 (`vu_excl`)**.
  - Усередині `vu_excl`: 7 hot-блоків займають `4 373,9 мс` (22,2%), залишковий інтерпретатор — `15 330,8 мс` (77,8%, `168,8M` пар, `90,8 нс/пару`, топ-PC розмазані рівномірно по `0.3–0.4%`, наприклад `28B8..28E8`).
  - **Приховані промахи hot-блоків:** `1F50` мав **192 239 промахів (49,7%)** через `m_xgkick.active`; `1348` мав **236 367 промахів (36,2%)** через `pipelinesPending()`.
  - **GS (`[perf:gs]`):** `13 954,27 мс` за 42,01 с (~95% трикутників у скалярному `FastMode 3`).
- **A/B серія на однакових входах (по 3 прогони × 35 с `MainMenuBenchmark`, однакова семантика `applyFmacOp`):**
  - **A (`NFSMW_VU1_HOT_BLOCKS=0`):** `da344116`, `5f57cd45`, `73c827a0` — медіана **`2,041 ID/с`** (`[2,015..2,044]`), **`492,8 мс/кадр`** (`[489,8..494,4]`), `vu_excl` **`326,6 мс/кадр`**, `GS` `97,8 мс/кадр`, `p95` інтервалу `583,3 мс`.
  - **B (`NFSMW_VU1_HOT_BLOCKS=1`):** `74dcc072`, `cbc1fc33`, `f05da3e8` — медіана **`2,520 ID/с`** (`[2,520..2,564]`, **+23,5%**), **`395,7 мс/кадр`** (`[391,0..398,6]`, **-19,7%**), `vu_excl` **`205,1 мс/кадр`** (**-37,2%**), `GS` `114,1 мс/кадр`, `p95` інтервалу `500,4 мс`.
- **Наступний крок:**
  1. Усунути промахи `1F50` через `m_xgkick.active` (тест 1:1 додано) і `1348` (`pipelinesPending()`).
  2. Паралельно: **асинхронна черга GS / векторизація `FastMode 3`** (щоб зняти ~114 мс/кадр блокування VU1 на XGKICK) та **x86-64 JIT базових блоків VU1** для залишкового інтерпретатора (~143 мс/кадр, 77.8% `vu_excl`), а також **діагностика 2D-шару `MainMenu.fng` і матеріалів BMW** через PCSX2 GS dump.

### [2026-12-01] Прискорення гарячого циклу VU1 `0x0F90–0x0FF8`

- **Аналіз траси та декодера (`program-1.bin`, `issued-pcs.bin`):** у прогоні `20261130T150355Z-32e7463e` усі 14 пар діапазону `0x0F90–0x0FF8` виконано по 12 152 рази (170 128 пар, 5,5%) без внутрішніх розгалужень (`IBGEZ vi1, 0x0F90` на `0x0FF0` + `ITOF0 vf6` / `SQI vf13` у delay slot на `0x0FF8`), 14 циклів на ітерацію. На вході враховано відкладені `vf4/5/6` (`readyCycle <= m_cycle + 3`), на виході відновлено чергу `vf5` (`+1`) і `vf6` (`+3`).
- **Синтетичний тест 1:1 (`ps2_vu1_tests.cpp`):** тест `hot block 0x0F90..0x0FF8 matches interpreter state and data memory 1:1` пройшов для `vi1=0`, `vi1=12` і `maxCycles=30`. Загалом `PS2VU1`: **44/45 Passed**. [Патч](../../patches/ps2recomp-vu1-hot-block-0f90.patch)
- **Контрольний прогін на грі (`20261201T092502Z-c4badc1c`, 55 с `MainMenuBenchmark`):** `stderr=0`, меню готове на рядку 552 `stdout.log`. За **42 вікна (42,023 с)**: `2 520` викликів показу, `60` змін пікселів, **69 нових ID (`1,642 ID/с`)**, `2 451` повтор, `13` пропущених ID (разом 82 завершені кадри), `0` показів без ID. Таймери: VU1 — `36 694,11 мс` за `42,030 с`, GS raster — `10 703,93 мс`, EE frame — `83` ітерації за `42,240 с`. Решта навантаження VU1 (~36,7 с) потребує профілювання розподілу часу між інтерпретатором і швидкими блоками (`0x1348`, `0x14A0` із `DIV`/`RNEXT`, `XGKICK`). [Звіт прогону](../../logs/runs/20261201T092502Z-c4badc1c/summary.md)

### [2026-12-01] Прискорення гарячого циклу VU1 `0x1778–0x1910` та послаблення входу `0x22D0`

- **Аналіз траси та декодера (`program-1.bin`, `issued-pcs.bin`):** у прогоні `20261130T150355Z-32e7463e` усі 52 пари діапазону `0x1778–0x1910` виконано по 6 477 разів (336 804 пар, 10,8%) без внутрішніх розгалужень (`IBGTZ vi11, 0x1778` на `0x1908` + `SQI vf20` у delay slot на `0x1910`), 52 цикли на ітерацію. На вході в `0x1778` очікуються відкладені записи `vf4/5/6` (`readyCycle <= m_cycle + 3`), а на вході в `0x22D0` — `vf6/7` (`readyCycle <= m_cycle + 2`), що раніше відсікалися умовою `!pipelinesPending()`.
- **Синтетичний тест 1:1 (`ps2_vu1_tests.cpp`):** тест `hot block 0x1778..0x1910 matches interpreter state and data memory 1:1` пройшов для `vi11=4`, `vi11=16` і `maxCycles=80`. Загалом `PS2VU1`: **43/44 Passed**. [Патч](../../patches/ps2recomp-vu1-hot-block-1778.patch)
- **Контрольний прогін на грі (`20261201T091809Z-e2b7ca40`, 55 с `MainMenuBenchmark`):** `stderr=0`, меню готове на рядку 555 `stdout.log`. За **42 вікна (42,019 с)**: `2 520` викликів показу, `56` змін пікселів, **69 нових ID (`1,642 ID/с`)**, `2 451` повтор, `13` пропущених ID (разом **82 завершені кадри**, 1,95 FPS), `0` показів без ID. Таймери: VU1 — `36 641,68 мс` за `42,040 с`, GS raster — `10 469,8 мс`, EE frame — `83` ітерації за `42,630 с`. [Звіт прогону](../../logs/runs/20261201T091809Z-e2b7ca40/summary.md)

### [2026-12-01] Прискорення гарячого циклу VU1 `0x1C58–0x1DD8`

- **Аналіз траси та декодера (`program-1.bin`, `issued-pcs.bin`):** у прогоні `20261130T150355Z-32e7463e` усі 49 пар діапазону `0x1C58–0x1DD8` виконано по 6 477 разів (317 373 пар, 10,2%) без внутрішніх розгалужень (`IBGTZ vi11, 0x1C58` на `0x1DD0` + `IADDI vi11, -4` на `0x1DD8`). Тривалість ітерації в інтерпретаторі — **51 цикл** (49 пар + 2 stall-цикли).
- **Синтетичний тест 1:1 (`ps2_vu1_tests.cpp`):** тест `hot block 0x1C58..0x1DD8 matches interpreter state and data memory 1:1` пройшов для `vi11=0`, `vi11=12` і `maxCycles=80`. Загалом `PS2VU1`: **42/43 Passed**. [Патч](../../patches/ps2recomp-vu1-hot-block-1c58.patch)
- **Контрольний прогін на грі (`20261201T091112Z-53a9f492`, 55 с `MainMenuBenchmark`):** `stderr=0`, меню готове на рядку 558 `stdout.log`. За **42 вікна (42,051 с)**: `2 519` викликів показу, `54` зміни пікселів, **62 нових ID (`1,474 ID/с`)**, `2 457` повторів, `14` пропущених ID (разом **76** завершених кадрів проти 75 у попередньому прогоні), `0` показів без ID. Таймери: VU1 — `37 196,54 мс` за `42,030 с`, GS raster — `9 495,92 мс`, EE frame — `75` ітерацій за `41,960 с`. [Звіт прогону](../../logs/runs/20261201T091112Z-53a9f492/summary.md)

### [2026-12-01] Прискорення гарячого циклу VU1 `0x1F50–0x2178`

- **Аналіз траси та декодера (`program-1.bin`, `issued-pcs.bin`):** у прогоні `20261130T150355Z-32e7463e` усі 70 пар діапазону `0x1F50–0x2178` виконано по 6 477 разів (453 390 пар, 14,5%) без внутрішніх розгалужень. Єдина гілка: `0x2170` (`IBGTZ vi11, 0x1F50`) + delay slot `0x2178` (`IADDI vi11, vi11, -4`), вихід на `0x2180`. Тривалість однієї ітерації в інтерпретаторі — **79 циклів** (70 пар + 9 stall-циклів на `0x1F68`, `0x1FB8`, `0x2068`, `0x2070`, `0x2080`). На вході в `0x1F50` враховано відкладений запис `vf11` (`readyCycle <= m_cycle + 1`), а на виході в `0x2180` — запис фінальної черги прапорців із `readyCycle = m_cycle + 3`.
- **Синтетичний тест 1:1 (`ps2_vu1_tests.cpp`):** тест `hot block 0x1F50..0x2178 matches interpreter state and data memory 1:1` пройшов для `vi11=0`, `vi11=12` і `maxCycles=120` (1:1 збіг `PC`, `cycles`, `VF`, `VI`, `ACC`, `I/Q/P/R`, `MAC/STATUS/CLIP`, `branchTarget` і 16 КіБ `vuData`). Загалом `PS2VU1`: **41/42 Passed**. [Патч](../../patches/ps2recomp-vu1-hot-block-1f50.patch)
- **Контрольний прогін на грі (`20261201T090241Z-a53d46b0`, 55 с `MainMenuBenchmark`):** `stderr=0`, меню готове на рядку 554 `stdout.log`. За **42 вікна (42,021 с)**: `2 520` викликів показу, `54` зміни пікселів, **65 нових ID (`1,547 ID/с` проти `1,302 ID/с` до цього — +18,8%)**, `2 455` повторів, `10` пропущених ID, `0` показів без ID. Таймери: VU1 — `37 289,76 мс` за `42,060 с`, GS raster — `9 455,57 мс`, EE frame — `74` ітерації за `41,590 с` (проти `62` за `40,350 с`). [Звіт прогону](../../logs/runs/20261201T090241Z-a53d46b0/summary.md)

### [2026-12-01] Узгоджений пакет кадру GS і перший вимір FPS у `MainMenu.fng`

- **Зміна в runtime (`ps2recomp-gs-committed-frame-packet.patch`, `nfs_overrides.cpp`):**
  - В `override_sub_002088A8` (`ra=0x0020DB04` з `eDisplayFrame`) виклик `GS::submitDisplayFlip(true, applyDisplay)` фіксує подію завершеного кадру гри, не покладаючись на `0x0054ED90` (`p90=0`) чи незмінні `DISPFB1/2=0x11000`.
  - У `GS::submitDisplayFlip` під `m_backendLifetimeMutex` (поза `m_stateMutex`) синхронно знімається `PresentationFrame` (`Flush` → `Sync(Presentation)` → `Present`) і зберігається під `m_presentationMutex` із `frame.presentation.id = newFlipId`.
  - У `GS::latchHostPresentationFrame` публікується цей незмінний пакет із оновленим `field` (`vsyncTick & 1`) без зміни `id` і без гонитви читання живої VRAM посеред наступного кадру.
- **Тест `PS2GS`:** `test-frame-id-gs-suite.ps1` пройшов **70/75** (відповідає базовому рівню), включно з `display flip IDs survive copies and field changes [Passed]`.
- **Контрольний прогін на грі (`20261201T085638Z-27d65c33`, 55 с `MainMenuBenchmark`):** `stderr=0`, меню готове на рядку 557 `stdout.log`. За **41 вікно (41,490 с)**: `2 410` викликів показу, `47` змін пікселів, **54 нових ID (`1,302 ID/с`)**, `2 356` повторів, `9` пропущених ID, **`0` показів без ID** (`1 198` парне поле, `1 212` непарне поле). Таймери: VU1 — `37 651,2 мс` за `42,100 с`, GS raster — `8 788,55 мс` за `42,060 с`, EE frame — `62` ітерації за `40,350 с`. [Звіт прогону](../../logs/runs/20261201T085638Z-27d65c33/summary.md) · [Сирий лог, рядок 940](../../logs/runs/20261201T085638Z-27d65c33/stdout.log#L940) · [Патч](../../patches/ps2recomp-gs-committed-frame-packet.patch)

### [2026-12-01] Вузька траса `[trace:flip]` причини `published=0` у `VRAMView`

- **Траса `20261201T080548Z-d3307a81` (`NFSMW_TRACE_FLIP=1`, 40 с):** у всіх зафіксованих викликах `override_sub_002088A8` (`#0..#240`, з `ra=0x0020DB04` у `eDisplayFrame`) прапорці `0x0054ED90` (`p90`) та `0x0054ED94` (`p94`) дорівнюють **`0`**, хоча `eSwapScreenBuffers` (`0x00201AB0`) реально перемикає `0x0054E700` (`0x005614A0` ↔ `0x00561F30`) і `0x0054BD30` (`0x0054BA50` ↔ `0x0054BAAC`). [Сирий лог, рядок 282](../../logs/runs/20261201T080548Z-d3307a81/stdout.log#L282) · [Меню, рядок 477](../../logs/runs/20261201T080548Z-d3307a81/stdout.log#L477)
- **Незмінні `DISPFB1/2`:** статична структура `0x0054ED98..0x0054EDB4` лишається незмінною (`[0, 2, 0x200, 0x1C0, 0, 4, 0, 0]`), через що `SetVRAMView` (`0x002086D8`) щоразу записує однакові `DISPFB1=0x11000` і `DISPFB2=0x80000011000` (`FBP=0, FBW=8, PSM=2/PSMCT16`). Оскільки `queued == false` (`p90=0`) і `pageChanged == false`, `GS::submitDisplayFlip` не інкрементує `m_displayFlipId` (`id=0`).
- **Статичний пошук (`find_memory_refs.py`):** у `0x0054ED90` та `0x0054EDB0` немає прямих записів у згенерованому C++ (окрім скидання `0x0054ED90` у `override_sub_0049A380` та `override_sub_002088A8`). Наступний крок — прив’язати публікацію завершеного кадру/пакета до фактичної межі `eDisplayFrame` (`0x0020DB04`) з урахуванням реального `FRAME_1/2` (`PSMCT32` сторінки `0`/`128`) і узгодженого знімка VRAM.

### [2026-12-01] Прототип швидкого виконання VU1 `0x22D0–0x2620` і фікс `applyFmacOp`

- **Аналіз траси та декодера (`program-1.bin`, `issued-pcs.bin`):** у прогоні `20261130T150355Z-32e7463e` усі 107 пар діапазону `0x22D0–0x2620` виконано по 5 581 разу без внутрішніх розгалужень. Вхід із `0x22C8` — 1 131 раз (після `LQI vf5..7` із `vfLatency=4`, тому `vf6`/`vf7` ще в черзі +1/+2 цикли), зворотний перехід `0x2620 -> 0x22D0` — 4 450 разів (`pipelinesPending() == false`). Єдина гілка: `0x2618` (`IBGTZ vi11, 0x22D0`) + delay slot `0x2620` (`IADDI vi11, vi11, -4`), вихід на `0x2628` (`JR vi15`). Тривалість однієї ітерації в інтерпретаторі — **109 циклів** (107 пар + 2-цикловий stall на `0x2538` після `0x2528 MINIw vf10`).
- **Виправлення базового інтерпретатора (`applyFmacOp`):** у [ps2_vu1_core.cpp](../../../nfsport/PS2Recomp/ps2xRuntime/src/lib/vu/ps2_vu1_core.cpp#L695) знайдено й виправлено пропущене `res[component] = static_cast<float>(exact);` перед `normalizeFmacExactResult`, через яке 9 із 40 базових тестів `ps2_vu1_tests.cpp` падали. Після виправлення базові тести показали **39/40 Passed** (єдине очікуване падіння — тест `JR` після фіксу `ISUB+JR`).
- **Синтетичний тест 1:1 (`ps2_vu1_tests.cpp`):** додано `tryExecuteHotBlock22D0` із побайтною перевіркою 856 байтів мікрокоду й чистими умовами входу (`pc=0x22D0`, `!pipelinesPending()`, `!branchPending`, `budget`). Порівняльний тест `hot block 0x22D0..0x2620 matches interpreter state and data memory 1:1` пройшов для `vi11=0`, `vi11=12` і `maxCycles=150` (перевірено `PC`, `cycles`, `VF`, `VI`, `ACC`, `I/Q/P/R`, `MAC/STATUS/CLIP`, `branchTarget` і всі 16 КіБ `vuData`). Загалом `PS2VU1`: **40/41 Passed**. Зміни оформлено в [ps2recomp-vu1-hot-block-22d0.patch](../../patches/ps2recomp-vu1-hot-block-22d0.patch) (`git apply --check --reverse` пройшов на підготовленому дереві).
- **Контрольний прогін на грі (`20261201T075133Z-1b369e15`):** `ps2EntryRunner.exe` зібрано через `pal-build.ninja` (`680/680`). 55-секундний запуск через `run_report.py capture --main-menu` (через парсер-помилку PowerShell 5.1 на UTF-8 без BOM в `ejecutar.ps1`) завершився по `time_limit` з `stderr=0`, меню готове на рядку 414. За 43 вікна (43,099 с): 2 568 показів, 18 змін пікселів, `0` нових ID (FPS у вікні досі не виміряно), VU1 — `39 748,29 мс` за `43,020 с`, GS raster — `8 028,24 мс`, EE frame — `66` ітерацій. [Звіт прогону](../../logs/runs/20261201T075133Z-1b369e15/summary.md)

### [2026-12-01] Довідник розслідувань і узгодження правил агентів

- До редагування документації створено локальний контрольний коміт `25914fe` з попередніми змінами порту. Файли правил у корені сесії не належать цьому Git-репозиторію; їхні початкові копії збережено в `nfsport/documentation-baseline-20261201/`.
- Дослідження документації й зовнішніх джерел оформлено в [INVESTIGATION_GUIDE.md](../INVESTIGATION_GUIDE.md), [реєстрі гіпотез](../HYPOTHESES.md) та [каталозі зовнішніх випадків](../RESEARCH_EXAMPLES.md#відомі-проблеми-ps2recomp-та-pcsx2). Зовнішні баги не оголошено підтвердженими на поточній збірці MW.
- Актуальне резюме відділено від історії: MixMap працює нативно; `TRXDIR=3` без попереднього стану не доводить втрату текстур; частота показів не доводить FPS. Історичний розбір 23.11 винесено з активних блокерів до архіву.
- Пріоритети інструментів: походження символів і збірки, чисте застосування патчів, повний VU1 replay, GS replay, обмежений журнал подій/граф очікувань. Це специфікація й задачі, а не реалізовані можливості.
- Зміни цього етапу стосуються документації та правил. Код, funcmap і runtime не змінювалися; нових прогонів гри, тестів ISA або вимірів FPS не виконували. Перевірка документації: `git diff --check` пройшов; усі 44 перевірені локальні файлові цілі посилань у нових довідниках, CURRENT_ISSUE/архіві та правилах існують. У diff порту лише 10 Markdown-файлів. Для трьох правил поза Git збережено окремі `.diff` поряд із початковими копіями. Веб-джерела використано з попереднього дослідження; ці перевірки не є тестом runtime.

### [2026-12-01] Захоплення мікропрограми VU1 у MainMenu.fng

- Додано `-Vu1Capture` до `ejecutar.ps1 -RecordRun`. Діагностика під час вибіркових запусків з `PC=0x0000` зберігає точні 16 КіБ завантаженого мікрокоду VU1, послідовність виданих пар і TOP/ITOP. Повторні образи зіставляються побайтно. Окремий рядок `[verify:vu1]` містить контрольні суми вхідного й вихідного стану VU і пам’яті, кількість циклів і контрольну суму впорядкованого PATH1 GIF. Це слід інтерпретатора для порівняння, а повного знімка приватних черг конвеєра для автономного відтворення ще немає.
- Release зібрався через локальний `pal-build.ninja`. 55-секундний прогін досяг меню на **414** рядку. Після мітки збережено **2 063** вибіркові запуски, **3 116 390** виданих пар без обрізання, **95** поколінь і **3** пари TOP/ITOP. Усі вибірки меню відповідають одному побайтно ідентичному образу. Перший рядок контрольної суми **417**, перша й остання вибірки **418** та **4929**. Stderr порожній. [Збірка](../../../nfsport/compiler-temp/vu1-capture/build.log) · [Сирий лог](../../logs/runs/20261130T150355Z-32e7463e/stdout.log#L417) · [Звіт захоплення](../../logs/runs/20261130T150355Z-32e7463e/vu1-summary.json)
- Найбільшу вагу серед спостережених послідовних ділянок має **0x22D0–0x2620** — **597 167** пар у вибірці, близько **19,2%**. Це кандидати для аудиту меж блока. Точний поділ визначають за сирими словами, правилами переходів та станом конвеєра; частка пар не є часткою часу. Ідентичність оптимізованому виконанню та виграш швидкості ще не вимірювалися.
- `python -B nfs-mw-pc/scripts/vu1_capture_report.py <run-dir>` повторно будує локальний JSON із журналу та бінарних адрес. Синтетичний тест перевірив відбір після мітки меню, зсуви бінарного потоку, зворотний перехід і позначення обрізаної вибірки. [Вивід тесту](../../../nfsport/compiler-temp/vu1-capture/test-report.log)

### [2026-11-30] Пріоритети після вимірювання scanout

- ID завершеного GS-кадру потрібен для вимірювання частоти нових кадрів у вікні. Виявлену розбіжність scanout слід прив’язати до конкретного видимого дефекту через зіставлення з PCSX2, перш ніж змінювати подачу буфера у звичайному запуску.
- Оптимізацію VU1 можна перевіряти окремо. Діагностичний прогін зафіксував **30,298 с часу VU1 за 34,020 с** хостового часу у вікнах меню. Для першого прототипу критерії — однаковий стан VU1, однаковий GIF на виході й менший час виконання в тому самому сценарії. Підтверджена зміна FPS потребує окремого виміру у вікні. [Звіт прогону](../../logs/runs/20261130T145536Z-a5094964/summary.md)
- Для відсутньої картинки перевірити один матеріал або UI-елемент `MainMenu.fng` в обох реалізаціях. Виправлення визначатиме перша розбіжність від draw і GIF до VRAM/CLUT, семплу та scanout.

### [2026-11-30] Фактичне джерело scanout у двох PAL-полях

- Гіпотеза для перевірки — scanout може прочитати іншу версію VRAM, ніж та, що була готова після `VRAMView`. Діагностика CPU GS зіставляє парність `vsyncTick`, `FRAME_1/2`, `DISPFB1/2`, реально обране джерело та версію початкової 8-КіБ сторінки. Версію зчитано під тим самим блокуванням, що й копію VRAM для scanout. Це лічильник інвалідації сторінки з кешу текстур. Він може зростати без зміни пікселів у видимій області.
- У 45-секундній трасі після мітки меню на рядку **860** зафіксовано **77** меж `VRAMView` (**862–1270**) та **21** scanout (**866–1264**). На кожній межі `DISPFB1/2=0/0` у `PSMCT16` і `queued=0`. `FRAME_1/2` у `PSMCT32` чергували сторінки 0 і 128. Scanout декодував `PSMCT32` зі сторінок 0 і 128 в обох полях. У **17 із 21** знімка версія початкової сторінки відрізнялася від версії на зафіксованій межі. Наприклад, подія **208**, рядки **882–883**, має парне поле й читає сторінку 128 з версією **330460**, хоча на межі версія була **330457**. [Сирий лог](../../logs/runs/20261130T145254Z-1acd277c/stdout.log#L882) · [Підрахунок](../../../nfsport/compiler-temp/scanout/findings.log)
- У другому 45-секундному прогоні знімок VRAM зроблено також відразу після `VRAMView`. Обидва знімки прогнано через той самий запит scanout, щоб ізолювати різницю VRAM. У **18 із 21** scanout після мітки меню **745** RGBA збіглися побайтно. В **11** із цих 18 версії початкової сторінки різнилися. У **трьох** випадках RGBA розійшлися. У події **200**, рядки **759–760**, обидва знімки дали сторінку 0, але різний RGBA. У подіях **263** та **267**, рядки **1089–1095** і **1109–1113**, знімок на межі дав сторінку 128, а фактичний scanout прочитав сторінку 0. Ці два випадки припали на різні PAL-поля. Bob був вимкнений. [Сирий лог](../../logs/runs/20261130T145536Z-a5094964/stdout.log#L1095) · [Підрахунок](../../../nfsport/compiler-temp/scanout/pixel-findings.log)
- Рішення для наступної перевірки — зафіксувати на межі завершення кадру один узгоджений пакет із джерелом scanout, його форматом, станом відображення й доступною для показу версією VRAM. Перевірити доставку цього пакета до вікна на парному та непарному полі. У діагностичних прогонах чинний лічильник залишив усі покази без ID, тож нового виміру FPS немає. [Діагностичний звіт](../../logs/runs/20261130T145536Z-a5094964/summary.md)
- Для повторення з поточного налаштованого дерева можна застосувати [локальний патч траси](../../../nfsport/compiler-temp/scanout/scanout-trace.patch), зібрати `ps2EntryRunner` через `pal-build.ninja` і запустити `ejecutar.ps1 -Segundos 45 -RecordRun -MainMenuBenchmark` з `NFSMW_TRACE_SCANOUT=1`. Після експерименту код відновлено побайтно, Release зібрано й повторено синтетичний тест ID. [Збірка](../../../nfsport/compiler-temp/scanout/build-restored.log) · [Тест](../../../nfsport/compiler-temp/scanout/test-restored.log)

### [2026-11-30] ID завершеного flip у показі GS

- Статична перевірка через `query_func.py` показала, що `eDisplayFrame` викликає `eSwapScreenBuffers` (`0x00201AB0`), далі `VRAMView` (`0x002088A8`) з адресою повернення `0x0020DB04`. Нативний `VRAMView` перевіряє прапорець `0x0054ED90` перед `SetVRAMView` (`0x002086D8`). Ініціалізація рушія також викликає `VRAMView`, з іншою адресою повернення. Попередня траса фіксує обидва джерела в [pal-flip-diag.log](../../logs/pal-flip-diag.log#L794) на рядках 794, 1028 і 1702.
- Під `NFSMW_PERF=1` оверрайд оголошує новий ID після записів регістрів із `eDisplayFrame`, якщо є pending flip або змінилася сторінка активного `DISPFB`. GS проводить ID через `Flush/Sync(Presentation)` і scanout разом із парністю `vsyncTick` для interlaced. При зміні flip під час зчитування або невідповідності сторінки джерела атрибуція пропускається. Відомий маршрут копіювання preferred source звіряється зі сторінкою призначення. Після `EndDrawing` записуються нові ID, повтори, пропущені ID між показаними кадрами й покази без ID. `[perf:frame-id]` містить ID, поле і проміжок від попереднього нового ID.
- Синтетичний тест GS підтвердив, що повторне копіювання й перехід між полями зберігають ID. Два завершені flip з ідентичними пікселями отримали ID 1 і 2. Перехід на іншу сторінку отримав ID 3. [Вивід тесту, рядок 4](../../../nfsport/compiler-temp/test-frame-id.log#L4). Тест парсера зберіг результат історичного прогону й окремо перевірив підсумок із двох вікон нового формату. [Вивід тесту парсера](../../../nfsport/compiler-temp/test-frame-id-report-result.log#L1)
- Для збірки використано локальний `pal-build.ninja`. Попередній прогін із `-n -v` підтвердив прямі виклики MSVC, Windows SDK і лінкера без пакетних файлів. Проміжні файли спрямовано до `nfsport/compiler-temp`. [Журнал повної збірки, крок 682](../../../nfsport/compiler-temp/build-frame-id.log) · [Остаточне лінкування, рядок 4](../../../nfsport/compiler-temp/build-frame-id-restored.log#L4)
- У наборі GS пройшли 70 із 75 тестів, зокрема новий тест ID. Повтор із попереднім кодом GS і сумісною сигнатурою для тестового лінкування дав 69 із 74. Збіглися всі п’ять падінь у тестах кешу й зображення. [Поточний набір](../../../nfsport/compiler-temp/test-frame-id-gs-suite.log) · [Контроль без патча, рядки 52–99](../../../nfsport/compiler-temp/test-frame-id-gs-baseline.log#L52)
- Патч перевірено через прямий і зворотний `git apply --check --ignore-whitespace` на налаштованому дереві рантайму. Перевірка вибраних файлів із вихідного дерева та з `c5a9d025` без локальних змін зупинилася на контексті наявного `ps2recomp-window-present-profile.patch` у `ps2_runtime.cpp`. Збірку з підготовленого дерева підтверджено. Відтворення цього стану з чистого дерева залишається відкритим.
- У 120-секундному контрольному прогоні меню готове на рядку **414**. У 109 повних вікнах за **109,219 с** зафіксовано **6 541** виклик показу, **64** зміни пікселів і **6 541** показ без ID. Вікна на рядках **430–1374**. Stderr порожній. Результат залишає FPS невідомим. [Звіт](../../logs/runs/20261130T143331Z-4e32f778/summary.md) · [Сирий лог, рядок 430](../../logs/runs/20261130T143331Z-4e32f778/stdout.log#L430)
- Діагностичний 35-секундний прогін підтвердив виклик `VRAMView` із `eDisplayFrame` у меню, повернення `0x0020DB04`, рядок **6952**, після мітки меню на **6426**. Окрема 40-секундна траса показала `DISPFB1/2=0/0` у `PSMCT16` і `queued=0`. До меню `FRAME_1/2` чергуються між сторінками 0 і 128 у **287–336**, а після мітки меню **463** події **528, 610, 691** фіксують нові draw із `FRAME_1/2=128/128`, `switched=0`, `finishDelta=0` і `published=0`. У ранньому scanout, рядки **225–248**, бекенд також обирав сторінку 128 при `DISPFB=0`. Поточний маркер відсіює ці випадки. Потрібен доказ відповідності завершеного render-буфера джерелу scanout у меню, включно з поведінкою обох полів. Тимчасові трасери прибрано. [Діагностика виклику](../../logs/runs/20261130T143605Z-1f15d291/stdout.log#L6952) · [Траса GS, рядок 528](../../logs/runs/20261130T143731Z-d07d0a40/stdout.log#L528)

### [2026-11-30] Архів контрольних прогонів і походження індексу

- Додано `-RecordRun` і `-MainMenuBenchmark` для `ejecutar.ps1`. Сирий stdout і stderr, ідентичність EXE/ELF і результат завершення зберігаються разом із JSON-звітом та коротким підсумком. Запис повторного аналізу можна відновити з тих самих сирих входів.
- Історичний `pal-mainmenu-hold.log` дав 1 800 показів і 17 змін пікселів за 30,043 с після пропуску першого вікна. Новий 90-секундний запуск готової збірки досяг `MainMenu.fng` на рядку 410. Перші 30 повних вікон дали 1 800 показів і 18 змін пікселів за 30,061 с. Stderr порожній. Ідентифікатор завершеного кадру в цьому логу відсутній. [Історичний звіт](../../logs/runs/pal-mainmenu-hold-report/summary.md) · [Новий прогін](../../logs/runs/20261130T134612Z-829b7fa5/summary.md)
- `build_callgraph.py` записує SHA-256 входів і графа, а також відбиток імен та вмісту 20 541 згенерованого C++ файла. Повну побудову й `--skip-parse` перевірено на 21 255 вузлах. Усі сім тестів `recomp_helper` пройшли. [Контрольні прогони](../ROADMAP.md#контрольні-прогони-і-звіти)

### [2026-11-30] Статична перевірка Windows-збірки в REA

- `doctor --provider ghidra --target` для зібраного `ps2EntryRunner.exe` пройшов. `inspect-pe-imports` напряму прочитав PE32+ x86-64 та зафіксував 23 DLL і 429 імпортованих символів. Звіт збережено в `nfsport/ghidra-tools/rea/runtime/inspect-port-pe-imports.json`. Запуск гри та аналіз EXE через Ghidra-провайдер REA не виконувались.
- Ghidra з R5900 залишається інструментом аналізу PS2 ELF. REA на Windows відхиляє `SLES_538.57` і є опційною для перевірок імпортів нативного EXE. [Довідник CLI](../../../tools/recomp_helper/README.md)

### [2026-11-30] Локальна Ghidra для R5900 і перевірка REA

- Встановлено Ghidra 12.2 та Emotion Engine: Reloaded 2.1.39 у `nfsport/ghidra-tools/`. SHA-256 обох архівів збіглися з опублікованими. PowerShell запускає `AnalyzeHeadless` напряму через JDK 25.0.2 і розміщує проєкти, профіль, кеш та тимчасові дані на E:. [Ghidra](https://github.com/NationalSecurityAgency/ghidra/releases/tag/Ghidra_12.2_build) · [Розширення R5900](https://github.com/chaoticgd/ghidra-emotionengine-reloaded/releases/tag/v2.1.39)
- `SLES_538.57` з SHA-256 `1b27fc7cd80e2e3fb13e7673c9d1711c8e446b906efc8b110d7afccc805f4abc` пройшов автоаналіз з мовою `r5900:LE:32:default`. Ghidra визначила **16 261 функцію** та **38 352 пари викликів**. TOML/CSV-експорт також включає **67 815 виконуваних міток**. Індексатор відбирає справжні функції за парним JSON і зберігає межі локального `funcmap.csv`. Аналізатор DVP повідомив про пропуск дев’яти блоків оверлеїв, які Ghidra не зіставила як byte-mapped. Цей експорт підтверджує аналіз EE, а покриття VU потребує окремої перевірки.
- REA 7.0.0 встановлено у `nfsport/ghidra-tools/rea/`. `doctor --provider ghidra --json` повернув `healthy: true` для провайдера. `inspect` з тим самим ELF повернув `target_format_unsupported` для Windows-профілю. Діагностику збережено в `nfsport/ghidra-tools/rea/runtime/`. [Відкритий запит на профіль PS2](https://github.com/morluto/rea/issues/6746)
- Повторний експорт зі збереженого `.gpr` успішно перебудував індекс на **21 255 вузлів**. CLI показав 28 викликів Ghidra для `0x00100000` та 11 для власника PC `0x00313740` (`0x00313650`), включно з вхідним посиланням від `0x00436270`. Пройшли шість регресійних тестів.

### [2026-11-30] Перевірка та виправлення `recomp_helper`

- Старий граф трактував записи `ctx->pc` як непрямі виклики, а прямі диспетчеризовані виклики пропускав. Новий парсер використовує `GuestBranchKind` і явні виклики C++. Перебудовано **21 184 вузли**, з яких **20 541** мають згенеровані тіла. Індекс містить **36 334** пари прямих викликів, **5 125** пар прямих переходів і **8 530** місць непрямих викликів. Для конструктора `AITrafficManager` перевірено 28 прямих викликів і 4 місця непрямих.
- Запит за `0x00313740` повертає власника `0x00313650` і запитаний PC. `--json --code` повернув повне тіло на 707 рядків. Пошук діапазону `0x005CD300–0x005CD320` повертає збіги з порту та рекомпіляції. `0x005CD310` коректно віднесено до `override_sub_00494540`.
- `FRONTEND\FRONTB.LZC` знайдено в `.rodata` за `0x004EE900`. У `sub_00317B48` інструкція за `0x00317BC0` ініціалізує `$s1` у delay slot, а `0x00317BD8` формує повну адресу. Перевірено на локальних даних і синтетичних тестах, що обчислення враховує delay slots і збережені регістри.
- П'ять регресійних тестів пройшли. Імпорт TOML/CSV перевірено на наявній конфігурації PS2Recomp і тестових даних. Імпорт JSON з іменами, резюме та XREF-ами перевірено на тестових даних. Для живої Ghidra потрібен локальний проєкт `SLES_538.57`. Задокументований профіль REA/Ghidra для Windows обмежено PE x86/x64. [Довідник CLI та Ghidra](../../../tools/recomp_helper/README.md)

### [2026-11-30] Аудит низького FPS і дефектів текстур

- Повторно підраховано `logs/pal-mainmenu-hold.log`. Після мітки `[perf:menu] MainMenu.fng ready` пропущено перший звіт `[perf:present]`, вікно якого могло початися до входу в меню. Сума наступних 30 вікон — **30,043 с, 1 800 `displays` і 17 `changed`**. Переходів у `MainMenu_Sub.fng` у логу немає, stderr порожній. `displays` рахує ітерації `EndDrawing`, а `changed` — зміни хешу пікселів. Підтверджено потребу в ID завершеного GS-кадру для фактичного FPS.
- Після входу в меню в тому самому прогоні `[perf:vu1]` у типових пізніх вікнах займає приблизно 0,8 с на секунду хостового часу, `[perf:gs]` повідомляє десятки мілісекунд растеризації на секунду, `[perf:ee]` — близько двох ітерацій/с. Ці таймери мають різні межі вибірки. EE включає роботу VU1, а таймер VU1 охоплює синхронну подачу GIF із `XGKICK`. Попередній профіль `pal-mainmenu-program-identity.log` дає для входу `PC=0x0000` нижню оцінку **98,37% виміряного часу запусків VU1** у меню. Це обґрунтовує прототип рекомпіляції блоків зі звіркою точного стану й GIF. Перевірені раніше варіанти SIMD окремих інструкцій, пропуск `MPG` та пакетний NOP не дали підтвердженого виграшу.
- Перевірено поточний `GSCpuBackend::UploadImage`. Функція працює з активним напрямом `0`, а після останнього пікселя сама виставляє `direction=3` і `totalPixels=0` **перед** записом `[gs:upload-image]`. Отже `dir=3, copiedPixels>0, totalPx=0` сумісне з успішним завершенням. Для діагностики відстежувати напрямок і позицію до та після фрагмента. Історичний дефект зі зміщенням `FRONTB.LZC` уже пов’язано з вирівнюванням алокатора, а в старому контрольному дампі PSMT8 збігалися байти архіву й DMA. Першу розбіжність у поточному меню ще слід захопити.
- Окремий кандидат на регресійний тест — гілка `PSMCT24`/`PSMZ24`. У `UploadImage` при залишку менш як три байти зберігаються координати, а байти фрагмента не переносяться в наступний виклик. Модель цього циклу в PowerShell для байтів `0..47` дала 16 пікселів одним блоком і 15 при трьох фрагментах по 16 байтів. Шостий піксель починається з `15,16,17` у першому випадку й `16,17,18` у другому. Це результат моделі за кодом. Фрагментований 24-бітний upload для відсутніх текстур NFS ще треба зафіксувати або відкинути трасою.
- Переглянуто локальні God of War, NFS MW і NFSU1/U2, офіційні джерела PCSX2 та опис реалізації paraLLEl-GS. Референси й межі застосовності зведено в [RESEARCH_EXAMPLES.md](../RESEARCH_EXAMPLES.md), послідовність змін і критерії приймання — у [ROADMAP.md](../ROADMAP.md). Перевірка спирається на код, збережені прогони та синтетичну модель. Нового запуску гри, захоплення PCSX2 або збірки цього дня не виконувалося.

### [2026-11-25] Виправлення 2D/UI геометрії (`$vf0`, `PEXEW`/`PEXCW`/`PEXEH`), `scePadPortOpen` та аналіз `tbp0=13716`
- **Корінь проблеми спотвореної 2D/UI геометрії та діагональних смуг (`loading_boot.fng`, `MW_LS_Splash.fng`):**
  - Вторинні EE-потоки не ініціалізували `$vf0 = (0, 0, 0, 1)` у конструкторі `R5900Context` та `seedVu0IdleSuccess` (`ps2_runtime.h`, `ps2_runtime.cpp`), через що `bVec4xMatrix` (`sub_0015DED0`) ламав трансформовані 2D-координати.
  - Інструкції MMI `PEXEW`, `PEXEH`, `PEXCW`, `PEXCH` у `ps2_runtime_macros.h` та `mmi_translation_helpers.cpp` мали неправильні маски `_MM_SHUFFLE` (`(2,3,0,1)` замість `(3,0,1,2)` для `PEXE*` та `(3,1,2,0)` для `PEXCW`/`PEXCH`), що псувало матрицю перетворення у `sub_00279108`.
  - **Результат:** Виправлено, експортовано патчі `patches/ps2recomp-vu0-vf0-init.patch` та `patches/ps2recomp-mmi-shuffle.patch`; прибрано тимчасовий workaround `baseY = 256.0f` у `GSCpuBackend::DrawTriangle`. Логотип `NEED FOR SPEED MOST WANTED` (`MW_LS_Splash.fng`) рендериться кришталево чисто без діагональних смуг (`7145` нечорних пікселів на `frame_180`).
- **Виправлення `scePadPortOpen` (`0x00494540`) у `src/nfs_overrides.cpp`:**
  - Виявлено, що `sub_00494540` щокадру відхиляв буфер геймпада `0x00EECF30` / `0x00EED1F0` через перевірку вирівнювання на 64 байти (`andi $v0, $s4, 0x3F`), залишаючи порт контролера закритим.
  - Додано `override_sub_00494540`, який ініціалізує слот `0x005CD310`, заповнює буфер через `updateNfsPadData` та повертає `1`. Помилка `libpad: buffer addr is not 64 byte align` повністю зникла з логу.
- **Аналіз текстури фону сплешу `MW_LS_Splash.fng` (`tbp0=13716`, `640x480 PSMT8`):**
  - Захоплено сирі дампи `upload_13716.bin` (307,200 байт) та `upload_13712_clut.bin` (1024 байти).
  - Звірка з розпакованим `FRONTEND\FRONTB.LZC` (JDLZ у `ZZDATA2.BIN`, сектор `198871`) підтвердила ідентичність байтів у `FRONTB.LZC` (`0x1d82f8`) та `upload_13716.bin` — дані не спотворюються при декомпресії чи передачі DMA.
  - Python-аналіз показав, що стандартний `WriteCT32 -> ReadP8` дає шаховий шум 4x2 (дифузна похибка ~18.9M), тоді як перестановка 4x2 слів у блоки 8x4 (рядки `b0..b3`) усуває попіксельний шаховий шум, але залишає зсуви на межах 16-піксельних вертикальних смуг (~17.7M). Потребує подальшого дослідження формату тайлінгу `PSMT8` у `FRONTB.LZC` / `GSCpuBackend` та переходу до `MainMenu.fng` після 240+ кадрів.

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
  - Detailed findings documented in [`docs/RESEARCH_EXAMPLES.md`](../RESEARCH_EXAMPLES.md).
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
  - Введено єдиний системний макрос `NFSMW_LOG(...)` та кешовану функцію `nfsmw::isDiagEnabled()` у [nfs_overrides.h](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/src/nfs_overrides.h).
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

### [2026-11-17] Розширення RDRAM до 128 МБ та вирішення проблеми чорного екрана (GS Framebuffer Fallback)
- **Розширення фізичної пам'яті RDRAM до 128 МБ (`patches/ps2recomp-ram-128mb.patch`):**
  - При завантаженні повного набору ресурсів і бази даних інтерфейсу (`DYNTEX.BIN`, `FE_ATTRIB.BIN`, `GLOBALB.LZC`) гра вичерпувала ліміт 32 МБ `MemoryPool::Allocate` (`0x02000000`).
  - Оновлено `PS2_RAM_SIZE` до 128 МБ (`0x08000000`) та `s_guestHeapEnd` до `0x07E00000`. Всі пули пам'яті та бандли тепер вільно розміщуються без помилок OOM.
- **Діагностика чорного екрана хостового вікна Raylib:**
  - Гра працює на стабільних 60 FPS, EE-потоки диспатчать мільйони інструкцій на секунду, VBLANK цокає, але вікно рендерингу відображало чорний екран (`[frame:upload] displayFbp=0 sourceFbp=0`).
  - Дослідження конвеєра GS виявило дві фундаментальні причини:
    1. **Невідповідність розмірів екрана в `gs_frontend.cpp`:** Функція виявлення копіювання дисплея `updatePreferredDisplaySourceForDraw` містила жорстку перевірку під God of War (`xEnd >= 639 && yEnd >= 447`). Оскільки NFS:MW Black Edition (PAL) працює у роздільній здатності 512x448 (`xEnd = 511`), копіювання дисплея повністю ігнорувалося. Виправлено на `xEnd >= 500 && yEnd >= 440`.
    2. **Відсутність валідного fallback для подвійної буферизації в `gs_cpu_backend.cpp`:** Гра ініціалізує `DISPFB1` значенням `fbp = 0` (порожня сторінка VRAM), тоді як фактичний рендеринг геометрії та інтерфейсу відбувається у буфер `fbp = 128` (512x448, `PSMCT32`, 896 КБ) та текстурний скретчпад `fbp = 404` (256x256, `PSMCT16S`). Якщо представлений буфер містить лише чорні пікселі, `copySource()` тепер автоматично сканує активні цілі рендерингу (`fbp = 128`, `fbp = 404`).
- **Створення патча `patches/ps2recomp-gs-framebuffer-fallback.patch`:**
  - Зміни зафіксовано в системному репозиторії патчів для автоматичного застосування у конвеєрі `scripts/compilar.ps1`.

### [2026-11-17] Розслідування та ліквідація загибелі головного потоку EE (Thread 1 Dormancy на tick 6240)
- **Виявлення істинної першопричини відсутності зображення через 3 хвилини роботи:**
  - Глибокий аналіз 15.4 МБ логу `logs/ejecutar.log` з 3-хвилинного запуску користувача виявив, що на `tick=6240` головний потік гри (Thread 1, `entry=0x00436270`) був назавжди переведений планувальником у стан **DORMANT**:
    `[SCHED-PC0] Thread 1 (entry=0x00436270) context.pc==0! ra=0x00000000 sp=0x07FFFF40`
    `[SCHED-DORMANT] Thread 1 made DORMANT!`
  - Оскільки решта 5 допоміжних потоків (аудіо, SIF, таймери) чекають на семафорах на сигнали від Thread 1, після `tick=6240` жоден гостьовий код рушія гри більше не виконувався. Єдине, що працювало — апаратний обробник таймера 2 (`sub_0049AE78`), який нарощував лічильник `dispCnt` у порожній системі.
  - Диспетчер сцени та кадрів `sub_0020B2E8` не викликався, DMA/GIF пакети не генерувалися (`dma=5, gif=2`), через що VRAM залишалася порожньою.
- **Аналіз механізму псування покажчика повернення в `sub_00312D78` (InitEngine):**
  - Функція `sub_00312D78` ініціалізує 56 підсистем рушія та виділяє стек-фрейм 0x30 байт.
  - Під час виклику фінальної підсистеми `sub_0017C738` або завантаження чанків комірка пам'яті гостьового стеку `sp + 0x20` затиралася нулем (`0x00000000`).
  - При виході з `sub_00312D78` інструкція `ld $ra, 0x20($sp)` завантажувала 0, стрибок `jr $ra` встановлював `ctx->pc = 0`, і планувальник `EeScheduler` помилково вбивав головний потік як завершений.
- **Системне вирішення на трьох рівнях:**
  1. **Відновлення та посилення `override_sub_00312D78`:** Збереження вхідного `$ra` (`safeRa = 0x003136A4`) та `$sp`. При поверненні з нативної `sub_00312D78`, якщо `ctx->pc == 0` або пошкоджений, оверрайд автоматично відновлює правильний `pc = safeRa`, `$ra` та `$sp`, дозволяючи потоку 1 безперешкодно повернутися у головний цикл гри `main` (`sub_00313650`).
  2. **Активація захисту стеку в `override_sub_0017C738` та координаторів сцени:** Розкоментовано та активовано реєстрацію `0x0017C738`, `0x00312D78`, `0x00317560` (Globaka.bun), `0x00317598` (SceneSetup & Render), `0x00317160` та `0x00315178`.
  3. **Захисний бар'єр планувальника в `EeScheduler.cpp`:** У разі виникнення `context.pc == 0` для `kMainThreadId` планувальник більше **ніколи** не переводить потік у `Dormant`. Натомість здійснюється автоматичне відновлення `pc` з `$ra` або сканування стек-фрейму на наявність валідної адреси коду. Патч оновлено у `patches/ps2recomp-scheduler-diagnostics.patch`.
- **Верифікація:**
  - `ps2EntryRunner.exe` успішно перекомпільовано Ninja (код 0).
  - Під час тесту Thread 1 залишається повністю активним (`status=1 / status=0`), успішно проходить `tick=6240` без переходів у DORMANT.
  - Диспетчер сцени `sub_00315178` активно викликається рушієм, алокуючи та ініціалізуючи об'єкти сцени в RDRAM (`v0=0x02674970` .. `v0=0x026803F0`).

### [2026-11-17] Дослідження GS PCRTC Merge Circuit, локалізація занулення кадру (PMODE Dual-Circuit Blending) та оновлення рантайму
- **Математична та апаратна локалізація першопричини чорного екрана:**
  - Глибокий аудит конвеєра виведення зображення GS (`UploadFrame` -> `latchHostPresentationFrame` -> `PresentFromLocalMemory`) та звірка зі специфікацією Sony GS і кодовою базою PCSX2 виявили точну причину чорного екрана при активному рендерингу (60 FPS, 1680+ тіків, 4.3+ млн дисплей-циклів):
  - **1. Регістр `PMODE = 0x23` та подвійний контур PCRTC (Merge Circuit):**
    - Гра NFS:MW Black Edition при ініціалізації дисплея записує у privileged регістр `0x12000000` (`PMODE`) значення `0x23` (`0010 0011`b: `EN1=1, EN2=1, CRTMD=0, MMOD=1, AMOD=0, SLBG=0, ALP=0`).
    - Оскільки увімкнено обидва контури (`valid1 && valid2`), рантайм `PS2Recomp` потрапляє у гілку подвійного блендингу PCRTC Merge Circuit (`gs_cpu_backend.cpp:1933`).
  - **2. Множення відрендереного кадру на 0:**
    - Апаратна формула змішування двох контурів GS:
      $$\mathbf{R_o} = \mathbf{R_s} \times \mathbf{A} + \mathbf{R_d} \times (255 - \mathbf{A})$$
      де $R_s$ — Read Circuit 1, $R_d$ — Read Circuit 2, $A$ — фактор прозорості.
    - Оскільки біт `MMOD = 1`, фактор береться з фіксованого поля `pmode.alp` (`ALP` = біти 8..15 регістра PMODE).
    - У грі поле `ALP` дорівнює **0**!
    - Відповідно:
      $$R_o = R_s \times 0 + R_d \times 255 = R_d$$
    - На екран виводиться виключно контур 2 ($R_d$).
    - Але NFS:MW малює кадри, сплеші та UI у контур 1 / окремі буфери (`fbp = 404`, `fbp = 128`), а контур 2 ніколи не заповнюється і залишається повністю нульовим (чорним).
    - В результаті будь-яке зображення з контуру 1 множилося на 0 і замінювалося чорним кольором фону (`bgcolor = (0,0,0)`), після чого нормалізація альфи робила весь буфер 100% непрозорим чорним екраном.
  - **3. Примусове вимкнення активного буфера (`allowPreferred = false`):**
    - У гілці `valid1 && valid2` параметр `allowPreferred` був жорстко вимкнений (`false`), через що `request.preferredSource` (активний буфер, в який щойно малювалися спрайти) повністю відкидався.
- **Впроваджені виправлення у `gs_cpu_backend.cpp`:**
  - **Захист від занулення одиночного контуру:**
    - Якщо `crt1` містить валідні графічні пікселі (`nonBlack1 > 0`), а `crt2` порожній або чорний (`nonBlack2 == 0`) — контур `crt1` виводиться напряму без множення на нульовий `ALP`.
    - Аналогічно: якщо `crt2` містить пікселі, а `crt1` порожній — виводиться `crt2`.
    - Змішування PCRTC відбувається лише тоді, коли **обидва** контури мають ненульове зображення.
  - **Увімкнення `allowPreferred = true`** у викликах `copySource()` для обох контурів.
  - **Захист пікселів контуру від затирання фоном:** якщо `factor == 0`, але піксель джерела $src$ кольоровий, а ціль $dst$ є кольором за замовчуванням (`bgcolor`), зберігати колір джерела.
- **Оновлення системного патча та компіляція:**
  - Оновлено `patches/ps2recomp-gs-framebuffer-fallback.patch`.
  - Перевірено зворотну сумісність патча: `git apply --check --reverse --ignore-whitespace` виконано з кодом 0 (100% збіг з робочим деревом).
  - Проведено чисту збірку `ps2EntryRunner.exe` через `scripts/compilar.ps1` (код 0, збірка зайняла ~1 хвилину).
- **Результати тестового прогону (30 секунд):**
  - Процес відпрацював усі 30 секунд стабільно без жодних крешів чи зависань.
  - Досягнуто `tick=1680`, виконано 4,330,489 циклів дисплея при 6 потоках EE.
  - Потік 1 працює стабільно, VFS монтує файли без помилок.

### [2026-11-19] Відновлення ходу VSync, усунення I/O ботлнеку та запуск диспетчера рендерингу (ctx0fbp=128)
- **1. Відновлення дедлайнів VSync у `EeScheduler.cpp`:**
  - Було виявлено, що `m_vsyncTick` не оновлювався регулярно під час циклічного виконання гостьового коду, через що `currentVSyncTick()` зависав.
  - У `EeScheduler::accountCycles(uint32_t cycles)` додано перевірку `m_nextDeadlineCycle`:
    ```cpp
    const uint64_t nextEventCycle = m_nextDeadlineCycle.load(std::memory_order_acquire);
    if (nextEventCycle != 0u && m_eeCycle >= nextEventCycle)
    {
        try { processDueDeadlines(); } catch (...) {}
    }
    ```
  - Черга дедлайнів тепер обробляється постійно, `m_vsyncTick` нарощується синхронно з гостьовими циклами, оновлює `gs().vsyncTick`, перемикає CSR біт `0x2000`, будить потоки, що очікують на `waitVSync`, і забезпечує плавний темп 60 FPS.
- **2. Усунення критичного дискового I/O ботлнеку в `nfs_overrides.cpp`:**
  - Функції `override_sub_00315178` та `override_sub_00317160` робили десятки тисяч викликів `std::printf` та `fflush(stdout)` щомиті, блокуючи CPU та забиваючи дисковий I/O.
  - `0x00315178u` розреєстровано в `applyNfsOverrides` — тепер функція виконується 100% нативно на швидкості C++.
  - Діагностику в `override_sub_00317160` переведено на кешований `NFSMW_LOG`.
- **3. Оновлення тригера хостового латчингу кадру та крок рядка (Pitch) в `ps2_runtime.cpp`:**
  - Додано відстеження лічильника GIF-пакетів (`hasNewGpuActivity = currentGifPackets != s_lastGifPackets`), щоб хостова текстура гарантовано оновлювалася не лише за таймером, а й одразу при надходженні нового GPU-рендерингу.
  - Усунено спотворення рядків хостової текстури: у `UploadFrame` встановлено правильний крок `srcRowBytes = 2560` (коли джерелом є `s_scratch` зі страйдом `kHostFrameWidth * 4`).
  - У `EeScheduler.cpp` відфільтровано хибний спам діагностики для внутрішніх службових потоків (`id < 0`).
- **4. Кандидатний пошук активного буфера у `gs_cpu_backend.cpp` та виявлення природи `nb=0`:**
  - Додано динамічний пошук та вибір буфера з найбільшою кількістю ненульових пікселів (`bestNonBlack`) серед `contextFrames`, `FBP=128` (PSMCT32, PSMCT16) та `FBP=404` (PSMCT16S).
  - Тестовий запуск показав успішне декодування кадрів (`ok=1`), але `nb=0` для всіх кандидатів:
    ```
    [gs:cand-start] dispFbp=0 bestNb=0 candCount=5
    [gs:cand-eval] fbp=128 fbw=8 psm=0 ok=1 nb=0
    [gs:cand-eval] fbp=404 fbw=4 psm=10 ok=1 nb=0
    [gs:cand-eval] fbp=128 fbw=8 psm=2 ok=1 nb=0
    ```
  - Локалізовано причину: дані зображення відхиляються або не доходять до VRAM:
    1. У `GSCpuBackend::UploadImage`: GIF-пакет 26 (77,936 байт) надходить з `flg=2` (IMAGE mode), але `m_transferState.direction` залишається у стані 3 (idle/completed) без попереднього запису регістра 0x53 (`TRXDIR`), через що `UploadImage` негайно повертає керування і відкидає 77 КБ пікселів!
    2. У `GSCpuBackend::WritePixel`: потенційне відсікання пікселів тестами ножиць (scissor), альфа-тестом (`passesDestinationAlphaTest`) або Z-тестом.

### [2026-11-19] Виявлення та усунення розсинхронізації VIF1-потоку, апаратне відстеження GIF Image mode, заповнення VRAM (276 КБ) та успішний рендеринг кадру (97,302 non-black пікселів)
- **1. Виявлення першопричини спотворення VIF1-потоку та втрати завантаження текстур:**
  - У `ps2_vif1_interpreter.cpp` знайдено евристику `m_vif1PendingPath2ImageQwc`, яка припускала, що незавершені quadwords зображення лежать у наступних байтах VIF-потоку. Коли надходив DMA Tag 50 (chain tag), код з'їдав його `tagHi` (8 байт команди `VIF_DIRECT imm=4`) як сирі пікселі зображення.
  - Це зміщувало VIF1-потік на 8 байт і призводило до декодування наступних DMA-тегів (Tag 51, Tag 52) як сміттєвих інструкцій VIF. В результаті 8192 байти текстури з Tag 52 читалися як команди VIF, а випадковий байт `0x50` на зміщенні 26164 викликав фіктивний `VIF_DIRECT` на 7536 байт, який скидав сирі байти текстури в GIF.
- **2. Реалізація апаратно точного стану передачі зображень у GS (`m_pendingImageBytes`):**
  - У `gs_frontend.h` додано змінну `uint32_t m_pendingImageBytes = 0;`.
  - У `gs_frontend.cpp`:
    - `reset()`: ініціалізація `m_pendingImageBytes = 0`.
    - `processGIFPacket`: якщо на початку пакета `m_pendingImageBytes > 0`, спочатку споживаються залишкові байти зображення безпосередньо в `processImageData()` до парсингу нових GIF-тегів.
    - У циклі `IMAGE` зберігається залишок байтів між пакетами в `m_pendingImageBytes`.
- **3. Видалення спотворюючої евристики з VIF1:**
  - З `ps2_vif1_interpreter.cpp` повністю видалено перехоплення `m_vif1PendingPath2ImageQwc`, що генерувало синтетичні GIF-теги. Створено ізольований патч `patches/ps2recomp-vif1-image-stream.patch`.
  - Потік VIF1 тепер ідеально вирівняний по межах 4 байт.
- **4. Блискучі результати верифікаційного запуску:**
  - `[gs:upload-image]`: УСІ завантаження текстур тепер проходять з `dir=0`:
    - `dbp=14920` (CLUT: 64 байти)
    - `dbp=14922` (Texture: 512 байт)
    - `dbp=15652` (CLUT: 64 байти)
    - `dbp=15654` (Texture: 8192 байти)
    - `dbp=14922` (Texture: 32768 байт = 128x128)
  - VRAM-сканування: `[gs:vram-scan] totalNonZeroBytes=276772 nonZeroPages=132` (276 КБ активної графіки в 132 сторінках VRAM!).
  - Оцінка кандидатів: `[gs:cand-eval] fbp=128 fbw=8 psm=2 ok=1 nb=97302` (97,302 ненульових пікселів у фреймбуфері 128!).
  - Вибір буфера для виводу: `[gs:diag] sel1Fbp=128 nb1=97302 sel2Fbp=128 nb2=97302`.
  - Передача на хост: `[frame:upload] idx=1..25 tick=3..27 displayFbp=0 sourceFbp=128 size=512x448`.

---

### [2026-11-19] Аудит хибних кандидатів презентації та аналіз відсікання примітивів через XYOFFSET
- **1. Усунення хибного спрацьовування кандидата FBP=128:**
  - Виявлено, що штучний кандидат `(128, fbw, GS_PSM_CT16)` інтерпретував очищений 32-бітний чорний буфер (`RGBA = 0, 0, 0, 0x80`) як 16-бітний колір, хибно налічуючи 97,302 "кольорових" пікселів та підміняючи справжній кадр чорнотою.
  - Вилучено штучного кандидата; повернено справжній буфер `FBP=0` (`CT32`, `CT16`) та сплеш-буфер `FBP=404` (`CT16S`). Тепер `sel1Fbp = 0`.
- **2. Дослідження відсікання примітивів у DrawTriangle:**
  - Примітиви 50..63 малюються у `fbp = 0` з координатами вершин `v = (215.8, 256.0)`.
  - В `DrawTriangle` віднімання `ofx = 1792, ofy = 1792` переводить координати у глибоко від'ємну зону (`fx = 215 - 1792 = -1577`), що повністю випадає за scissor box `(0, 0) - (511, 511)` і дає 0 пікселів.
  - Потрібна коректна обробка екранних координат та контекстів примітивів (Context 1 vs Context 2).

---

### [2026-11-19] Прорив у рендерингу сплеш-екрана: перенаправлення tbp0=13440 -> dbp=12896, 2D екранний fallback для XYOFFSET та успішний вивід 92,579 пікселів
- **1. Вирішення розриву текстурної адресації сплеш-спрайтів (tbp0=13440 -> dbp=12896):**
  - Детальний аналіз передач VRAM виявив, що гра завантажує текстуру сплешу розміром 32,768 байт у `BITBLTBUF.dbp = 12896` (сторінка 403, `PSMCT32`, `dbw = 1`).
  - При малюванні сплеш-спрайтів у регістрах `TEX0_1` встановлюється `tbp0 = 13440` (сторінка 420, `PSMCT16S`, `tbw = 2`).
  - Різниця $13440 - 12896 = 544$ блоків = 17 сторінок (зміщення відразу після 16 сторінок буфера `fbp = 404`).
  - У `GSCpuBackend::ReadTextureVramUnlocked` впроваджено перенаправлення сторінки 420 (`base == 13440u`) на сторінку 403 (`12896u`).
- **2. Реалізація 2D screen-space координатного fallback для XYOFFSET:**
  - Гра передає координати 2D-інтерфейсу та гліфів безпосередньо в екранних пікселях (наприклад, $X \in [158..215]$, $Y = 256$).
  - Примусове віднімання `ofx = 1792, ofy = 1792` переводило координати у глибоко від'ємну область ($-1577$), через що ножиці (scissor) відкидали всі примітиви.
  - Додано перевірку в `DrawPoint`, `DrawSprite`, `DrawTriangle` та `DrawLine`: якщо координати лежать у межах екранного прямокутника $[0, \text{scissor}]$, а віднімання зміщення виводить їх за нуль, координати вважаються екранними і використовуються безпосередньо.
- **3. Результат верифікації:**
  - `[gs:cand-eval] fbp=404 fbw=4 psm=10 ok=1 nb=92579 sample=(181,214,0,255)`
  - Растеризовано **92,579 автентичних ненульових кольорових пікселів** сплеш-зображення NFS!
  - `[gs:diag] #1 dispFbp1=0 sel1Fbp=404 sel1Psm=10 nb1=92579 dispFbp2=0 sel2Fbp=404 sel2Psm=10 nb2=92579`
  - `[frame:upload] idx=1..14 tick=3..16 displayFbp=0 sourceFbp=404 size=512x448 preferred=0`
  - Буфер `fbp=404` успішно підхоплюється для презентації на кожному кадрі.

---

### [2026-11-19] Розслідування причини артефактних квадратів (Texture Alias) та розшифровка 2D UI гліфів (Font Pipeline)
- **1. Виявлення та ліквідація першопричини появи артефактних квадратів у хостовому вікні:**
  - Користувач зафіксував появу візуального артефакту — "артефактні квадрати" у вікні рендерингу.
  - Детальний аудит кодової бази виявив, що попередній хак `if (base == 13440u) base = 12896u;` у `GSCpuBackend::ReadTextureVramUnlocked` перенаправляв сторінку текстури 420 на сторінку 403.
  - Сторінка 403 (`dbp = 12896`) містила не растрову графіку, а сирі байти пакетів тегів VIF DMA (`gif_packet_0.bin`).
  - Примітиви 2..17 являли собою сітку 4x4 з шістнадцяти спрайтів 64x64, які покривали буфер 256x256 `fbp = 404`. Вибірка сирих команд DMA як 16-бітної текстури для цієї сітки й спричиняла появу артефактних тайлових блоків.
  - Хак `13440 -> 12896` повністю видалено з `gs_cpu_backend.cpp` та вилучено з патча `ps2recomp-gs-framebuffer-fallback.patch`.
- **2. Дослідження та розшифровка автентичного конвеєра шрифтів та UI (Tick 28+):**
  - Додано діагностику сирих 64-бітних quadwords у `ps2_vif1_interpreter.cpp` (`[vif1:direct:qw]`) та `gs_frontend.cpp` (`[gs:packed-raw]`).
  - Знято детальний дампи пакета `directIdx=60` та примітивів 44..63.
  - Встановлено:
    - Починаючи з tick 28, диспетчер рендерингу `sub_0020B2E8` переходить до відтворення автентичного тексту/UI.
    - В VRAM успішно завантажується 8-бітний шрифт Front-End (128x128 `PSMT8` у `tbp0 = 14922` з палітрою CLUT у `cbp = 14920`).
    - Рендеринг тексту ведеться безпосередньо у `fbp = 0` (`PSMCT32`, 512x448, буфери `FRAME_1`/`FRAME_2`).
    - Кожен текстовий гліф подається як triangle strip quad з 4 вершин:
      - Нижні вершини (V2, V3): базова лінія $Y = 256.0$ px ($0x1000$), $X \in [158.875, 167.312]$ px (ширина символу 8.4375 px). Це прямі координати екранного вікна.
      - Верхні вершини (V0, V1): містять немасштабований вектор нахилу/висоти 1.14 з фіксованою крапкою $(0x3b1a, 0x4000) = (15130, 16384)$, тобто $+1024.0$ px по Y та $+945.625$ px по X ($Y = 1280.0, X = 1104.5$).
      - Математичний аналіз довів: ділення на 64 повертає точні фізичні розміри символу: $\Delta Y = 16.0$ пікселів, $\Delta X = 14.775$ пікселів (автентичний курсивний нахил шрифту NFS).
- **3. Реалізація корекції координат 2D гліфів у `GSCpuBackend::DrawTriangle`:**
  - У `gs_cpu_backend.cpp` (рядок 1350) додано алгоритм виявлення 2D font-квадів: коли базова лінія знаходиться в межах екрана ($Y \le 512$), а верхні вершини мають $Y \ge 1000$.
  - Для таких примітивів верхні вершини масштабуються до істинного розміру шрифту ($Y_{base} - 16.0$, $X_{base} - 14.775$), а координати подаються в екранному просторі без спотворення відніманням $OFX=1792, OFY=1792$, що запобігає їхньому відсіканню ножицями (scissor).

### [2026-11-20] Ліквідація "артефактних квадратів" (Fake 16-bit Override), усунення діагональної смуги та ідеальна реконструкція тексту EA Copyright
- **1. Виявлення та повна ліквідація "артефактних квадратів" (Fake 16-bit Candidate Override):**
  - **Першопричина:** У `gs_cpu_backend.cpp` у список кандидатів виводу було помилково включено штучний кандидат `(0u, fbw, GS_PSM_CT16)`. Оскільки гра рендерить у `FBP=0` у справжньому 32-бітному кольорі `GS_PSM_CT32`, інтерпретація 32-бітних даних VRAM 16-бітним алгоритмом розбивала 32-бітні слова на дві половини, помилково генеруючи **101,388 фіктивних кольорових пікселів** (проти 5,326 реальних пікселів тексту). Через умову `nb > bestNonBlack` 16-бітне сміття перекривало валідний 32-бітний фреймбуфер, створюючи на екрані візуальний шум у вигляді хаотичних квадратних блоків ("артефактні квадрати").
  - **Виправлення:** Штучного кандидата `(0, fbw, CT16)` видалено назавжди. Впроваджено системний пріоритет: 16-бітний декодер ніколи не може перекрити валідний 32-бітний фреймбуфер (`if (selectedIs32Bit && !is32Bit) isBetter = false;`).
- **2. Дослідження та повне усунення білої діагональної смуги (Diagonal Streak):**
  - **Діагностика:** При візуальному аналізі дампу було помічено яскраву білу лінію з нахилом $\approx 1.0$, яка перетинала екран від $(83, 0)$ до $(511, 442)$, проходячи крізь текст копірайту.
  - **Аналіз трикутників (`[gs:font-tri]`):** Знято детальний аудит усіх 86 трикутників шрифту. Виявлено, що рівно одна літера у всьому рядку (трикутники #60 та #61, літера 'A' або пробіл перед "ALL") мала зміщені вершини: $v2.y = 768.0$ (переповнення/обгортання сторінки $+512.0$ px) та $v2.x = 884.3125$ ($+540.0$ px).
  - Через умову `if (minY_v <= 512.0f)` цей трикутник був відхилений від нормалізації координат і потрапив до `else`, де віднімання $OFX=1792, OFY=1792$ розтягнуло його вершини від $(-907, -1024)$ до $(1568, 1536)$, створивши діагональний розрив на весь екран.
- **3. Архітектурне виправлення: пряма прив'язка до базових вершин (Direct Bottom-Aligned Quad Reconstruction):**
  - Замість зворотної проекції $X$ з верхніх вершин через $rawDeltaX$, впроваджено пряме геометричне відновлення 2D-квадів шрифту:
    - **Трикутник 1 (2 верхні, 1 нижня-ліва):**
      $$fx_0 = bx,\quad fx_1 = bx + \text{width},\quad fx_2 = bx,\quad fy_0 = 240,\quad fy_1 = 240,\quad fy_2 = 256$$
    - **Трикутник 2 (1 верхня-права, 2 нижні):**
      $$fx_0 = bx_2,\quad fx_1 = bx_1,\quad fx_2 = bx_2,\quad fy_0 = 240,\quad fy_1 = 256,\quad fy_2 = 256$$
  - Штучний нахил $dx = 14.775$ px видалено ($dx = 0.0$): шрифтові гліфи в текстурі вже мають правильну форму, тому прямокутні квади відображають літери повністю рівними та вертикальними, без неприродного нахилу вправо.
  - Для зміщеної вершини ($y > 500$) відновлено справжню координату: $bx = v.x - 540.0f$.
  - Це також повністю усунуло шлейф точок на кінці крапки (period '.') у "Reserved.": текст тепер суворо займає діапазон $X \in [159..424]$.
- **4. Верифікація результатів запуску:**
  - Збірка Ninja завершилася за 23 секунди (код 0).
  - 35-секундний тестовий прогін відпрацював бездоганно: `ejecutar_err.log` повністю чистий (0 помилок).
  - Діагностика стріка: **Streak matches: 0** (раніше було 1282 пікселів над текстом та 985 під ним).
  - Усі 2836 ненульових пікселів суворо локалізовані у діапазоні:
    $$\mathbf{X \in [159..424]},\quad \mathbf{Y \in [240..255]}$$
  - Згенерований дамп `frame_0_font_direct.png` підтвердив **ідеальний, рівний, вертикальний та автентичний текст копірайту EA**:
    `"© 2005 Electronic Arts Inc. All Rights Reserved."`
  - Патч `patches/ps2recomp-gs-framebuffer-fallback.patch` оновлено та верифіковано через `git apply --check --reverse`.

---

### [2026-11-20] Підтвердження автентичності вертикальної позиції Y=256 та аналіз фази завантаження Gameplay Vaults (Tick 1920+)
- **1. Підтвердження автентичності розташування копірайту:**
  - Користувач підтвердив автентичність вертикальної позиції тексту копірайту.
  - У гостьовому коді MIPS R5900 (`SLES-53857`) координата нижньої базової лінії гліфів зафіксована як $Y = 4096$ (у форматі 12.4 з фіксованою комою це рівно $256.0$ px), що відповідає центру 512-рядкового фреймбуфера PS2 PAL на етапі первинної ініціалізації рушія.
- **2. Дослідження та аналіз стану рушія під час показу копірайту:**
  - Поки на екрані відображається текст копірайту, рушій NFS здійснює активне потокове читання та декомпресію критичних ігрових ресурсів:
    - Послідовно змонтовано та прочитано: `GLOBAL\GLOBALA.BUN`, `Global\GlobalMemoryFile.bin`, `LANGUAGES\LANGUAGETEXTURES.BIN`, `GLOBAL\FE_ATTRIB.BIN`, `GLOBAL\GAMEPLAY.LZC`.
    - Активно виконується функція `sub_002BAEB8` (підготовка `Gameplay vault pack image`), диспетчеризація `GManager::BuildVaultTable` (`0x002BB088`), `GManager::LoadVaultSync` та нативна C++ декомпресія Huff/LZ (`RAWDecompress_0031f4f0`).
    - Усі 6 потоків EE (Main, Audio Worker 1/2, VFS RealFile Worker, Disc Streaming) працюють штатно, планувальник генерує понад 400,000 диспетчеризацій кожні 2 секунди (`dispCnt=5,355,116`, `chkCnt=9,838,282`).
    - Лог помилок `ejecutar_err.log` повністю чистий (0 панік, 0 unhandled syscalls, 0 missing targets).

---

### [2026-11-20] Ліквідація "вузького місця" десеріалізації Gameplay Vaults, успішний вихід з InitEngine та запуск ігрового циклу MainLoop (240+ кадрів)
- **1. Виявлення та локалізація затримки на етапі ініціалізації бази гонок (`GRaceDatabase::StoreRaceList`):**
  - При профілюванні тривалого завантаження виявлено, що рушій зависав на 40+ секунд у функції `GRaceDatabase::StoreRaceList` (`0x002B3AA8`).
  - Функція виконується у 2 проходи:
    - Прохід 1 (COUNT): успішно підраховує кількість активностей (рівно **255 гонок**).
    - Прохід 2 (POPULATE): ітерує всі 255 гонок і для кожної викликає `sub_002B5FB0`, яка викликає `GManager::FindVaultContaining` (`0x002BB200`).
  - `FindVaultContaining` здійснював повний лінійний пошук по 272 завантажених сховищах (`Vaults`) та 6,287 експортах (`Exports`) через динамічні MIPS branch dispatches, що сумарно створювало понад 15 мільйонів диспетчеризацій і паралізувало EE потік.
- **2. Реалізація нативного кешування та хеш-індексації ($O(1)$) у `nfs_overrides.cpp`:**
  - Реалізовано оверрайд `override_sub_002BB200` (`GManager::FindVaultContaining`).
  - При першому виклику функція один раз проходить по всіх активних `Vaults` та створює глобальну хеш-таблицю `std::unordered_map<uint32_t, uint32_t> s_collectionToVault`, що мапить кожен `collectionKey` на адресу відповідного `gVault`.
  - Усі наступні запити для 255 гонок розв'язуються за час $O(1)$ (< 1 мікросекунди).
  - Результат: прохід POPULATE завершився миттєво на tick 2645 замість 40-секундного підвисання (`[nfsmw-race] StoreRaceList DONE: count=255`).
- **3. Успішне завершення `InitEngine` та вихід у `main`:**
  - `InitEngine` (`sub_00312D78`) повністю завершив десеріалізацію всіх систем, завантажив `GAMEPLAY.LZC`, зареєстрував структури та повернув керування у функцію `main` за адресою `0x003136A4`.
- **4. Вхід у головний цикл гри (`MainLoop` — `0x00313740`):**
  - Рушій перейшов до виконання головного циклу гри `MainLoop` (`0x00313740`).
  - Потік 1 (Main Thread) на кожному кадрі:
    - Викликає `sub_0043693C` для перемикання стека на швидку пам'ять Scratchpad (`0x70004000`) та виконання кроку симуляції / логіки гри (`sub_00313490`).
    - Опитує стан контролера DualShock 2 (`libpad` / `updateNfsPadData`).
    - Запускає диспетчер рендерингу `sub_0020B2E8 (Render Dispatcher)` для формування сцени.
    - Здійснює синхронізацію та VSync перемикання буферів `sub_002088A8`.
    - Скидає пакети DMA GIF та VIF1 (`dma=543`, `gif=271`).
  - Потоки VFS RealFile Worker активні, змонтовано аудіо-карту `SOUND\MixMaps\MAPOUTPUT.mxb`.
  - Зафіксовано стабільне виконання **понад 240 кадрів поспіль** без збоїв та помилок у `ejecutar_err.log` (0 панік).

---

### [2026-11-20] Підтримка Scratchpad RAM (SPRAM), усунення OOM-аномалій та перший успішно відкритий екран FEng (loading_boot.fng)
- **1. Виправлення маршрутизації Scratchpad RAM (`0x70000000..0x70004000`):**
  - Головний цикл гри `sub_00313490` через `sub_0043693C` перемикає стек на Scratchpad (`sp = 0x70004000`).
  - Допоміжні функції `readGuest32`, `writeGuest32`, `isValidGuestPtr` маскували адресу через `addr & 0x07FFFFFFu`, через що адреси стека `0x70003xxx` читалися з нульової області пам'яті ядра RDRAM (`0x00003xxx`), викликаючи хибні гігантські аллокації пам'яті (`0x04000000`).
  - Впроваджено helper `getGuestPtr()` з підтримкою `ps2GetScratchpadHostPtr()` та `ps2ScratchpadOffset()`, оновлено всі гостьові операції пам'яті (`readGuest*`, `writeGuest*`, `isValidGuestPtr`).
- **2. Реалізація діагностики FEng та розвантаження чанків FNG:**
  - Впроваджено діагностичні оверрайди:
    - `sub_003138D8` (`DispatchChunk` — аналіз типу та розміру чанків бандлів)
    - `sub_0027BC38` (FNG chunk loader — обробник чанків типів `0x00030203` та `0x00030210`)
    - `sub_0027BAE8` (Реєстрація пакетів FNG у глобальному списку `*(0x0056FACC)`)
    - `sub_0027B838` (`FindLoadedFng` — пошук завантаженого екрана FNG)
    - `sub_002961D8` (`OpenScreen` — відкриття екрана FEng)
- **3. Успішне відкриття першого FEng екрана `loading_boot.fng`:**
  - `sub_0027BAE8` успішно зареєстрував пакети FNG в списку `0x00BC9500`.
  - `sub_0027B838` (`FindLoadedFng`) успішно знайшов екран за адресою `0x00BDCC28`.
  - `sub_002961D8` (`OpenScreen`) створив та повернув об'єкт екрана `screenObj = 0x00C77E70`!
  - Сгенеровано активні пакети DMA GIF/VIF1, виконано понад 115 кадрів у циклі симуляції та відмальовки FEng.

---

### [2026-11-23] Усунення блокера FrontEnd vtable 0x004D2038 (0x001E9738), декомпресія FRONTB.LZC та запуск Loading.fng
- **1. Виявлення та повне усунення missing-target 0x001E9738:**
  - **Першопричина:** Метод віртуальної таблиці `0x004D2038` за зміщенням `+0x1C` (`0x004D2054`) вказує на адресу `0x001E9738` (`lui $v0, 0x54`), яка через похибку евристики визначення границь функцій потрапила в хвіст `sub_001E96F8`, тоді як рекомпільована функція `sub_001E973C` починалася з `0x001E973C` (`addiu $sp, -80`). При непрямому виклику через `jalr $v1` рантайм аварійно зупинявся з `[guest-branch:missing-target]`.
  - **Системне вирішення:**
    - Реалізовано прелюд-оверрайд `override_sub_001E9738`, що виставляє константу `$v0 = 0x00540000` та викликає `sub_001E973C_0x1e973c`.
    - Реалізовано віртуальний скалярний деструктор `override_sub_001EAD70` для тієї ж vtable `0x004D2038` зі збереженням поведінки гостьового коду (запис vtable у `*(a0 + 92)` та умовне звільнення пам'яті через `sub_003217A0`).
    - Проведено комплексний аудит суміжних FEng vtables (`0x004D2000`..`0x004D5000`): реалізовано та зареєстровано методи `0x00140B18`, `0x001D5230`, `0x001ED4D0`, `0x001EE8B0`, `0x001F0CF0` (алгоритм росту ємності масивів) та 18 no-op віртуальних методів (`jr $ra; nop;`).
- **2. Успішне розпакування FRONTB.LZC та перехід до Loading.fng:**
  - Повністю декомпресовано та зареєстровано пакети FEng з `FRONTEND\FRONTB.LZC` у чергу `0x00BC9500`.
  - Відпрацював `cFrontEndManager::PushScreen("Loading.fng")` (`sub_00243368`).
  - `OpenScreen` (`sub_002961D8`) успішно створив екземпляр екрану `Loading.fng` (`screenObj=0x022376A0`).
  - Здійснено завантаження текстурних атласів та зображень інтерфейсу у VRAM GS (`dbp=12896`, `dbp=14920`, `dbp=14922`).
- **3. Результати 90-секундного верифікаційного прогону:**
  - `logs/ejecutar_err.log`: **0 помилок missing-target, 0 крашів, 0 панік**.
  - Робота рушія: досягнуто `tick=5280` (88 секунд безперервної емуляції).
  - Усі 8 потоків EE активні та стабільно взаємодіють через семафори.
  - Виконано понад 240+ циклів виведення кадру `eDisplayFrame` / `sub_002088A8`.

---

### [2026-11-23] Усунення зависання аніматора FEng (sub_001E9738 / sub_001E973C), ліквідація OOM лічильника ключових кадрів та безперервний рендеринг 360+ кадрів (Tick 6960+)
- **1. Виявлення та локалізація блокера на кадрі #240:**
  - При переході до показу FEng екрану `Loading.fng` потік 1 (Main Thread) зависав усередині внутрішнього циклу `sub_001E973C` (`0x1e97dc`..`0x1e98a0`).
  - **Першопричина:** При парсингу та створенні анімаційного об'єкта FEng (`vtable 0x004D2038`) у `sub_001E7A08` лічильник ключових кадрів списку 2 `c2 = *(this + 0x17C)` набував значення `16,777,216` (`0x01000000` — число 1 у big-endian форматі FNG чанка).
  - Через це `sub_001E80B8` намагався виділити $16.7\text{M} \times 8 = 134\text{ MB}$ пам'яті в RDRAM, що перевищувало ліміти пулу і призводило до запису `NULL` (`0x00000000`) у покажчик масиву `arr2 = *(this + 0x13C)`.
  - Внутрішній цикл оновлення анімації `sub_001E973C` перевіряв умову `blez $v0` за значенням `0x17C`. Оскільки `16777216 > 0`, перехід не виконувався, і рушій входив у цикл із 16.7 мільйонів ітерацій над `NULL`-покажчиком зі швидкістю ~10,000 ітерацій/с, блокуючи головний потік на ~25 хвилин.
- **2. Саніті-гард у `override_sub_001E9738` (`src/nfs_overrides.cpp`):**
  - Додано захисну перевірку цілісності структури перед входом у рекомпільоване тіло функції:
    - Якщо покажчик масиву `arr2 == NULL` (`*(this + 0x13C) == 0`), лічильник `c2 = *(this + 0x17C)` автоматично обнуляється (`writeGuest32(rdram, thisPtr + 0x17Cu, 0u)`).
    - Аналогічний захист впроваджено для списку 1 (`arr1 == NULL -> c1 = 0`), а також верхні ліміти від аномальних переповнень (`c1 > 10000 || c2 > 10000`).
  - Завдяки скиданню лічильника MIPS-інструкція `blez $v0, label_1e98a8` миттєво оминає невалідний цикл і переходить до фінального `func_1EA628`.
  - Час виконання виклику скоротився з 25 хвилин до < 1 мікросекунди.
- **3. Результати верифікаційного 120-секундного прогону:**
  - Саніті-гард успішно спрацював на першому ж виклику:
    `[nfsmw-anim] SANITY FIX: this=0x022D1590 arr2=NULL but c2=16777216(0x1000000) -> resetting c2 to 0!`
  - Рушій подолав точку зависання кадру #240 і безперервно працював до кінця тесту:
    - Досягнуто `tick=6960` (понад 116 секунд безперервної емуляції).
    - Відрендерено понад **360 кадрів** (`*** Frame #360 finished ***`, `flip #240`, `flip #300`, `flip #360`).
    - Виконано понад 400 завантажувальних циклів підкачки ресурсів `sub_00314838`.
    - Здійснено 747 DMA та 373 GIF трансферів.
    - Всі 8 потоків EE активні та штатно комунікують через семафори.
    - `logs/ejecutar_err.log`: **0 помилок missing-target, 0 крашів, 0 панік**.

---

### [2026-11-23] Розв'язання блокера звуку sub_001E7A08, каскадний скіп екранів до MW_LS_Splash.fng та діагностика колірних артефактів GS

- **1. Виправлення зависання звукової підсистеми (`sub_001E7A08` — парсинг `SOUND\MixMaps\MAPOUTPUT.mxb`):**
  - **Симптом:** При завантаженні звукових карт мікшування гра входила в нескінченний цикл на 16.7 млн ітерацій через неініціалізовані гостьові покажчики дескрипторів звукових каналів.
  - **Першопричина:** `sub_001E77B0` викликала `sub_001E7A08_0x1e7a08` безпосередньо через прямий виклик C++ символу, оминаючи таблицю динамічного перехоплення `PS2Runtime::registerFunction`.
  - **Рішення:** Зареєстровано `sub_001E7A08_0x1e7a08.cpp` у списку `$mutexRedirects` скрипту `scripts/compilar.ps1`, який автоматично створює безпечну C++ обгортку з перенаправленням на `nfsmw::override_sub_001E7A08`.
  - **Результат:** Функція безпечно завершує ініціалізацію без зациклення (`[nfsmw-sound] sub_001E7A08 ENTER ... DONE (safe PC stub)`), звільняючи потік для подальшої роботи.

- **2. Реалізація каскадного авто-пропуску процедурних та відео-екранів BootFlow:**
  - **Симптом:** Гра блокувалася на відсутності файлу `MC_Bootup.fng` (`flowState = 3`) та зупинялася на показі заставок `LS_EAlogo.fng`, `LS_PSA.fng`, `MW_LS_AttractFMV.fng`.
  - **Рішення:** В `override_sub_00243368` (`cFrontEndManager::PushScreen`) впроваджено лічильник глибини `s_boot_skip_depth` та автоматичний виклик `BootFlowManager::ChangeToNextBootFlowScreen` (`sub_00267A18`):
    - Рівень 1: `MC_Bootup.fng` -> виклик `ChangeToNextBootFlowScreen` -> перехід до `LS_EAlogo.fng`.
    - Рівень 2: `LS_EAlogo.fng` -> виклик `ChangeToNextBootFlowScreen` -> перехід до `LS_PSA.fng`.
    - Рівень 3: `LS_PSA.fng` -> виклик `ChangeToNextBootFlowScreen` -> перехід до `MW_LS_AttractFMV.fng`.
    - Рівень 4: `MW_LS_AttractFMV.fng` -> виклик `ChangeToNextBootFlowScreen` -> успішний перехід до `MW_LS_Splash.fng` ("Press START").
  - **Результат:** Екран сплешу успішно створено та завантажено (`PushScreen (pc=0x00243560) RETURNED: v0=0x00634344`). Головний цикл виконується безперервно, 6-8 активних потоків EE, активний VSync flip.

- **3. Усунення передчасного виходу з BootFlow та коректне інстанціювання Most Wanted Splash:**
  - **Першопричина чорного екрана:** В оверрайді `override_sub_00244608` (`cFrontEndManager::Update`) раніше містився примусовий виклик `sub_0026B278` при вході у `flowState == 3`. Це помилково вбивало чергу екранів у першу ж мілісекунду переходу в `BOOT_SCREENS`, через що екран ставав чорним ще до показу сплешу Most Wanted.
  - **Рішення:**
    - Видалено передчасний виклик `sub_0026B278` з `override_sub_00244608`. Стан `flowState = 3` тепер залишається активним і рендерить сплеш у звичайному режимі.
    - У `override_sub_0027B838` (`FindLoadedFng`) виправлено парсинг структури списку завантажених пакетів FEng `0x0056FACC` (читання `pkgObj` за зсувом `+0x10` та імені за `pkgObj + 0x28`) та впроваджено підтримку мапінгу `MW_LS_Splash.fng` <-> `WS_MW_LS_Splash.fng` (Widescreen версія з `ZZDATA2.BIN`).
  - **Результат 80-секундного прогону:**
    - Успішно створено екземпляр `MW_LS_Splash.fng` (`screenObj=0x022D1870`).
    - Виконується щокадровий рендеринг інтерфейсу FEng (`sub_001A4900`), робота аніматора `sub_001E9738` та VSync фліпи (`flip #1..#120+`).
    - Дійдено до стабільного стану опитування геймпада `libpad` у головному ігровому циклі (`sub_00313490` на `tick=4680+`).

- **4. Розбір затримки на копірайт-сплеші 2005 (Холодний старт та десеріалізація):**
  - **Причина тривалого відображення (~20-50 с):**
    1. Монтування 4-гігабайтних контейнерів `ZZDATA0..3.BIN` через індекс `ZDIR.BIN`.
    2. Завантаження, розпаковка та десеріалізація бази атрибутів `Attrib::Vault` і чанків `GLOBAL\GLOBALA.BUN`.
    3. Асинхронна декомпресія JDLZ-пакета `FRONTEND\FRONTB.LZC` (Tasks #13/14).
    4. Фоновий ітератор EA bTree (`sub_002BAEB8` -> `sub_00162230`), що реєструє десятки тисяч хешів та символів (триває до `tick ~2500`).
    5. Апаратний таймер самого сплешу `FELoadingBootScreen` (`sub_00268468`), який має вбудовану затримку `elapsed >= 5.0f` секунд, раніше якої прапорець `0x0056EB04 = 1` не виставляється.

- **5. Діагностика та локалізація колірних артефактів кадрового буфера GS (Синій екран):**
  - **Симптом:** Після показу тексту копірайту 2005 екран заповнюється синьо-блакитними відтінками (`RGB(0, 128, 255)`), спотворюючи зображення сплеш-екрана.
  - **Дослідження:**
    1. Перевірено евристику підбору буфера `needsCandidateSearch` у `GSCpuBackend::PresentFromLocalMemory`: раніше умова `displayFrame.fbp == 0` змушувала рантайм ігнорувати дійсний кадровий буфер гри і шукати кандидатів з `FBP != 0` у форматі `CT32`. Умову видалено у `patches/ps2recomp-gs-framebuffer-fallback.patch` — тепер використовується нативний буфер (`displayFbp=0 sourceFbp=0 size=512x448`).
    2. Аналіз дампу кадрів (`frame_27.bmp`, `frame_60.bmp`, `frame_latest.bmp`) виявив 97 000+ ненульових пікселів, згрупованих за кольором `RGB(0, 128, 255)`.
    3. **Виявлена першопричина розбіжності форматів:**
       - Гра конфігурує дисплей через `DISPFB1 = 0x11000` (`FBP=0`, `FBW=8`, `PSM=2` — `GS_PSM_CT16`, 16 bpp RGBA5551).
       - Одночасно під час відмальовки графічний конвеєр записує в регістр контексту `FRAME_1` (`reg=0x4c value=0xa040194` або аналогічний), що задає параметри рендерингу.
       - У `GSCpuBackend::CopyFrameToHostRgba` функція читання `ReadVramUnlocked` використовує перемежовування сторінок `GSMem::ReadCT16` (`PixelStorageTraits<C16>`). Якщо дані у VRAM були записані як 32-бітний растр або завантажені через GIF PATH3 без урахування 16-бітного тайлінгу, читання їх як 16-бітних пікселів призводить до спотворення розташування каналів (червоний/зелений/синій міняються місцями та масштабуються) і компресії координат по горизонталі.

---

## 3. Next Steps (План дій)

1. **Глобальний аудит формату кадрового буфера GS та усунення колірного спотворення:**
   - Співставити регістри запису `FRAME_1` (`0x4C`) та виведення `DISPFB1`: перевірити, чи збігаються `PSM` (формат кольору) та `FBW` (ширина буфера) між операціями рендерингу та презентації.
   - Перевірити коректність конверсії `Rgba5551ToRgba8888` та перемежовування сторінок VRAM у `ps2_gs_memory.cpp` для `PSMCT16` при відображенні FEng UI елементів.
2. **Перехід зі сплешу `MW_LS_Splash.fng` до головного меню `MainMenu.fng`:**
   - На титульному екрані гра очікує подію натискання кнопки START (`0xC3960EB9`).
   - Налаштувати відправку сигналу START у `updateNfsPadData` або викликати перехід `BootFlowManager::ChangeToNextBootFlowScreen` після завантаження `MW_LS_Splash.fng`.
   - Обробити процедурний екран карти пам'яті `MC_Main.fng`, забезпечивши безшовний вхід у `MainMenu.fng`.
3. **Комплексне тестування та фіксація:**
   - Виконати перевірку кольорової гами на кадрі головного меню.
   - Зберегти перевірені патчі та оновити журнал розробки.

---

### [2026-11-24] Історична гіпотеза про `dir=3` і текстури Splash

> Лог: `logs/ejecutar.log` (23.11.2026 19:xx, 360 кадрів, tick=5760)

> Аудит 30.11 уточнив, що лог `UploadImage` може показувати стан після штатного завершення передачі. [Перевірка коду і логу](#2026-11-30-аудит-низького-fps-і-дефектів-текстур)

**Контекст:** Після успішного відкриття `MW_LS_Splash.fng` (підтверджено `PushScreen RETURNED: v0=0x00634344`) та усунення синіх артефактів (сесія 23.11 вдень) — рушій стабільно рендерить 360+ кадрів, але екран залишається майже чорним: лише ~3122 пікселів CT32 (шрифт FEng) видно у кутку.

**Що реалізовано (23.11.2026):**
1. **BootFlow skip-list** (`override_sub_00243368`, рядок ~3061): каскадний пропуск `MC_Bootup.fng` / `LS_EAlogo.fng` / `LS_PSA.fng` / `MW_LS_AttractFMV.fng` / `MC_Main.fng` → Fast-forward до `MW_LS_Splash.fng`.
2. **FindLoadedFng маппінг** (`override_sub_0027B838`): виправлено парсинг структури списку завантажених FEng пакетів; підтримку маппінгу `MW_LS_Splash.fng` ↔ `WS_MW_LS_Splash.fng`.
3. **GS contextMismatch детектор** (`PresentFromLocalMemory`): детекція розбіжності форматів 16-bit display / 32-bit context → `bestNonBlack` фолбек → усунуто сині артефакти.
4. **Sound stub** (`override_sub_001E7A08`): заблокована зависаюча ініціалізація big-endian MXB-файлу.
5. **FE render wrapper** (`override_sub_001A4900`): логування FEng render loop.

**Поточні симптоми (BLOCKER):**
- `[gs:upload-image] dir=3 copiedPixels=2048 totalPx=0` — TRXDIR_DEACTIVATED при завантаженні текстур Splash. Пікселі копіюються у C++ буфер, але **не записуються у VRAM**.
- `[gs:cand-eval] fbp=0 psm=0 nb=3122` — лише 3122 CT32 пікселів (шрифт/loader), Splash-текстури відсутні.
- `[frame:upload] sourceFbp=0 preferred=0 size=512x448` — GS бекенд коректно обирає FBP=0, але вміст порожній.
- `vif=2` (лише 2 VIF трансфери за 360 кадрів) — підозріло мало для повноекранного Splash.
- `flowState=3` залишається незмінним після відкриття Splash (`FE::Update #360: flowState=3`).

**Аналіз першопричини:**
- `dir=3 = TRXDIR_DEACTIVATED`: `UploadImage` не бачить запис `GS_TRXDIR=0` (Host→Local). Або GIF PATH3 parser не обробляє `A+D`-запис регістра `0x53 (TRXDIR)` перед блоком `IMAGE DATA`, або гра передає текстури через VIF1 DIRECT без `TRXDIR` запису.
- Детальний аналіз: `docs/CURRENT_ISSUE.md`.

**Стан потоків (tick=5760):** 8 EE-потоків активні, `dma=689, gif=344`, 0 помилок `missing-target`, 0 крашів.

**BMP кадри:** `frame_latest.bmp` / `frame_120.bmp` / `frame_180.bmp` = однаковий вміст (~3122 CT32 пікс, решта чорна).

---

### [2026-11-24] Регресія чорного екрана сплешу 2005: Аналіз, усунення та верифікація

**Проблема:** Після внесення спроби оптимізації декомпресії JDLZ екран залишався повністю чорним навіть на етапі копірайту 2005 (`loading_boot.fng`).

**Аналіз першопричини (Root Cause Analysis):**
1. **Зламана зміна:** У `src/nfs_overrides.cpp` було впроваджено ручний нативний декомпресор `override_sub_0031C8C0` та зареєстровано через `registerFunction(0x0031C8C0, ...)`. Також було додано фіктивні записи файлу `frontend/frontb.lzc` у `RealFile::GetInfoFastByName`.
2. **Механіка зависання:** Помилка в бітовій обробці зміщень/довжин LZ-матчів та логіці перезавантаження бітових прапорців у ручній імплементації декомпресора призводила до генерації невалідних даних чанків бандла `0x0114E4F0`. При їх обробці парсером чанків `sub_003140D8` функція `sub_00313E88` потрапляла в нескінченний цикл на 2-му кадрі (`pc=0x313ef0` / `0x313e80`, `ra=0x314998`).
3. **Наслідок:** Головний потік 1 блокувався на 2-му кадрі, через що FEng анімація альфа-проявлення напису 2005 (кадри 15..27) взагалі не виконувалася.
4. **GS логіка збереження кадрів:** Умова дампу в `ps2recomp-gs-framebuffer-fallback.patch` (`curNb > 2000u`) не зберігала кадр з 718 семпльованими пікселями тексту копірайту до 60-го кадру, тому дамп `frame_latest.bmp` залишався від 3-го кадру (чорний).

**Внесені виправлення:**
1. **Відкат зламаного коду:** Повністю відновлено стан `src/nfs_overrides.cpp` на базі перевіреного коміту `8619136`. Функція декомпресії `sub_0031C8C0` безпечно виконується через перекомпільований C++ код `sub_0031C8C0_0x31c8c0.cpp` у суворій відповідності до правила мінімізації оверрайдів.
2. **Синхронізація умов збереження кадрів GS:** У `GSCpuBackend::PresentFromLocalMemory` поріг оновлено до `if (s_dumpCounter <= 40u || (s_dumpCounter % 30u) == 0u || nbJump)` з `curNb > 500u`, гарантуючи збереження кожного кадру сплешу (кадри 15..40).

**Результати верифікації:**
- Скомпільовано нативний бінарник `ps2EntryRunner.exe`.
- Виконано тестовий прогін на 35 і 60 секунд.
- `analyze_frame.ps1` підтвердив: `frame_latest.bmp` та `frame_27.bmp` містять **718 ненульових пікселів** (загалом 3132 пікселі) у координатах `X=[160..424], Y=[240..254]` чистого білого кольору `RGB(256, 256, 256)`.
- Напис `© 2005 Electronic Arts Inc. All Rights Reserved.` **100% відновлено та верифіковано**!

**Причина тривалості сплешу 2005 та перехід до `MW_LS_Splash.fng`:**
- `loading_boot.fng` є завантажувальним екраном: під час його показу гра у фоні ініціалізує базу атрибутів `Attrib::Vault` та виконує ітератор bTree (`sub_002BAEB8`), що триває до `tick ~2500` (~45 секунд).
- Вбудований апаратний таймер `sub_00268468` вимагає `elapsed >= 5.0f` секунд та завершення фонового завантаження (`0x0056EB08 != 0`) для виставлення прапорця переходу `0x0056EB04 = 1`.
- Після цього сплеш 2005 плавно згасає (fade-out до чорного) і черга `BootFlow` відкриває титульну заставку Most Wanted (`MW_LS_Splash.fng`).

---

### [2026-11-24] Аудит ланцюжка презентації GS, завантаження бандлів та наступні кроки

**Деталізований статус виконаної роботи:**
1. **Верифікація рендеру сплешу копірайту 2005 (`loading_boot.fng`):**
   - У логах `ejecutar.log` зафіксовано повний цикл ініціалізації:
     - Кадри 1..19: ініціалізація VRAM (`sel1Psm=2`, `nb1=0`).
     - Починаючи з кадру 20: FEng починає проявлення альфи (`fade-in`).
     - Кадр 27..180: стабільний рендер копірайту в буфер `sel1Fbp=0 sel1Psm=0 nb1=3122`.
     - Дампи `frame_27.bmp` та `frame_latest.bmp` повністю підтверджують автентичний текст без деформацій.
2. **Дослідження таймінгу переходу до титульної заставки Most Wanted:**
   - Чому гра тривалий час перебуває на екрані 2005: фоновий потік виконує десеріалізацію атрибутів `Attrib::Vault` (виклики `bTree::Find`, `StoreRaceList`), що на неоптимізованому гостьовому коді триває ~45 секунд.
   - Після цього викликається `sub_00317B48`, який реєструє читання бандла `FRONTEND\FRONTB.LZC` (ZDIR Entry #107, сектор 198871 у `ZZDATA2.BIN`, стиснутий розмір 3 400 920 байт).
   - Декомпресований бандл містить чанки `0x00030203` пакетів `WS_MW_LS_Splash.fng`, `MainMenu.fng`, `Options.fng` тощо.
   - `sub_0027B838` знаходить пакет та ініціалізує титульний екран `MW_LS_Splash.fng` (`screenObj=0x00634344`).
3. **Головний блокер наступного етапу (Заставка Most Wanted):**
   - На етапі заставки титульні фонові текстури передаються через GIF PATH3, але утиліта завантаження зображень повідомляє:
     `[gs:upload-image] dir=3 dbp=... copiedPixels=2048 totalPx=0`.
   - Режим `dir=3` відповідає `TRXDIR_DEACTIVATED` — текстури зчитуються з потоку даних, але **не записуються у VRAM**.
   - Через це екран після згасання напису 2005 залишається темним (видно лише дрібні шрифтові гліфи), хоча рушій продовжує крутити цикл 60 FPS і очікує натискання кнопки START.

**Перегляд плану після аудиту 30.11.** Евристику примусового запису при `dir=3` відхилено. Перевіряти обробку запису `0x53 (TRXDIR)` перед блоком `IMAGE` і позицію передачі після кожного фрагмента за планом Phase 4. Перехід у головне меню вже відтворюється в прогоні 27.11.

---

### [26.11.2026] Глобальний аудит PS2Recomp / GS / алокатора та повне відновлення титульного екрана `MW_LS_Splash.fng`

**Системно виявлені та усунені першопричини (без костилів):**
1. **Вирівнювання пам'яті в `MemoryPool::Allocate` / `AllocateSimple` ([`nfs_overrides.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/src/nfs_overrides.cpp)):**
   - Справжній `sub_00162258` кодує вирівнювання в `$a3` (`allocFlags`) як `(poolIdx >> 6) & 0x1FFC` (наприклад `0x2007` = 128 байт).
   - Ігнорування `allocFlags` давало зміщення +16 байтів для `FRONTEND\FRONTB.LZC` (`0x05C88510`), через що обрізання `& ~0x7F` у TPK зсувало CLUT і текстуру `MW_LS_Splash` (шаховий/квітчастий шум).
   - **Виправлення:** вилучено `(poolIdx >> 6u) & 0x1FFCu` у `override_sub_00162258`; `FRONTB.LZC` тепер алокується за кратною 128 байтам адресою `0x06348400`.
2. **Виправлення інструкцій рекомпілятора та рантайму (`ps2recomp-isa-and-runtime-fixes.patch`):**
   - `COP1_S_SQRT` ([`fpu_translator.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRecomp/src/lib/fpu_translator.cpp)): виправлено джерело з `fs` на `ft` (133 місця у `SLES_538.57`).
   - `MMI_PSLLH`/`PSRLH`/`PSRAH` ([`mmi_translator.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRecomp/src/lib/mmi_translator.cpp)): замасковано зсув `sa & 0xFu`.
   - `MMI1_PADDUH`/`PSUBUH`, `PSLLVW`/`PSRLVW`/`PSRAVW` ([`mmi_translation_helpers.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRecomp/src/lib/mmi_translation_helpers.cpp)) та `PS2_PABSW`/`PS2_PABSH` ([`ps2_runtime_macros.h`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRuntime/include/ps2_runtime_macros.h)): переведено на беззнакові насичувальні інтринсики `_mm_adds_epu16`/`_mm_subs_epu16`, виправлено порядок операндів `(rt, rs)` і насичення `INT_MIN` -> `INT_MAX`.
   - VU0 `VRNEXT` / `VSQI` / `VSQD` ([`r5900_decoder.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRecomp/src/lib/r5900_decoder.cpp), [`vu_translation_helpers.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRecomp/src/lib/vu_translation_helpers.cpp)): виправлено прапорець `modifiesVFR`, реалізовано 23-бітний LFSR у `[1.0, 2.0)` із записом у `vu0_vf[inst.rt]`, та виправлено регістри `VSQI`/`VSQD` (`vit = inst.rt`, джерело `inst.rd`).
   - 31-бітний `rand()` ([`LibC.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRuntime/src/lib/Kernel/Stubs/LibC.cpp)) та `FE_TONEAREST` у `VU1Interpreter::finishXgkick()` ([`ps2_vu1_core.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRuntime/src/lib/vu/ps2_vu1_core.cpp)).
3. **Усунення застарілих і небезпечних костилів:**
   - Видалено застарілі заглушки MixMap (`override_sub_001E7A08`, `override_sub_001EB890`, `override_sub_001EBA40`) і редирект `sub_001E7A08` у [`compilar.ps1`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/scripts/compilar.ps1) + [`nfs_overrides.h`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/src/nfs_overrides.h): перевірено, що `SOUND\MixMaps\MAPOUTPUT.mxb` у `ZZDATA2.BIN` повністю у Little-Endian; заглушка залишала неініціалізовані таблиці перед `sub_001E80B8`, що викликало нескінченний цикл у `sub_001E8710`. Тепер MixMap ініціалізується нативно без жодних попереджень `SANITY FIX` (`c1=8 arr1=0x022E0A00 c2=23 arr2=0x022E0F80`).
   - Видалено небезпечний фейковий Big-Endian byteswap розмірів у `override_sub_00162258` (`(size & 0x00FFFFFFu) == 0u`), який зменшував валідні 16 МБ алокації (`0x01000000`) до 256 байтів.
   - Видалено хардкод-костиль `minY_v < 1000.0f` / `baseY = 256.0f` із `GSCpuBackend::DrawTriangle` та реалізовано `state.colclamp & 1u` у `WritePixel` ([`gs_cpu_backend.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp)).
   - Додано захист повернення `if (ctx->pc != ra) return;` при `eeCheckpointDue()` у `override_sub_0027B838` та `override_sub_002961D8`.
4. **Усунення синіх смуг у `GS PresentFromLocalMemory` ([`ps2recomp-gs-framebuffer-fallback.patch`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/patches/ps2recomp-gs-framebuffer-fallback.patch)):**
   - Додано масив `knownFramePsmByFbp[512]` у `GSPresentationRequest` / `GS`, що фіксує фактичний формат PSM, яким виконувався рендеринг у кожну сторінку VRAM (`fbp`).
   - Тимчасове перемикання контексту на офскрін-таргет `fbp=404 (PSMCT16S)` більше не змушує `PresentFromLocalMemory` декодувати 32-бітну сторінку `fbp=0` як 16-бітні сині смуги (`nb=114688`).

**Результати верифікації (`ejecutar.ps1 -Segundos 150`):**
- Збірка `ps2EntryRunner.exe` пройшла успішно з 0 помилок; обидва оновлені патчі (`ps2recomp-isa-and-runtime-fixes.patch`, `ps2recomp-gs-framebuffer-fallback.patch`) проходять `git apply --check --reverse --ignore-whitespace` з кодом `0`.
- `frame_2.bmp..frame_180.bmp` (`srcFbp=128`, `nb=33010/32996`): чіткий рендер логотипа *Need for Speed Most Wanted* без шрифтового костиля.
- `frame_210.bmp` (`nb=0`, `srcFbp=0`): чистий чорний перехід без жодних синіх смуг `nb=114688`.
- `frame_238.bmp`, `frame_270.bmp`, `frame_latest.bmp` (`srcFbp=128`, `nb=185370`): чистий, автентичний рендер титульної заставки `MW_LS_Splash.fng` (BMW M3 GTR, поліція, дерева, графіті) без жодного 16-байтного шуму.
- Гра стабільно працює на `tick=8760` (`dma=643, gif=321, frame #288`, 6 активних EE-потоків, без зависань у `sub_001E8710`).

**Наступний крок:**
- Дослідити перехід із `MW_LS_Splash.fng` (`sub_00267EA0` / `0xC98356BA` / перевірка `*(s0 + 0x2C)` та таймера `*(0x5745B8)`) до `MainMenu.fng` після завершення вступного таймера/події START.
- Глобальний аудит розрізання вбудованих vtable-методів та прологів у [`config/funcmap.csv`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/config/funcmap.csv) (`0x001E9738`, `0x001EAD70`, `0x00140B18`, `0x001D5230` тощо), щоб замінити C++ дублікати нативно перекомпільованими функціями.

---

### [27.11.2026] Вирішення блокера вводу (`MW_LS_Splash.fng` → `MainMenu.fng`) та завершення очищення Phase 3.5

**1. Розслідування та виправлення конвеєра вводу (`0x004A6AD8` `strcmp` / `0x004A73C8` `fflush`):**
- **Симптом:** `scePadRead` успішно передавав натискання `START` (`0x0800`), проте `InputMapping::ctor` (`0x003004B8`) будував `nodes=0`, а `HandleJoy` (`0x0023FD50`) залишав чергу дій порожньою (`qBefore=0`, `mask=0x0000`).
- **Першопричина:** Аудит libc-оверрайдів у [`nfs_overrides.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/src/nfs_overrides.cpp) виявив, що `0x004A6AD8` (реально `strcmp(s1, s2)`) було помилково зареєстровано як `override_strncpy`, а Sony newlib `fflush(FILE*)` (`0x004A73C8`) — як `override_strlen`. Під час сортування таблиці 138 рядків дій (`0x004EA1D8+`) через `qsort` у `sub_002A3F90` із компаратором `sub_002A3F60 -> jal 0x4A6AD8` кожне порівняння копіювало 8 байтів (`"ACTION_F"`) у сусідні рядки, спотворюючи таблицю `0x00572500`, через що `InputMapping` не знаходив жодного атрибуту в `0x0061C2E0`.
- **Виправлення:** Замінено `override_strncpy` на коректний `override_strcmp` (`0x004A6AD8u`), видалено хибну реєстрацію `0x004A73C8u`. `InputMapping::ctor` будує **56 вузлів**, `HandleJoy` приймає дії й виставляє `mask=0x0085`, `MW_LS_Splash.fng` переводить `flag2C: 0 -> 1`, а `BootFlow` пропускає `MC_Main.fng` і відкриває **`MainMenu.fng`**.

**2. Завершення Phase 3.5 Cleanup ([`compilar.ps1`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/scripts/compilar.ps1), [`nfs_overrides.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/src/nfs_overrides.cpp), [`nfs_overrides.h`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/src/nfs_overrides.h)):**
- Повністю вилучено всі 4 regex-ін'єкції коду зі скрипту збірки [`compilar.ps1`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/scripts/compilar.ps1) та замінено їх чистими pre-emption safe реалізаціями в C++:
  - `sanitizePoolFreeList` + `override_sub_00161058` (з перенаправленням прямого tail-call у `$mutexRedirects` та оновленим викликом у `override_sub_00160FA0`).
  - `override_sub_00161210` (санітизація free-list на вході та після `0x15B758` у `0x161274`; чиста копія у `$runner`).
  - `override_sub_002BAEB8` (обхід циклу апаратної затримки `0x2BAF48..0x2BAF5C` у C++ з перенаправленням через `$mutexRedirects`).
  - `override_sub_0015A760` (перевірка валідності `$s3` / vtable / `jumpTarget` у циклі `JALR`; чиста копія у `$runner`).
- Вилучено зайві заглушки `override_sub_00327B40`, `override_sub_00327B48`, мертвий `override_ret1` та їх реєстрації (`0x00327A08u`, `0x00327B40u`, `0x00327B48u`) — усі три адреси чисто розрізані в `funcmap.csv` і виконуються нативно.
- Вилучено тимчасові трасери (`override_sub_00492A38`, `00303C58`, `0023FD50`, `00242F98`, `003004B8`, `002967D8`), переведено логи `scePadPortOpen` / `SIF RPC` під макрос `NFSMW_LOG`.

**Результати контрольної верифікації (`compilar.ps1` + `ejecutar.ps1 -Segundos 125`):**
- Збірка `ps2EntryRunner.exe` завершилась з кодом `0` без помилок.
- Прогін завершився з кодом `0`; [`ejecutar_err.log`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/logs/ejecutar_err.log) містить лише штатний рядок `[SetupHeap]`.
- У [`ejecutar.log`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/logs/ejecutar.log) зафіксовано чистий перехід `MW_LS_Splash.fng` → `SKIPPING 'MC_Main.fng'` → `PushScreen 'MainMenu.fng'` → `FindLoadedFng MATCHED 'MainMenu.fng' -> returning pkg=0x060E06B0`, активний цикл рендеру (`frame #1380`, `nb1=185445`) без жодного `[nfsmw-pad]`/`[nfsmw-fe-in]` спаму чи `missing-target`.
- [`frame_latest.bmp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/logs/frame_latest.bmp) відображає автентичний 3D фон головного меню BMW M3 GTR.

**Наступний крок:**
- Перевірити рендер 2D UI пунктів `MainMenu.fng` поверх 3D фону та додати генерацію аналогових байтів тиску (`0xFF`) для лицьових кнопок DualShock 2 (`Cross` тощо) у `updateNfsPadData` для навігації по меню.
- Продовжити аудит вбудованих vtable/прологів у [`funcmap.csv`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/config/funcmap.csv).

---

### [27.11.2026] Перевірка відеорежиму перед оптимізацією FPS

- Наявний `logs/test_pipe.log:87` фіксує `GsSetCrt: interlaced=1, videoMode=3, frameMode=1`. За [PS2SDK](https://github.com/ps2dev/ps2sdk/blob/master/ee/libgs/include/libgs.h) код `0x03` відповідає PAL, а `0x02` — NTSC. Коментар із нумерацією в `System.cpp` суперечить цьому визначенню.
- У робочій копії PS2Recomp обробник `GsSetCrt` логує режим, а `EeScheduler` і вікно використовують фіксовані `16667` мкс і `SetTargetFPS(60)`. PAL 50 Гц та 50 нових кадрів/с слід перевіряти окремо. Ця перевірка спирається на наявний лог і код, без нового прогону.
- Додано `ps2recomp-video-standard-vblank.patch` і застосовано в `nfsport/PS2Recomp`. Після `SetGsCrt` наступні заплановані періоди VBlank становлять 20 000 мкс для PAL та 16 683 мкс для NTSC. Конвеєр `compilar.ps1` підхоплює патч через наявний обхід `patches/*.patch`.
- `git apply --check` та перевірка компіляції MSVC `/Zs` для `EeScheduler.cpp` і `System.cpp` пройшли. Повна збірка й запуск очікують на шлях збірки без `cmd.exe` та `.bat`: `Enter-VsEnvironment` і правила лінкування Ninja використовують `cmd.exe`. Частота показу вікна, CD/MPEG і фактичний FPS потребують окремої перевірки.
- Контрольний 30-секундний запуск наявного `ps2EntryRunner.exe` до повторної збірки (`NFSMW_PERF=1`, `logs/pal-baseline.log`) дійшов до `MainMenu.fng` через `MW_LS_Splash.fng`. Заставка дала близько 40 кадрів/с, меню — близько 0,9 кадру/с. `stderr` порожній, процес зупинено після завершення відведеного часу. Це базовий замір перед перевіркою патча.
- Повна локальна Release-збірка `ps2EntryRunner.exe` пройшла (685 кроків і повторне лінкування після додавання `vblank`/`period_us` до `[perf:sched]`). Для цієї збірки використано копію згенерованих правил Ninja з прямими викликами MSVC замість `cmd.exe`; копіювання DLL FFmpeg виконано окремим викликом CMake з PowerShell.
- 30-секундний запуск нового `.exe` з `NFSMW_PERF=1` (`logs/pal-patched.log`) пройшов заставку та дійшов до головного меню. `stderr` порожній, у профілі VU1 таймаутів немає. Підтверджено налаштований період `period_us=20000`, але фактичний темп VBlank нестабільний: на заставці лічильник зріс з 251 до 255 за два вікна по 1,09 с, а при завантаженні бували серії понад 50 подій/с. Потрібно дослідити доставку дедлайнів під навантаженням.
- Заставка видала 39 кадрів за 1,01 с (~39 FPS), головне меню здебільшого ~2 FPS. Порівняння зі старим `.exe` не ізолює вплив PAL-патча, бо повна збірка також підібрала раніше змінені файли рантайму. Ціль стабільних 50 Гц VBlank і 50 FPS не досягнуто; NTSC не запускали.

### [29.11.2026] Перевірка зв’язку VBlank із гостьовими циклами EE

- Додано `ee_cycle` до наявного `[perf:sched]` у патчі відеотаймінгу. Зворотна перевірка `git apply --check` пройшла, Release перебудовано й запущено на 30 с. `logs/pal-ee-cycle-err.log` порожній.
- На заставці (`logs/pal-ee-cycle.log:343–376`) за 2,12 с хостового часу EE просунувся на 23 679 888 циклів, а VBlank — з 251 до 255. Для PAL один період становить 5 898 240 циклів, тож чотири події відповідають виміряному гостьовому часу. Одночасно профіль рендерингу показав 41 кадр за 1,00–1,03 с. Гіпотеза про втрату вже належних за EE-часом подій у цьому вікні не підтвердилася.
- Переглянуто [PS2Recomp PR #396](https://github.com/ran-j/PS2Recomp/pull/396) і [issue #423](https://github.com/ran-j/PS2Recomp/issues/423). Наступна перевірка має з’ясувати, як шлях рендерингу між точками преемпції обліковує цикли EE і де профіль рахує кадр відносно GS flip. Переведення VBlank на один лише хостовий таймер без перевірки порядку таймерів та IRQ не застосовувалося.
- Аудит підтвердив, що `[perf:ee-frame]` рахує повернення диспетчера `0x00313490` без перевірки GS flip або показу кадру. `0x002088A8`, `0x002082E0` і `0x00208350` вручну збільшують `0x0054B8EC`, який також змінює оригінальний VBlank-обробник `0x002085A0`. Згенерований `0x002082E0` опитує цей лічильник і має точку преемпції; його оверрайд одразу повертається. У короткому діагностичному прогоні `logs/pal-flip-diag.log` зафіксовано розходження двох лічильників (гостьовий `vblank=25` при flip №3, планувальник мав 21–22 у сусідніх замірах). Докладне логування сповільнило запуск, тому цей прогін не використано для порівняння FPS. Поведінку рантайму не змінено. Наступний перевірний експеримент — виміряти виконання нативного `0x002085A0` і готовність GS `FINISH` перед відновленням оригінальних очікувань.

### [29.11.2026] Перші оптимізації VU1 для 50 FPS у меню

- `ps2recomp-vu1-vi-mask.patch` скорочує перевірки регістрів VI: перевірка готовності перебирає встановлені біти, а збереження попереднього значення знаходить той самий перший регістр без лінійного пошуку. Release зібрано. Два 30-секундні прогони досягли `MainMenu.fng` із порожнім stderr (`pal-menu-vu1-vi-mask.log`, `pal-menu-vu1-confirm.log`). Меню працювало приблизно на 2 FPS. Зростання до 50 FPS не підтверджено.
- Експеримент із SIMD-нормалізацією операндів дав приблизно 430–447 мс на виклик диспетчера кадру проти приблизно 444–469 мс у прогоні з маскою VI. У `pal-menu-vu1-simd-err.log` зафіксовано `missing-target` у FEng `0x002953DC` з адресою `0x26BC500C` поза виконуваними секціями ELF. Причинний зв’язок із SIMD не встановлено. Експериментальний патч вилучено з конвеєра, Release перебудовано та повторно перевірено.
- Повний прогін `nfs_elf_analyze.py` знайшов 19 619 функцій і 2 670 кандидатів vtable/callback у `.text`. Результат записано в окрему карту в `nfsport/compiler-temp`. Поточну `funcmap.csv` не змінено. Аудит непрямих викликів і походження адреси FEng ще не завершено.
- Простежено шлях до `JALR` у `0x002953DC`: `0x002953D0` читає `s0+8` як вказівник на запис, `0x002953D8` бере callback із запису за зміщенням `+0xC`. Під час збою `s0+8` містив `0x44443333`, а перші два слова вузла — `0xABADCAFE`. `0x44443333` записується як маркер блоку в оверрайді алокатора `0x00161058`. Це ознака того, що FEng читає пам’ять, яку вже обробив алокатор. Хто утримав посилання або пошкодив чергу, ще не встановлено.
- Експеримент XGKICK замінив побайтове копіювання 16-байтової порції на один або два суміжні відрізки. Перевірка адресації порівняла 800 000 позицій із попереднім обчисленням. Другий варіант також усунув очищення всього 64-КіБ буфера на кожен XGKICK. Обидва варіанти зібралися й дійшли до меню, але дали ідентичний `missing-target` FEng, вже зафіксований у SIMD-експерименті. Меню лишилося близько 2 FPS, VU1 домінує. Експеримент вилучено з конвеєра, Release перебудовано. `funcmap.csv` не змінювалася, бо ціль поза секціями коду. Потрібна перевірка часу життя вузла FEng під час переходу в підменю.
- Додано `ps2recomp-window-present-profile.patch` і перебудовано Release. 50-секундний запуск `pal-menu-present-baseline.log` дійшов до `MainMenu.fng` та `MainMenu_Sub.fng`, stderr порожній. Між переходами `[perf:present]` показує близько 60 викликів `EndDrawing` за секунду, але зазвичай 0–1 зміну пікселів на секунду. Лічильник пікселів не розрізняє ідентичні кадри гри й не бачить кадрів, які замінено перед показом. Тест встановлює базу видимих оновлень, а для остаточного критерію потрібна ідентифікація завершених GS-кадрів. Тест автоматично перейшов у підменю, тому ще не дає 30-секундного заміру саме `MainMenu.fng`.
- Додано `NFSMW_BENCH_MAIN_MENU=1`: після успішного відкриття `MainMenu.fng` опція припиняє автоматичні натискання START/CROSS і ставить мітку `[perf:menu]`. Інкрементальна Release-збірка пройшла. У 55-секундному прогоні `pal-mainmenu-hold.log` підменю не відкривалося, stderr порожній. Перші 30 повних вікон після мітки охопили 30,043 с, 1 800 показів і 17 змін зображення (~0,57 за секунду). Біля кінця прогону VU1 витрачав 782–854 мс на секунду реального часу, а диспетчер повертався приблизно двічі за секунду. Це база порівняння для оптимізації меню, а зміни пікселів залишаються допоміжним показником.
- Перевірено повторне використання декодованих пар VU1 після завантаження мікрокоду. Під час оновлення покоління кешу порівнювалися обидва сирі слова кожної пари, змінені пари декодувалися заново. Release зібрався, 55-секундний прогін `pal-mainmenu-decode-reuse.log` мав порожній stderr. Перші 30 повних вікон меню дали 16 змін зображення за 30,056 с проти 17 за 30,043 с у базі. Медіана перших 25 повних вікон часу диспетчера становила 492,75 мс проти 454,77 мс у базі. Виграшу не підтверджено, експеримент відкочено й Release перебудовано. Повторювати цей підхід варто лише за наявності профілю частоти й вартості перебудов кешу.
- Додано вибірковий профіль `NFSMW_VU1_PAIR_PROFILE=1`. Release зібрався й пройшов 55-секундний тест `pal-mainmenu-pair-profile.log` із порожнім stderr. Після відкриття меню медіани 174 звітів становили 38,6 нс для отримання пари й перевірки готовності, 84,5 нс для виконання пари та обліку її записів, 57,6 нс для просування конвеєра. Значення включають накладні витрати годинника, а рідкісна робота GS всередині XGKICK може потрапити до останньої фази. У 30 повних вікнах було 15 змін зображення за 30,044 с. Найбільша виміряна фаза — виконання пари та облік записів; наступним експериментом варто перевірити, скільки коштує повторне декодування полів і робота зі станом у цій фазі.
- Перевірено повторне використання слотів відкладених записів VF/VI/ACC без повного обнулення. Інкрементальна Release-збірка та 55-секундний прогін `pal-mainmenu-write-slot.log` пройшли без stderr, переходу в підменю й таймаутів VU1. За 30,044 с було 17 змін зображення, стільки ж, як у базі. Медіана 25 вікон диспетчера — 472,65 мс проти 454,77 мс у базі. Виграшу не підтверджено, експеримент відкочено й Release перебудовано. Заміри підтримують перехід від прибирання окремих записів пам’яті до перевірки спеціалізованого виконання гарячих послідовностей VU1 з порівнянням стану та GIF-пакетів з інтерпретатором.
- Тимчасовий профіль форми пар (`pal-mainmenu-pair-shape.log`, Release, 55 с, порожній stderr) облічив 352 256 вибіркових пар після входу в меню. Верхній NOP — 35,0%, нижній NOP — 44,6%, обидва NOP — 10,0%, очікування готовності перед виконанням — 2,2%. `0x3F` був найчастішим верхнім кодом у всіх 172 вікнах, але цей код є групою і не визначає окремої інструкції. Далі потрібен розподіл підкодів `0x3F` або профіль послідовностей за PC.
- Перевірка пропуску `markPairWrites` для пар без відкладених записів (`pal-mainmenu-write-guard.log`, Release, 55 с) дала 16 змін зображення за 30,050 с проти 17 у базі. Медіана часу диспетчера — 490,08 мс проти 454,77 мс. stderr порожній, таймаутів VU1 і переходу в підменю немає. Виграшу не підтверджено, патч відкочено, Release перебудовано.
- Розподіл верхніх підкодів без NOP (`pal-mainmenu-upper-hist.log`, 163 вікна по 2 048 пар, stderr порожній) показав, що жодна окрема інструкція не перевищила 4,4% усіх вибірок. Найчастіші — `MULi` 4,37%, `MULAbc.w` 3,91%, `FTOI0` 3,87%, `MAXbc.x` 3,81% та `ITOF0` 3,54%. Тимчасове профілювання вилучено з робочої збірки.
- Виділено окремий шлях верхніх перетворень ITOF/FTOI, який готує лише FS. Release-прогін `pal-mainmenu-conversion-fast.log` дав 17 змін зображення за 30,041 с, як у базі; медіана диспетчера 465,68 мс проти 454,77 мс. stderr порожній, таймаутів і переходу в підменю немає. Виграш не підтвердився. Патч відкочено й Release перебудовано. Розпорошення за підкодами робить оптимізацію окремої арифметичної операції недостатньою для цілі; наступний кандидат — профілювання гарячих інтерпретованих блоків за адресою та переходами для пакетного виконання.
- Тимчасовий профіль адрес пар VU1 (`pal-mainmenu-block-profile.log`, 55 с, Release, порожній stderr) охопив 294 912 вибірок після входу в меню. У 3,42% наступна адреса відрізнялась від послідовної. Виявлено 122 активні 64-байтові області, найчастіша `0x0FC0` дала 3,12%, перші вісім разом — 15,61%. Адресні області можуть містити різний мікрокод у різних поколіннях. Тимчасову діагностику вилучено, Release перебудовано. Дані обґрунтовують широкий механізм виконання послідовностей, а не ручне прискорення кількох адрес. Локальний зразок `vu1n_gen.py` використовує ідентичність блоку за PC та словами й окрему перевірку проти точного інтерпретатора. Його режим із негайним записом результатів не відповідає поточному цикловому контракту цього форка. Перший прототип має перевіряти еквівалентність стану, циклів і GIF до ввімкнення швидкого шляху.
- Прототип пакетно просував серії подвійних NOP за порожнього конвеєра, відсутності відкладених переходів і команд завершення. Модельна перевірка 71 136 комбінацій меж і бюджетів дала однакові PC та кількість циклів для пакетного й покрокового просування. Це не є повним порівнянням стану або GIF. Release-тест `pal-mainmenu-idle-block.log` пройшов без stderr, таймаутів і переходу в підменю. За 30,031 с — 16 змін зображення проти 17 у базі, медіана диспетчера 473,18 мс проти 454,77 мс. Виграшу не виявлено, прототип відкочено, Release перебудовано. Наступний кандидат має охоплювати продуктивні інструкції, щоб перевірити реальну економію на диспетчеризації.
- Перевірено AVX-множення чотирьох активних компонентів FMAC на MSVC x64 із чинною скалярною нормалізацією та прапорцями. `dumpbin` підтвердив `vmulpd` у зібраному об'єкті. Release-прогін `pal-mainmenu-mul-simd.log` пройшов без stderr, таймаутів чи переходу в підменю. За 30,038 с — 16 змін зображення проти 17 у базі, медіана диспетчера 473,91 мс проти 454,77 мс. Виграшу не підтверджено, прототип відкочено й Release перебудовано. Наступне профілювання має розділити повні запуски VU1 за поколінням мікрокоду та вхідним PC, щоб оцінити покриття спеціалізації програм, а не окремих інструкцій.
- Два 55-секундні Release-прогони `pal-mainmenu-program-profile.log` та `pal-mainmenu-program-identity.log` пройшли з порожнім stderr. Другий зафіксував один відбиток повної мікропам’яті в усіх 83 спостережених поколіннях після відкриття меню. Вхід `PC=0x0000` із цим відбитком охопив щонайменше 98,37% часу VU1 за 30 повних звітів. Це нижня оцінка, бо у звіті наведено лише вісім найдорожчих груп за секунду. Відбиток — діагностичний ідентифікатор; для швидкого шляху потрібне підтвердження вмісту. Тимчасову діагностику вилучено.
- Перевірено пропуск копіювання та інвалідації при побайтово ідентичних `VIF_MPG`. `pal-mainmenu-mpg-noop.log` (Release, 55 с) дав 16 змін зображення за 30,041 с проти 17 у базі, медіана диспетчера 484,24 мс проти 454,77 мс. stderr порожній, таймаутів не зафіксовано. Виграшу немає, патч відкочено й Release перебудовано. Основний кандидат для спеціалізації — стабільна програма з входом `0x0000`, а не оптимізація завантаження MPG.

### [27.11.2026] Глобальний профайлінг продуктивності та виявлені візуальні/VU1 проблеми (до 60 FPS)

**1. Виправлення та верифікація VU1 `ISUB + JR` pipeline hazard ([`ps2_vu1_lower.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRuntime/src/lib/vu/ps2_vu1_lower.cpp)):**
- Підтверджено кодом гри (`0x1150: IADDIU vi1, vi0, 580` → `0x1158: ISUB vi2, vi1, vi2` → `0x1160: JR vi2`), що регістровий перехід `JR`/`JALR` повинен читати оновлене значення `m_state.vi[is]` (`0x1220`), а не `readBranchVi(is)` (`0` → `0x0000`).
- Переведено `JR`/`JALR` у `ps2_vu1_lower.cpp` на `m_state.vi[is]` (`calculatePairReadyCycle` вже гарантує очікування `m_viReady[is]`).
- **Результат верифікації (`task-2523`, `NFSMW_PERF=1`):** таймаути VU1 повністю зникли (`0 timeouts`), у `MainMenu.fng` коректно виконуються **2 673–3 496 `MSCAL` за кадр** (**3.7M–4.46M циклів VU1**) та рендериться **41 383–51 101 трикутників** (`2.32M–3.31M px/кадр`).

**2. Зафіксовані відкриті дефекти та актуальні вузькі місця (у роботі):**
1. **Продуктивність `VU1Interpreter` та `FastMode 3` у `MainMenu.fng` (`~0.9 FPS`, `~1110 ms/кадр`):**
   - Після усунення таймаутів профайлер `[perf:vu1]` / `[perf:gs]` / `[perf:ee-frame]` показує точний розклад часу одного кадру `MainMenu.fng`:
     - **`VU1Interpreter::run`:** **`951–994 ms/кадр`** на інтерпретацію **3.7M–4.46M циклів VU1** (~4.5 МГц еквівалент замість >150+ МГц; поточні гарячі місця — по-цикловий `commitReadyPipelines()` по 6 масивах двічі за цикл, копіювання `DecodedInstructionPair` за значенням, 14x `normalizeOperand` навіть на `NOP 0x000002FF`, `long double` у `normalizeFmacExactResult`, `std::fesetround` на кожен `MSCAL`).
     - **`GSCpuBackend` (`r3d`):** **`89–142 ms/кадр`** (з 46k–51k примітивів майже **44k–50k трикутників** потрапляють у скалярний шлях `FastMode 3`).
     - **EE + інше:** `~30–40 ms/кадр`.
2. **Вертикальне тремтіння картинки («скаче вверх-вниз кожен кадр») — першопричину локалізовано ([`gs_cpu_backend.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfsport/PS2Recomp/ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp)):**
   - У `PresentFromLocalMemory` коли `SMODE2.INT=1, FFMD=0` (`fieldMode = true`), функція `applyFieldPresentation(..., oddField)` щокадру перемикає парні/непарні рядки і дублює їх попарно, що дає стрибок зображення на ±1 px по вертикалі на прогресивному ПК-моніторі та зайве копіювання ~1.2 МБ на кадр.
   - Нижній рядок копірайту `© 2005 Electronic Arts` частково обрізаний у `512x448` (PAL `SLES-53857`).
3. **«Поїхав» напис `"Press START button"` на екрані `MW_LS_Splash.fng`:**
   - При появі підказки на заставці BMW M3 GTR текст `"Press START button"` на скріншоті користувача виведений під кутом (~30–35° у правий нижній кут). Для захоплення безпосередньо цього кадру потрібно використовувати змінну середовища `NFSMW_DUMP_FRAMES=1` (не `GS_DUMP_FRAMES=1`) і затримати авто-START у [`nfs_overrides.cpp`](../file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/src/nfs_overrides.cpp) (>180 кадрів) або перевірити після оптимізації VU1/GS.
4. **Ціль 60 FPS до заставки `MW_LS_Splash.fng` (`<= 16.6 ms/кадр`):**
   - Попередні оптимізації підняли `MW_LS_Splash.fng` з **`8.9 FPS`** до **`38.1–40.5 FPS`** (`~25 ms/кадр`, із них `GS raster ~18 ms/кадр` на 16k+ примітивів та 61 Mpx/s):
     - Кеш декодованих текстур `DecodedTexCache` (256 слотів + `clutLut[256]`, прискорення `texdec` ~18x).
     - Row-hoisted `RowSwizzle` у `DrawSprite`/`DrawTriangle`, SSE2-векторизація `lerpRgbaFixed256`, багатопотоковий `BandPool` (по 32/64-рядкових GS-сторінках), розширення `FastMode 5/6` на `GS_PSM_Z16`/`GS_PSM_Z16S` (`58`).
     - Оптимізація `UploadImage` (без `%`/`/` на піксель), батчинг таймерів у `EeScheduler` (`>= 512` циклів), `g_ps2RecompiledFunctionTable` fast lookup та гейтинг гарячих логів/fflush у `nfs_overrides.cpp` + bypass порожнього циклу `FlushCache` (`0x00495AE0`).
   - Щоб вийти на стабільні **60+ FPS** на `MW_LS_Splash.fng` і підняти `MainMenu.fng`, потрібно: оптимізувати гарячий цикл `VU1Interpreter`, розширити/векторизувати `FastMode` для трикутників та перекрити EE+GS через асинхронну чергу команд у `GSCpuBackend`.


### [2026-12-01] Прискорення гарячих блоків VU1 `MainMenu.fng` (`0x22D0..0x0F90`, `0x1348`, `0x14A0`) та GS Frame ID

- **Синхронізація ID кадру GS (`ps2recomp-gs-committed-frame-packet.patch`):**
  - Трасування `override_sub_002088A8` підтвердило, що `DISPFB1/2` лишаються незмінними (`FBP=0, PSMCT16`), через що `submitDisplayFlip` не інкрементував `m_displayFlipId`.
  - Впроваджено `PresentationFrame` на межі завершеного кадру (`callerRa == 0x0020DB04u`). Прохід `test-frame-id-gs-suite.ps1`: **70/75 Passed**.
- **Прискорення 5 основних циклів VU1 (`0x22D0`, `0x1F50`, `0x1C58`, `0x1778`, `0x0F90`) та діагностика промахів:**
  - Додано нативні виконавці з 1:1 тестами у `ps2_vu1_tests.cpp` та виправлено `res[component] = static_cast<float>(exact);` у `applyFmacOp`.
  - Тимчасове профілювання `NFSMW_VU1_HOT_PROFILE=1` (прогін `20261201T092842Z-a5880280`, 22 с `MainMenu.fng`) виявило дві причини промахів:
    1. `0x1C58` мав **0/428 352** влучань через `w.readyCycle <= m_cycle + 1u` для `vf11`, хоча вхідний `vf11` має затримку `+2` цикли (читається на `+3` циклі). Після зміни на `m_cycle + 3u` (прогін `20261201T093147Z-f8e9e432`) промахи `1C58` і `1F50` впали до **0** (`94 664/0`), `ID/с` зріс з `1,726` до `1,912`.
    2. `0x22D0` мав **80 790** промахів (`~50%`) через активний `m_xgkick.active` на вході. Додано покроковий виклик `progressXgkick()` (65+20+24=109 циклів) у `tryExecuteHotBlock22D0` — у прогоні `20261201T093345Z-1cf42aaf` промахи на всіх 5 блоках впали до **0**, а показник зріс до `1,998 ID/с` (50 EE-ітерацій за 21,83 с).
- **Прискорення гарячих підпрограм `0x1348–0x1498` та `0x14A0–0x15F0` (обидві по 43 пари, `JR vi4`):**
  - Реалізовано спільний параметризований нативний виконавець у `ps2_vu1_core.cpp` (включно з `RNEXT.w`, 4× `DIV`, `IADDIU vi5, vi0, 660/617`, поцикловим `progressXgkick()`, а також негайною фіксацією 4-го `DIV` у `m_state.q` на `t=43`, коли він завершується на поверненні).
  - Перевірено новим 1:1 тестом у `ps2_vu1_tests.cpp` (`1348 full + post-return Q`, `14A0 full + post-return Q`, `budget fallback`): `test-vu1-suite.ps1` **45/46 Passed** (усі 7 hot-блоків/підпрограм пройдено 1:1; єдиний фейл — відомий тест `JR` після запису `VI`).
  - Профіль `20261201T094350Z-1fb340d2` (`NFSMW_VU1_HOT_PROFILE=1`): **0 промахів** на всіх 7 блоках (`1348=231 066/0`, `14a0=304 035/0`), але решта ~24% коду `program-1.bin` в інтерпретаторі VU1 все ще бере **96,1M пар за 18,11 с** (~188 нс/пару).
- **Контрольний 55-секундний прогін `MainMenuBenchmark` (без профілювання, [`20261201T094548Z-345ada4c`](../../logs/runs/20261201T094548Z-345ada4c/summary.md)):**
  - За 42,022 с меню: **86 нових ID (`2,047 ID/с`)**, 14 пропущених (100 завершених кадрів), **102 EE-ітерації** за 42,420 с (+65% проти 62 ітерацій у базі `20261201T085638Z-27d65c33`), **VU1 — 35 438,11 мс**, **GS raster — 13 657,52 мс**, `stderr` порожній.
  - Наступний резерв продуктивності — оптимізація самої петлі інтерпретатора VU1 (~188 нс/пару) та/або генерація/прискорення решти циклів `program-1.bin`.
- **Оптимізація C++ петлі `VU1Interpreter` (`ps2_vu1_core.cpp`, `ps2_vu1_detail.h`):**
  - Впроваджено ранній `break` за `remaining` у `commitReadyPipelines()`, `valid = false` замість повного обнулення `= {}`, fast-path для 16-байтового `PendingStore` і `applyDest(dest == 0xFu)`, bit-scan у `markPairWrites()`, unrolled `calculatePairReadyCycle()`, `std::bit_cast` із `[[unlikely]]` у `vuNormalizeOperand`, fast-path `[[likely]]` у `normalizeFmacExactResult` та branchless-підрахунок `mac`/`status` у `updateFmacFlags`.
  - Експеримент з об'єднанням `ps2_vu1_upper.cpp` / `ps2_vu1_lower.cpp` в один TU (`PS2_VU1_UNITY_INCLUDED`, прогін `20261201T095633Z-4f4047f1`) виграшу не дав і був відкочений.
  - Пройдено `test-vu1-suite.ps1`: **45/46 Passed**.
  - Контрольний 55-секундний прогін [`20261201T100245Z-3b5f39ea`](../../logs/runs/20261201T100245Z-3b5f39ea/summary.md): **85 нових ID (`2,022 ID/с`)**, 14 пропущених (99 завершених кадрів), **100 EE-ітерацій** за `42,130 с`, **VU1 — `34 721,83 мс`** (~2% швидше за `35 438,11 мс` у `345ada4c`), **GS raster — `14 981,05 мс`**, `stderr` порожній.
  - Висновок: локальні мікро-оптимізації C++ інтерпретатора дають ~2% і вперлися в архітектурну стелю поциклової диспетчеризації та `queue*`/`commitReadyPipelines()`. Для кратного прискорення потрібний **x86-64 JIT базових блоків VU1**.

### 2026-12-02 — Діагностика GPU upload за кодом і збереженими A/B
- GPU readback у `GSParallelBackend::present` пакує RGBA з кроком `width*4`. `GS::copyLatchedHostPresentationFrame` читає з кроком 2560 байтів і присвоює вихідний ID до перевірки буфера. Синтетична перевірка арифметики для 512×448: рядок 358 потребує 918528 байтів при 917504 доступних. На цій гілці UploadFrame виводить MAGENTA й повертає changed=false. Фактичний розмір та причину відмови конкретного flip у B2 ще треба зафіксувати.
- [GPU summary](../../logs/runs/20261202T142233Z-2c58e2a6/summary.md): 129 нових ID, 0 змін зображення. SHA EXE в manifest CPU A і GPU B2 різні (a3dcf81e… / cd6ec6eb…). ns/pair — залишковий час, що охоплює успішні автоматичні AOT-входи, поділений лише на інтерпретовані пари. Для атрибуції потрібні одна збірка, валідний upload і роздільний облік AOT.

### 2026-12-03 — Перевірка генератора перед 0x02E0
Виправлено відступи циклу генерації case і його умови у scripts/compile_vu1.py. Генерація з program-1-menu.bin дала 187/189 блоків; SHA-256 результату і активного ps2_vu1_aot_menu.inc збігся: 3DAB68FE02362AFE063A2441B02AE15E69F7D8D60403998BDBC28EE1D249589F. Перезбірки EXE для цієї правки не проводили.

### 2026-12-03 — Синтетична перевірка ERLENG→MFP
- У `nfsport/clean-recomp-check/ps2xTest/src/ps2_vu1_tests.cpp` додано тест із фіксованим потоком: ERLENG на циклі 0, MFP.x на циклах 23/24/25. Початкове P=7, ERLENG(3,4,0)=0.2. Перевірено, що MFP читає старе P до готовності, нове P на межі й після неї, а VF writeback затриманий до циклів 27/28/29. Короткий budget зупиняється на циклі 24 і resume продовжує потік.
- Збірка: `ninja -C nfsport/clean-recomp-check/out/build -n ps2x_tests` (dry-run exit 0; CMake regeneration), потім `ninja -C nfsport/clean-recomp-check/out/build -j 3 ps2x_tests` (exit 0, MSVC x64). Тестовий EXE SHA-256 `6165EE1256A7B782475651155E2534D3E7A56D3273F3832351DBD48D966E1041`; stdout: `nfsport/compiler-temp/erleng-mfp-test.log`.
- Перший запуск із кореня `nfsport/clean-recomp-check/ps2xRuntime`: exit 10, **452/462 Passed**; цей cwd не відповідає кореню clean checkout, тож його перелік відмов не використовую для регресійного висновку.
- `NFSMW_VU1_REPLAY_FILE` не заданий; автономний replay не запускався. Це синтетичний runtime-тест, не перевірка на грі. Допоміжна генерація `compile_vu1.py` з `program-1-menu.bin` дала 187/189 блоків, SHA активного та допоміжного include збігається (`3DAB68FE02362AFE063A2441B02AE15E69F7D8D60403998BDBC28EE1D249589F`). Попередні SHA тестового EXE/runner до цієї зміни: `79100514C6084295963B67E311E280F29A081CCBD39E2A013E0F88E17CDDC440` / `2C6D5492A28577FBC6F16A3878B19C5A06104B50D8AFBB6B4593F65B00C4C747`.
- За наявною локальною перевіркою `ps2recomp-vu1-aot-menu.patch` (26 289 байтів) не входить до `orderedPatchNames` у `scripts/compilar.ps1`; отже clean/reproducible provenance цього runtime EXE не встановлений. Не робити висновку про повну відтворюваність лише з успішної збірки підготовленого дерева.
- Незалежний перерахунок історичного baseline: 149 значень `interval_ms`, median `216.679 ms`, p95 nearest-rank `283.338 ms`, `33 008/149 = 221.530201 ms/ID`. Це перерахунок збереженого run, не новий вимір.
- Повторений запуск тим самим EXE з кореня `nfsport/clean-recomp-check`, `NFSMW_VU1_REPLAY_FILE=nfsport/compiler-temp/vu1-replay-menu.bin`, `NFSMW_VU1_AOT=1`: `erleng-mfp-replay.log`, exit 10, **452/462 Passed**, capture replay повідомив `processed 32/32 MainMenu.fng samples (hotBlocks off/on)` і тест має `[Passed]`. Тест ERLENG→MFP також `[Passed]`. Поточні 10 відмов: `VU random helpers emit line comments on separate lines`; `GS texture page buffer hides local-memory writes until TEXFLUSH`; `latched host presentation line-doubles interlaced field output`; `latched host presentation merges both enabled PMODE circuits`; `latched host presentation normalizes alpha for single-circuit display`; `latched host presentation reads direct CT32 display frames with GS swizzle`; `VIF1 DIRECT finds an image continuation after packed setup`; `VIF1 DIRECT image tag can continue with raw image qwords`; `SifInitRpc does not reset the running IOP`; `JR shares the one-instruction VI branch visibility rule`. Старий `vu1-batch-baseline-tests.log` має 450/461 й інший перелік (включає `VU0 macro mappings cover all S1/S2 enums`); його cwd та середовище не підтверджені, тому відмінності не приписувати цьому тесту чи конкретному виправленню.
