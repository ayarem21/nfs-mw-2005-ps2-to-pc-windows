# Поточний стан і журнал досліджень

Оновлено **2026-12-21**. Ціль: `SLES-53857`, European Black Edition, штатний темп PAL і правильне зображення. [Матриця можливостей (CAPABILITIES)](CAPABILITIES.md) · [Активні Change Packs](packs/) · [Гіпотези](HYPOTHESES.md).

> **Формат журналу:** сюди додаємо лише короткий підсумок сесії/паку (3–6 рядків + посилання на прогони), а детальні дослідження виносимо в `docs/research/<topic>/`. Історичні [ROADMAP](ROADMAP.md) та [CURRENT_ISSUE](CURRENT_ISSUE.md) замінено на [CAPABILITIES.md](CAPABILITIES.md) + тимчасові Change Packs.

## [2026-12-22] `pack-03` (Subtask 1 & 3 виконано): глобальний аудит `funcmap.csv`, фікс стеку колбеків та перехід `BootFE → InGame`

- **Глобальний аудит `funcmap.csv` і регенерація (`Subtask 1`):** розділено всі злиті функції (`audit_funcmap.py` `0/0`), перегенеровано `generado/` (`20579` функцій) і `callgraph.json` (`21291` вузлів). Помилка `[guest-branch:missing-target]` на `0x003A5C20` повністю зникла (`20261222T082816Z-f36d6a99`, `20261222T084126Z-f945d863`).
- **Колізія стеку колбеків (`ps2_runtime.cpp`):** знайдено першопричину затирання `$ra` на `0x07FFFF30` (watchpoint `20261222T081938Z-d649039b`) — `m_asyncCallbackStackTop = PS2_RAM_SIZE` виділяв стек переривань `sub_0049AE78` поверх стеку головного потоку `Thread 1`. Зарезервовано верхній 1 МіБ (`0x07F00000..0x08000000`) під стек `Thread 1`, а резерв Windows-стеку збільшено до `8 МіБ` (`/STACK:8388608`).
- **Прогрес Quick Race (`20261222T082816Z-f36d6a99`, `20261222T084126Z-f945d863`):** `BootFE` (`sub_00317D10`) завершується і переводить гру у `flowState=5` (`InGame`) без крашів на 45–60 с (`id=1431`, `20.0 мс/показ`). На окремих прогонах (`20261222T083505Z-76f26725`, `FE::Update #690`) виявлено 19-фреймовий цикл `dispatchGuestBranch` (`0xC00000FD`, `Last Guest PC: 0x0020D160`), а також відкритим лишається чорний центр `Loading_Controller.fng` (`Subtask 2`).
- **Зачистка й патчі (`Subtask 3`):** прибрано тимчасові `[nfsmw-bootfe]`-обгортки з `nfs_overrides.cpp`, додано `sub_00162500_0x162500` у `$mutexRedirects` (`compilar.ps1`), експортовано [ps2recomp-pal-window-pacing.patch](../patches/ps2recomp-pal-window-pacing.patch) і [ps2recomp-stack-safety.patch](../patches/ps2recomp-stack-safety.patch).

## [2026-12-21] Еталон плавного запуску без автокнопок (`20261221T165033Z-23a2413f`)

- **Плавний режим 50 FPS PAL підтверджено наживо (`VERIFIED`):** запуск через `ejecutar.ps1 -RecordRun` із `NFSMW_PERF=1` та `SetTargetFPS(50)` (без `FLAG_VSYNC_HINT`, без `NFSMW_BENCH_MAIN_MENU` і без консольного `stdout`-блокування) дав стабільні **`50.0 FPS`** (`frame=19.97 ms/f`, `render=18.39–18.42 ms/f`, `displays=50`, `new=47..50`, `skipped=0..3` у `20261221T165033Z-23a2413f`).
- **Оновлено [jugar.ps1](../scripts/jugar.ps1):** перенесено параметри цього еталонного запуску (`NFSMW_PERF=1`, локальний `TEMP`/`TMP`, перенаправлення `stdout`/`stderr` у файли `logs/jugar_stdout.log` та `logs/jugar_stderr.log`, без автокнопок і `NFSMW_DIAG*`).

## [2026-12-21] `pack-02` (частково): усунення зависань `FEMinList`/`SNDAEMS` та перехід до системного аудиту `pack-03`

- **`builtin_vec_delete` / `sub_00162500` (`nfs_overrides.cpp`):** перехоплено `0x003217A0`/`0x003217A8`/`0x002A98A8`/`0x0038FD08` + редірект `sub_00162500_0x162500`, що повністю прибрало пошкодження пам'яті хіпа та зависання `sub_002A10F0` (`FEMinList::RemHead`) і `Attrib::Collection::GetNode`.
- **`MemoryCard::EndBootSequence` (`0x002471E8`):** виправлено зникнення меню після відкриття `MC_Main.fng` із головного меню.
- **`SNDAEMS_removemodulebank` (`0x004597E0`) і `0x002690A0` (`funcmap.csv`):** прибрано нескінченний цикл `0xFFFFFFB0` на відсутньому звуковому банку та `[guest-branch:missing-target]` на `0x002690A0`; у `20261221T161707Z-af341ca8` гра дійшла до екрана завантаження гонки `CONTROLS` (`50.0 FPS`), але спіткнулась об чергову злиту функцію `0x003A5C20` (`0x003A5C18..0x003A5C30`).
- **Додано [jugar.ps1](../scripts/jugar.ps1):** чистий запуск без автокнопок і діагностики. Відкрито системний [pack-03](packs/pack-03-funcmap-audit-and-loading-render.md) для глобального аудиту `funcmap.csv` та рендеру завантаження.

## [2026-12-21] `pack-01` прийнято та архівовано (`FLAG_VSYNC_HINT`, 50 FPS Splash, чистий MainMenu 41–49 FPS)

- **`FLAG_VSYNC_HINT` (`ps2_runtime.cpp`) + точний гібридний 50 Гц пейсер (`nfs_overrides.cpp`):** прибрано розриви кадрів і нерівномірність сну Windows (`sleep_for + yield`). `Splash` тримає стабільні **`50.0 FPS PAL`** (`19.94 ms/f`, `skipped=0` у `20261221T131828Z-2ff05c25`), у живій грі (`ejecutar.log`) старт `MainMenu.fng` дає **`41–49 FPS` (`20.0–23.8 ms/f`)** без трикутних артефактів; користувач підтвердив плавність наживо.
- **Архівовано:** [pack-01-menu-50fps-and-artifacts.md](packs/archive/pack-01-menu-50fps-and-artifacts.md); відкрито [pack-02-quick-race-boot.md](packs/pack-02-quick-race-boot.md) (`BootFE → InGame`).

## [2026-12-21] `pack-01` (частина 1): усунення трикутних артефактів VU1 JIT і стабільний `gifWorker`

- **Трикутні артефакти в `MainMenu.fng` усунуто (`VERIFIED`):** бісекція (`NFSMW_VU1_JIT=0`, `MIN_PC=0x0400..0x04B8`) виявила відсутній `checkViStall` для `pendingVi` (`ILW`/`ILWR`/`MTIR`) у `ps2_vu1_jit.h`. Після фіксу (`5232777a`, `diag_5_id845.png`, `9ac7f48e`, `diag_5_id966.png`) BMW M3 GTR і фон гаража рендеряться без жодних розтягнутих трикутників.
- **Стабільний асинхронний `gifWorker` (`gs_parallel_backend.cpp`):** додано 16 КБ батч-поріг + `wait_for(1ms)` + `8` індексів потоків Granite (`vkCtx.set_num_thread_indices(8)`), прибрано зависання на `Loading.fng` (підтверджено на 4 послідовних прогонах `80a0e99e`, `9ac7f48e`, `bd4e0933`, `5108c0c7`).
- **Inline `eeCheckpointDue()` (`ps2_runtime.h`):** чекпоїнти на EE знижено в 15 разів (`548k → 36.8k/с`); `MainMenuBenchmark` (`20261221T124954Z-80c18a4a`, `d3db4fc7…`): **`27.117 ID/с`** (`p50=27.0`, `p95=28.988`, `0` skipped ID), але потік `VIF1` (`807–815 мс/с`: `VU1` `556–559 мс/с` + `VIF1` `250 мс/с`) та `waitVif1Idle()` (`338–385 мс/с`) тримають `~36 мс/ф`.
- **Пейсинг `Splash` 50 Гц PAL (`nfs_overrides.cpp`):** у `override_sub_002088A8` (`callerRa == 0x0020DB04u`) додано обмеження `20 мс` PAL — `MW_LS_Splash.fng` знижено з `177–197 FPS` (`skipped=116..135`) до рівних **`50.0 FPS`** (`frame=19.92–19.94 ms/f`, `skipped=0` у `20261221T115022Z-93f83a52`).
- **Поточний чистий темп (`9ac7f48e` / `5108c0c7`):** `~27.5–29.6 FPS` (`frame=33.8–36.2 ms/f`, `0` skipped ID); головні ботлнеки до 50 FPS PAL: `VU1` (`565 мс/с` при `122M` циклів/с) + `VIF1` (`235 мс/с`) + `epRenderStripsLit` (`0x00209470`, `191–215 мс/с` на EE).

## [2026-12-21] Перехід на Living Capabilities + Transient Change Packs

- Створено єдину матрицю зрілості [CAPABILITIES.md](CAPABILITIES.md) із git-якорями доменів та скрипт перевірки [check_docs.py](../scripts/check_docs.py).
- Відкрито перший пакет [pack-01-menu-50fps-and-artifacts.md](packs/pack-01-menu-50fps-and-artifacts.md) (`VU1` трикутні артефакти в `MainMenu.fng` + вихід на 50 FPS PAL).
- Зафіксовано останній базовий прогін `MainMenuBenchmark`: `37.771 ID/с` (`p50=38.0`, `0` skipped ID у `20261215T133409Z-6cfb3e9b`).

## Актуальне резюме

| Частина | Підтверджено | Не підтверджено |
|---|---|---|
| Boot / ресурси / ввід | Збережені прогони доходять до `MainMenu.fng`; `NFSMW_AUTO_LEFT=1` працює без зависань | Повний заїзд, career, save/load і звук |
| GS | GPU-only (`21217718…`) без `wait_idle()` на нормальному кадрі (3-слотовий `ReadbackRing` + `Vulkan::Fence`); `GS autonomous replay` 4/4 межі **Passed** | PAL scanout щодо незалежного PCSX2-еталона (R2.1–R2.2) і перевірка заїзду (R9) |
| VU1 | x86-64 VU1 JIT (`ps2recomp-vu1-jit.patch`, `NFSMW_VU1_JIT=1`) | Головне вузьке місце `MainMenu.fng` (`~70–78%` часу кадру в VU1 + ~95k викликів `gifTransfer/с`) |
| Продуктивність | Splash `flips` зріс з `58–66` до `81–108` (`readback_ms` удвічі менший); `MainMenu.fng` (`NFSMW_VU1_JIT=1`, `NFSMW_GS_PIPELINED_READBACK=1`, `NFSMW_ASYNC_VIF1=1`, `NFSMW_ASYNC_GS_GIF=1`, `NFSMW_VU1_FAST_F32=1`): **34.218 ID/с** (`p50=34.965`, `p95=36.0`, `p99=36.0`) без миготіння | Cadence оригіналу (R8) та вихід на 50 FPS PAL |
| Тести | `PS2VU1` (`NFSMW_VU1_JIT=1`): **44/50 Passed**; `PS2GS` (`r4-replay-verify.bin`): 1:1 GPU replay **Passed** | Повний прогін `ps2x_tests.exe` після R6/R7 та переведення старих GS CPU-тестів |
| Відтворюваність | 37 патчів у `compilar.ps1` (включно з `ps2recomp-vu1-jit.patch` і `ps2recomp-gs-readback-ring.patch`, перевірено `git apply --check`) | Повна чиста перезбірка з нуля (R0a merge) |

## [2026-12-15] Батчинг + фоновий `gifWorker` у `GSParallelBackend` та нативний `float32` у `VU1` JIT (**`30.45 → 34.22 ID/с`**)

**Тип доказу: контрольні прогони `MainMenuBenchmark` (`20261215T130804Z-6d21903d`, `20261215T130924Z-6db461d0`, `20261215T131436Z-29260e77`, `EXE SHA: 73921cff66ec3e7ba5ffbe2bfb39501e7bda888797efd62f7cf6b54bc689a88b`), профілі `NFSMW_GS_GPU_PROF=1` (`20261215T130015Z-c320cb76`) та `NFSMW_VU1_JIT_PROF=1` (`20261215T131111Z-668196ab`).**

- **Асинхронний батчений `gifWorker` (`gs_parallel_backend.cpp`, `r0a-source-audit`):**
  - Профіль `c320cb76` показав `gif_ms=447.53 мс/с` (`68,387` викликів/с) на потоці `VIF1`.
  - Додано 64 КБ буферизацію та фоновий `gifWorker` (`NFSMW_ASYNC_GS_GIF=1`) із `vkCtx.set_num_thread_indices(4)` і унікальними thread-індексами `Granite` + атомарним кешем `cachedFramePsm`/`cachedFrameFbp`: **`31.543 ID/с`** (`p95=33.98`, `6db461d0`).
- **Нативний 128-бітний `float32` шлях у `VU1` JIT (`ps2_vu1_jit.h`, `r0a-source-audit`):**
  - Профіль `668196ab` (`NFSMW_VU1_JIT_PROF=1`) підтвердив 100% виконання в JIT (`fallbacks=0`, `comp=0`, `interp=0`), де кожна `FMAC`-інструкція робила `vcvtps2pd`/`vcvtpd2ps` конверсію через `YMM`.
  - Додано нативний `XMM` `float32` емітер (`vmulpsXmm`/`vaddpsXmm`/`vsubpsXmm`, `NFSMW_VU1_FAST_F32=1` за замовчуванням).
  - Контрольний `MainMenuBenchmark` (`20261215T131436Z-29260e77`): **`34.218 ID/с`** (`p50=34.965`, `p95=36.0`, `p99=36.0`, `445` нових ID за `13.005 с`, `0` пропущених ID, `VU1 = 7105.66 мс / 13.000 с`, `r3d = 27.65 мс/к`, `error=0`).

## [2026-12-15] Усунення розсинхрону черги вводу (`ActionQueue::Flush`, `head=0`) і перехід на `Enter` з першого натискання

**Тип доказу: аналіз MIPS/C++ коду, контрольний тест сплеш-екрана (`20261215T124327Z-af080550`) та `MainMenuBenchmark` (`20261215T124518Z-46cd7d8b`, `EXE SHA: ef9502ebc5923de7833ca39fe09cf11b1d0966b7f25877bac9a43fc1c1457af4`).**

- **Першопричина «настакування» та ігнорування `Enter`:**
  - Оверрайди `override_sub_003002F0` (`ActionQueue::Flush`) та `override_sub_00300300` (`nfs_overrides.cpp`) скидали `count=0` і `tail=-1`, але пропускали скидання `head=0` (`a0+0x0C` / `v0+0x08`) у гілці, де список пристроїв ініціалізований (`a1 != 0 && headNode != 0`), тоді як оригінальний MIPS delay slot `0x30030C: sw $zero, 0x8($v0)` виконувався завжди.
  - Через це після кожного `Flush` (`PushScreen`, `JoyEnable`/`JoyDisable`) кільцевий буфер `ActionQueue` (`0x006340A0`) отримував зсув `head != (tail + 1) % 50` (до 7+ слотів), і `cFEngJoyInput::HandleJoy` (`0x0023FD50`) читав старі/порожні слоти замість нових подій клавіатури.
- **Виправлення (`nfs_overrides.cpp`):**
  - Додано безумовне скидання `head=0` в `override_sub_003002F0` та `override_sub_00300300`.
  - Прибрано перекриття `kW`/`kUp` з `Cross` і `kS`/`kDown` з `Square` у `updateNfsPadData()`; додано 80мс latch через `GetAsyncKeyState` (`0x0001`) та перемикання `Enter` (`Start` до виходу зі сплешу → `Cross` після `msg=0x406415E3` у `override_sub_00267EA0`).
- **Перевірка:**
  - `NFSMW_TEST_SPLASH_ENTER=1` ([20261215T124327Z-af080550](../logs/runs/20261215T124327Z-af080550/stdout.log)): перше ж натискання після `flag2C=1` миттєво надіслало `msg=0x406415E3` і перевело в `MainMenu.fng` (`MC_Main.fng` → `MainMenu.fng`).
  - Чистий `MainMenuBenchmark` ([20261215T124518Z-46cd7d8b](../logs/runs/20261215T124518Z-46cd7d8b/summary.md)): **`30.454 ID/с`** (`p50=30.77`, `p95=32.338`, `p99=32.841`, `427` нових ID за `14.021 с`, `0` пропущених ID, `VU1 = 6930.23 мс / 13.010 с`, `error=0`).

## [2026-12-15] Усунення 64 КБ `memset` у `VU1Interpreter::resetScheduler()` і асинхронний фоновий `VIF1` (`19.9 → 32.3 ID/с`)

**Тип доказу: контрольні прогони `MainMenuBenchmark` (`20261215T071706Z-7d2aa365`, `20261215T075417Z-b6206271`, `20261215T080427Z-b3105822`), юніт-тести `PS2VU1`.**

- **Усунення 64 КБ `memset` у `VU1Interpreter::resetScheduler()` (`ps2_vu1_core.cpp`):**
  - Порівняння `[profile:vu1]` (`351.27 мс/с` всередині `run()`) vs `[perf:vu1]` (`531.11 мс/с` навколо `execute()`) виявило втрату **~180 мс/с** у `resetScheduler()` через `m_xgkick = {}`, який обнуляв **64 КБ** `XgkickPipeline::packet` на кожному з ~51.5k `MSCAL/с` (`3.37 ГБ/с` L1/L2-трафіку).
  - Замінено на вибіркове обнулення метаданих `m_xgkick` і пропуск неактивних конвеєрів (`m_active*Count != 0`).
  - Контрольний прогін `MainMenuBenchmark` (`20261215T071706Z-7d2aa365`): **`19.878 ID/с`** (`p50=19.98`, `p95=21.587`, `p99=21.9`, `r3d=49.48 мс/к`, `VU1=4197.78 мс / 9.030 с`).
- **Асинхронний фоновий потік `VIF1` (`ps2_memory.h`, `ps2_memory.cpp`, `ps2_runtime.cpp`, `GS.cpp`, `NFSMW_ASYNC_VIF1=1`):**
  - Оскільки `VIF1` отримує 1 DMA-kick на кадр (~31 мс/кадр) із вже зібраним `chainData`, обробку `m_pendingVif1Transfers` + `m_gifArbiter->drain()` перенесено у фоновий потік `m_vif1Worker` із синхронізацією `waitVif1Idle()` на `GIF`/`VIF0`/`VIF1`/`VU1`/`D_STAT`/`sceGsSyncV` (захист від self-deadlock на `MSKPATH3` та уникнення блокування `write64` `PMODE` у `isGsPrivReg`).
  - Додано `waitVif1Idle()` на початку `override_sub_002088A8` (`nfs_overrides.cpp`, перед `submitDisplayFlip`) для усунення миготіння кадру при асинхронному `VIF1` (без блокування `GS` під замком).
  - Контрольний прогін `MainMenuBenchmark` (`20261215T081009Z-b44825dd`): **`28.891 ID/с`** (`p50=28.971`, `p95=31.5`, `p99=31.9`, `frame=30.03–33.66 мс/к`, `318` нових ID за `11.007 с`, `0` пропущених ID, `error=0`).
  - Візуальна перевірка 5 послідовних PNG-кадрів (`20261215T081250Z-d94fdee2`, `diag_1_id1060..diag_5_id1072`, HUD `FPS: 29.2 (34.3 ms)`): миготіння та артефактів немає.

## [2026-12-15] Нативні `ActionQueue`, `eDmaDataList`/`GetAABB`, лінивий `rebuildDecodedCodeCache` і 16-слотовий `ProgramCache` (`comp=0`)

**Тип доказу: контрольні прогони `MainMenuBenchmark` (`20261215T065426Z-a71a1f95`, `20261215T065500Z-a4b033bf`, `20261215T070401Z-e50dc1fa`, `20261215T070854Z-f60eb60a`, `20261215T070927Z-90c145c4`), юніт-тести `PS2VU1`.**

- **Нативні EE-оверрайди (`nfs_overrides.cpp`):**
  - `0x002FFBC0` (`ActionQueue::FetchCurrentValues`) і `0x002FFDE8` (`ActionQueue::IO_UpdateFromDevice`): перенесено на нативний C++ обхід списку вводу без `eeCheckpointDue()` та з одноразовим запитом `GetNumInputs()` на пристрій; обидві функції та `0x00162C38` (`bStrCpy`) повністю зникли з топів `[perf:ee-loop]` (`20261215T065500Z-a4b033bf`).
  - `0x001FC5E8` (`eDmaDataList::Init`), `0x001FC6A8` (`SetLocalWorldMatrix`), `0x001FC738` (`SetLightMaterial`), `0x001FC7C8` (`SetLightContext`), `0x001FC890` (`SetBoneMatrixPack`), `0x00215E78` (`eStripData::GetAABB`): нативні C++ реалізації з прямим алокатором кадру (`0x00544B8C`..`0x00544BA0`).
  - Експериментальний оверрайд `epRenderStripsLit` (`0x002092C0`) викликав зависання на 1-му кадрі (`20261215T065933Z-cec0a258`, `20261215T070211Z-2e15cb76`) і був повністю вилучений.
- **VU1 JIT (`ps2_vu1_core.cpp`, `r0a-source-audit`):**
  - Перенесено `rebuildDecodedCodeCache()` на лінивий виклик лише при реальному вході в інтерпретатор (усунуто ~1.64M декодувань пар/с на JIT-шляху; час VU1 на сплеш-екрані знизився з ~45 мс/с до ~23 мс/с).
  - Додано 16-слотовий LRU-кеш `s_vu1ProgCaches` за 64-бітним хешем мікрокоду (`codeHash`) замість інвалідації при кожному `MPG` (`codeGeneration++`): перекомпіляції на меню впали з `791/с` (`30.3 мс/с`) до **`comp = 0 (0.0ms)`** ([20261215T070927Z-90c145c4](../logs/runs/20261215T070927Z-90c145c4/stdout.log)).
  - Додано пропуск `commitReadyPipelines()` на вході в `run()`, коли конвеєри порожні.
- **Перевірка (`EXE SHA: 9d486567f1ec85b64bf6399a80c15458bcd923e40917bcebad9b22e2b968ea88`):**
  - `PS2VU1` (`NFSMW_VU1_JIT=1`): **44 Passed / 6 Failed** (без регресій).
  - `MainMenuBenchmark` 22 с ([20261215T070854Z-f60eb60a](../logs/runs/20261215T070854Z-f60eb60a/summary.md)): **`14.419 ID/с`** (`p50=14.0`, `p95=15.6`, `p99=15.92`, `65` змін пікселів, `130` нових ID за `9.016 с`, `0` пропущених ID, `VU1 = 4944.9 мс / 9.040 с` ≈ `547 мс/с`, `error=0`). (Розкид `14.4–18.4 ID/с` між вікнами зумовлений різною щільністю геометрії при обертанні камери в `MainMenu.fng`).

## [2026-12-14] Оптимізація VU1 JIT чейну (`resolvePending`, inline AVX2 `CLIP`, `flushPipelines`), нативний `bStrCpy` і FPS HUD (**`18.433 ID/с`**, `p99=19.9`)

**Тип доказу: контрольні прогони `MainMenuBenchmark` (`20261214T135031Z-f19851fa`, `20261214T135102Z-a5622ca1`, `20261214T135705Z-4acb768b`, `20261214T140019Z-7987361b`, `20261214T140321Z-ecdc8050`, `20261214T140651Z-d0eaa141`), юніт-тести `PS2VU1`.**

- **VU1 JIT та рантайм (`ps2_vu1_core.cpp`, `ps2_vu1_jit.h`, `r0a-source-audit`):**
  - `compileChainRunner` + `cb.resolvePending`: усунуто ~228k–246k/с зайвих виходів із `s_vu1ChainFn` у `VU1Interpreter::run()` (`hits = 54,996` при `mscal = 54,391`, `interp = 0`).
  - `VU1Interpreter::run()`: замінено занулення стекового `VU1State replayInState{}` (~1 КБ на кожен `MSCAL`) та `JitContext jitCtx{}` (176 Б, 305k/с) на ліниву алокацію та явну ініціалізацію полів; додано `early-out` у `s_prepareJitBlock` для `m_vfWritePipeline`, `m_viWritePipeline`, `m_flagPipeline`.
  - `flushPipelines()`: замінено поцикловий `while (pipelinesPending()) advanceOneCycle()` на пакетний `XGKICK`-прогін за розміром GIF-тега.
  - `CLIP` у `ps2_vu1_jit.h`: замінено 1.65M/с C++ викликів `cb.evalClip` (+ `vzeroupper()`) на inline AVX2 (`vpshufd` + `vpxor` + `vpcmpgtd` + `vmovmskps`).
- **Нативний EE (`nfs_overrides.cpp`) та FPS HUD (`ps2_debug_panel.cpp`):**
  - Зареєстровано `override_sub_00162C20` (`bStrCpy`, `0x00162C20`) через `strnlen` + `std::memcpy` у межах RDRAM.
  - Додано компактний діагностичний FPS HUD у правий верхній кут (`FPS: <ігровий> (<мс>) | Pres: <покази>`, перемикання на `F2`, `NFSMW_FPS_HUD=0` для вимкнення) через `extern "C" g_ps2EngineFrameCount` у `eDisplayFrame` (`0x0020DB04`).
- **Перевірка (`EXE SHA: e54c9a3cdcab84351c3232356cbdbc27d085e47362343e5195e0602b1b3c6943`):**
  - `PS2VU1` (`NFSMW_VU1_JIT=1`): **44 Passed / 6 Failed** (без регресій після `resolvePending`, `flushPipelines` і inline `CLIP`).
  - Чистий `MainMenuBenchmark` 22 с ([20261214T140651Z-d0eaa141](../logs/runs/20261214T140651Z-d0eaa141/summary.md)): **`18.433 ID/с`** (`p50=18.962`, **`p95=19.5`**, **`p99=19.9`**, `101` зміна пікселів, `203` нових ID за `11.013 с`, `0` пропущених ID, **`EE frame = 211` ітерацій** за `11.300 с`, `VU1 = 5622.96 мс / 10.020 с`, `error=0`).
  - Наступні резерви для виходу на 25–30+ FPS: у EE — `epRenderStripsLit` (`0x002092C0`), `ActionQueue::IO_UpdateFromDevice` (`0x002FFDE8`) / `FetchCurrentValues` (`0x002FFBC0`), `eRenderTarget::UpdateGifTagsOLD` (`0x001FEBC8`); у VU1 — оптимізація 642k/с `advanceXg`, `compileBlock` (`~791/с`, 30 мс/с) та зменшення 228k/с викликів `resolvePending`.

## [2026-12-14] Закриття VU1 fallback'ів (`fallbacks=0`, **`17.191 ID/с`**, `p99=18.891`) + експеримент `NFSMW_ASYNC_VU1`

**Тип доказу: контрольні прогони `MainMenuBenchmark` (`20261214T131949Z-e3c747d1`, `20261214T132620Z-2c2f14fc`, `20261214T132754Z-d1e0b014`), профіль `NFSMW_VU1_JIT_PROF=1` та юніт-тести `PS2VU1`.**

- **Асинхронний VU1 (SPSC-черга на 256 завдань, `NFSMW_ASYNC_VU1`, вимкнено за замовчуванням):**
  - Експеримент показав (`20261214T131949Z-e3c747d1`): при `48k–50k MSCAL/с` і подвійній буферизації `TOPS` EE-потік витрачає `wait_full=141.6 мс/с` + `wait_top=528.6 мс/с` на очікування третього буфера та cross-core L1/L2 cache ping-pong 16 КБ `VU1Data`, що знижує темп (`11.236–12.299 ID/с` vs `13.430 ID/с` синхронно). Тому `NFSMW_ASYNC_VU1` залишено вимкненим за замовчуванням (`1` лише за явною змінною).
- **Усунення всіх VU1 JIT fallback'ів (`ps2_vu1_core.cpp`, оновлено [`ps2recomp-vu1-jit.patch`](../patches/ps2recomp-vu1-jit.patch)):**
  - Дамп `[fb-dump]` (`20261214T132154Z-d7acd0d6`) підтвердив, що `100%` із `100k–118k/с` fallback'ів становили лише 2 переходи: `0x1000`/`0x1008` (`JR vi15` + `NOP (MOVE vf0, vf0)`) та `0x0540`/`0x0548` (`ILW.z vi2` + `IADDIU vi1`).
  - Додано загальний C++ `tryFastFallback()` (до 4 кроків поспіль без входу у важкий інтерпретатор для `upper==NOP` з `JR+NOP`, `ILW` і `IADDIU` зі збереженням точних `advanceTo()` і `queueViWrite()`).
- **Перевірка (`EXE SHA: 19a25175fda20e3e18f71076137e2ba0017f87478f58756dc9b029dbfea81a41`):**
  - `PS2VU1` (`NFSMW_VU1_JIT=1`): **44 Passed / 6 Failed** (без регресій).
  - Профіль `NFSMW_VU1_JIT_PROF=1` ([20261214T132620Z-2c2f14fc](../logs/runs/20261214T132620Z-2c2f14fc/summary.md)): **`fallbacks = 0`** (зі `118k/с` до `0/с`!), пропускна здатність VU1 зросла до **`72.4–74.6M cyc/s`** (`59k–60.9k mscal/s`), `14.884 ID/с` (`p95=16.59`, `p99=16.904`).
  - Чистий `MainMenuBenchmark` 22 с ([20261214T132754Z-d1e0b014](../logs/runs/20261214T132754Z-d1e0b014/summary.md)): **`17.191 ID/с`** (`p50=17.0`, **`p95=18.531`**, **`p99=18.891`**, `86 змін пікселів`, `172` нових ID, `0` пропущених ID, **`EE frame = 176` ітерацій** за `10.210 с`, `VU1 = 5858.71 мс / 10.020 с`, `error=0`).

## [2026-12-14] Нативні `bMemSet` (`0x0015E070`) та `bMemZero` (`0x002A98B0`)

**Тип доказу: контрольний прогін `MainMenuBenchmark` (`20261214T123428Z-2a5c1ae9`) та `[perf:ee-loop]`.**

- **Зміни ([`nfs_overrides.cpp`](../src/nfs_overrides.cpp), [`known_stubs.md`](known_stubs.md)):**
  - `0x0015E070` (`bMemSet`): нативний `std::memset` у межах RDRAM без `eeCheckpointDue()`.
  - `0x002A98B0` (`bMemZero`): маршрутизація tail-jump у `override_sub_0015E070` із `val=0`.
- **Перевірка (`EXE SHA: aebca7e78187d609a1062d73a8397f2985a07189e8476f8f9c1a9a092fcbae39`):**
  - `0x0015E100` повністю зник із `[perf:ee-loop]`; сумарна частота чекпойнтів `eeCheckpointDue()` (`chks`) знизилася до **`233k–270k/с`** (проти `348k–401k/с` до EE-оверрайдів).
  - `MainMenuBenchmark` 22 с ([20261214T123428Z-2a5c1ae9](../logs/runs/20261214T123428Z-2a5c1ae9/summary.md)): **`12.751 ID/с`** (`p50=13.0`, `p95=13.906`, `p99=13.981`, `58 змін пікселів`, `115` нових ID, `0` пропущених, `VU1 = 5533.1 мс / 9.030 с` ≈ `612.7 мс/с`, `error=0`).

## [2026-12-14] Нативні `0x001F30B8` + `eModel::AttachReplacementTextureTable` (`0x001F3490`)

**Тип доказу: контрольні прогони `MainMenuBenchmark` (`20261214T122945Z-d908bfb5`, `20261214T123153Z-56401170`) та `[perf:ee-loop]`.**

- **Зміни ([`nfs_overrides.cpp`](../src/nfs_overrides.cpp), [`known_stubs.md`](known_stubs.md)):**
  - `0x001F30B8`: нативний пошук/реєстрація в 182-слотовій таблиці текстур `0x00551B28` (раніше `0x001F30D0` займав `74–149 мс/с`).
  - `0x001F3490` (`eModel::AttachReplacementTextureTable`): перехоплення для маршрутизації хвостового переходу `j func_1F30B8` у `override_sub_001F30B8` (оскільки `PS2Recomp` генерував прямий виклик `sub_001F30B8_0x1f30b8` в обхід `registerFunction`).
- **Перевірка (`EXE SHA: 907e35834c91ba6feb8aa99b1500ec7c7868ffe0a8483fdce7e80ba5512c6a92`):**
  - `0x001F30D0` повністю зник із `[perf:ee-loop]`.
  - `MainMenuBenchmark` 22 с ([20261214T123153Z-56401170](../logs/runs/20261214T123153Z-56401170/summary.md)): **`13.145 ID/с`** (`p50=12.987`, `p95=14.535`, `p99=14.895`, `66 змін пікселів`, `132` нових ID, `0` пропущених, `EE frame = 134` ітерації за `10.450 с`, `VU1 = 6544.22 мс / 11.090 с`, `error=0`).
  - Головні залишкові гарячі точки EE (`[perf:ee-loop]`): `0x00209470` (`epRenderStripsLit`, `77–222 мс/с`), `0x002FFBF0`/`0x002FFE80` (`130–189 мс/с`), `0x0015E100` (`bMemSet`?, `~65 мс/с`).

## [2026-12-14] Нативні `bMemCpy`, `GetTextureInfo` (fast-path), `Apply/RestoreReplacementTextureTable`

**Тип доказу: контрольні прогони `MainMenuBenchmark` (`20261214T122336Z-7086a4d4`, `20261214T122609Z-9fce3485`) та `[perf:ee-loop]`.**

- **Зміни ([`nfs_overrides.cpp`](../src/nfs_overrides.cpp), [`known_stubs.md`](known_stubs.md)):**
  - `0x001FA728` (`GetTextureInfo`): fast-path перевірка 256-слотового кешу `0x005521D0`, при промасі — перехід у `::sub_001FA728_0x1fa728`.
  - `0x001F35D8` (`eModel::ApplyReplacementTextureTable`): нативний C++ подвійний цикл із fast-path кешем `0x005521D0` і fallback у `::sub_001F35D8_0x1f35d8` при промасі.
  - `0x001F3570` (`eModel::RestoreReplacementTextureTable`): нативний цикл відновлення слотів текстур (`104` байт, раніше `140–262 мс/с` у `[perf:ee-loop]`).
  - `0x0015DF60` (`bMemCpy`): `std::memmove` у межах RDRAM без `eeCheckpointDue()` на кожні 64 байти (раніше до `263.8 мс/с`).
- **Перевірка (`EXE SHA: fc660d9230deec641193715741cb0074960944c19db16e458ebd4ed56745fba7`):**
  - Усі 4 функції повністю зникли з топу `[perf:ee-loop]`, а частота викликів `eeCheckpointDue()` (`chks`) знизилася з `348k–401k/с` до `225k–295k/с`.
  - `MainMenuBenchmark` 22 с ([20261214T122609Z-9fce3485](../logs/runs/20261214T122609Z-9fce3485/summary.md)): `11.860 ID/с` (`p50=12.398`, `p95=12.987`, `p99=12.987`, `60 змін пікселів`, `119` нових ID, `0` пропущених, `VU1 = 5531.65 мс / 9.050 с`, `error=0`; поточна сцена камери в меню більш насичена VU1).
  - Наступні гарячі точки EE (`[perf:ee-loop]`): `0x00209470` (`epRenderStripsLit`, `80–216 мс/с`), `0x001F30D0` (`74–147 мс/с`), `0x0027B558` (`72–139 мс/с`).

## [2026-12-14] Відкат `extPending` у VU1 JIT (залишено фікс `analyzeNode` для `0x14..0x1B`)

**Тип доказу: візуальний скріншот користувача, контрольний прогін `MainMenuBenchmark` (`20261214T121904Z-8bc660e0`) та юніт-тести `PS2VU1`.**

- **Причина відкату (`ps2_vu1_core.cpp`, `ps2_vu1_jit.h`, оновлено [`ps2recomp-vu1-jit.patch`](../patches/ps2recomp-vu1-jit.patch)):**
  - За візуальним звітом користувача, експеримент із `extPending` залишав полігональні артефакти (розтягнуті трикутники на фоні) навіть після фіксу `0x14..0x1B`, а виграш у швидкості був відсутній (`13.882–14.292 ID/с`). Відповідно до політики відсутності нашарування милиць, `extPending` повністю видалено, залишено лише точний фікс обліку `vi`/`vi01` для `FSEQ`/`FSAND`/`FSOR`/`FMEQ`/`FMAND`/`FMOR` (`0x14..0x1B`) у `analyzeNode()`.
- **Перевірка (`EXE SHA: 76d9163cfc39f91638f1375b6b0497b4e7e1204f31ad11445305927f6e5a869c`):**
  - `PS2VU1` (`NFSMW_VU1_JIT=1`): **44 Passed / 6 Failed** (без регресій).
  - `MainMenuBenchmark` 22 с ([20261214T121904Z-8bc660e0](../logs/runs/20261214T121904Z-8bc660e0/summary.md)): **`14.196 ID/с`** (`p50=14.0`, `p95=15.0`, `p99=15.0`, `71 змін пікселів`, `142` нових ID, `0` пропущених, `EE frame = 131` ітерація за `9.290 с`, `VU1 = 6026.04 мс / 10.020 с`, `error=0`).

## [2026-12-14] Передача одиночного `extPending` у VU1 JIT (`ps2_vu1_core.cpp`, `ps2_vu1_jit.h`) — ВІДКОЧЕНО

**Тип доказу: контрольні прогони `MainMenuBenchmark` (`20261214T121116Z-d3367367`, `20261214T121536Z-5efb0578`) та юніт-тести `PS2VU1`.**

- **Зміни (`ps2_vu1_core.cpp`, `ps2_vu1_jit.h`, оновлено [`ps2recomp-vu1-jit.patch`](../patches/ps2recomp-vu1-jit.patch)):**
  - Додано в `JitContext` поля `hasExtPending`, `extIsVi`, `extReg`, `extLanes`, `extStall`, `extVfVal[4]`, `extViVal` та ознаку `CompiledBlock::canExtPending` (`nodes[0].pairs.size() >= 2u`).
  - У `VU1Interpreter::run()` одиночний блокуючий запис `PendingVfWrite` або `PendingViWrite` із `firstUse >= 1u` та затримкою `<= 16u` циклів передається через `extPending` у JIT-блок замість fallback'у в інтерпретатор, а на `idx == 1u` у `nodes[0]` застосовується stall і запис у `VU1State`.
  - У `analyzeNode()` виправлено облік записів у `vi`/`vi01` для `FSEQ`/`FSAND`/`FSOR`/`FMEQ`/`FMAND`/`FMOR` (`0x14..0x1B`), і для `kOffExtStall` використано 8-бітне читання `movzx8Reg32MemDisp`.
- **Перевірка (`EXE SHA: 7caddf51933a977191aad5454678a21d3c7d4a626d789aa2763bb8ca50d93a60`):**
  - `PS2VU1` (`NFSMW_VU1_JIT=1`): **44 Passed / 6 Failed** (без регресій).
  - `MainMenuBenchmark` 22 с ([20261214T121536Z-5efb0578](../logs/runs/20261214T121536Z-5efb0578/summary.md)): **`13.882 ID/с`** (`p50=14.0`, `p95=15.55`, `p99=15.91`, `70 змін пікселів`, `139` нових ID + `4` пропущених, `EE frame = 150` ітерацій за `10.410 с`, `VU1 = 5843.54 мс / 10.020 с` ≈ `583.2 мс/с`, `error=0`). Перший прогін до фіксу `0x14..0x1B` ([20261214T121116Z-d3367367](../logs/runs/20261214T121116Z-d3367367/summary.md)): **`14.292 ID/с`** (`p50=14.94`, `p95=15.6`, `p99=15.92`, `VU1 = 5251.16 мс / 9.050 с`), але на скріншоті користувача зафіксовано розтягнуті трикутники на фоні (потребує візуальної перевірки після фіксу `0x14..0x1B`).
  - **Висновок:** приріст `ID/с` від `extPending` не перевищив похибку сцени меню (`~13.9–14.3` vs `13.2–17.1 ID/с` раніше), а головний резерв подальшого прискорення залишається в гарячих EE-циклах (`0x001F6AA8`, `0x001FEBC8`, `0x001F35D8`) та оптимізації самого JIT-коду VU1.

## [2026-12-14] Обхід `hotBlocks`/`AOT` при JIT fallback + нативний `bStringHash` (`0x00162B68`)

**Тип доказу: контрольні прогони `MainMenuBenchmark` (`20261214T115602Z-18988c3d`, `20261214T115836Z-6f7394ea`) та перегляд `[perf:ee-loop]`.**

- **Зміни (`ps2_vu1_core.cpp`, `nfs_overrides.cpp`, оновлено [`ps2recomp-vu1-jit.patch`](../patches/ps2recomp-vu1-jit.patch)):**
  - У `VU1Interpreter::run()` при активному `vu1JitEnabled` (без `capture`/`profilePairs`) прибрано прохід через `hotBlocks` та `tryRunStaticAotBlock()` при fallback'у з JIT.
  - У `nfs_overrides.cpp` зареєстровано точний нативний `override_sub_00162B68` для `bStringHash` (`0x00162B68`, `h = 0xFFFFFFFFu; h = h * 33 + c`), який раніше займав до `182 мс/с` у `[perf:ee-loop]`.
- **Перевірка:**
  - Обхід `hotBlocks`/`AOT` (`e14d33d7…`, [20261214T115602Z-18988c3d](../logs/runs/20261214T115602Z-18988c3d/summary.md)): **15.407 ID/с** (`p50=15.0`, `p95=16.492`, `85 змін пікселів`, `VU1 = 5693.11 мс / 10.020 с` ≈ `568 мс/с`, `error=0`).
  - Нативний `bStringHash` (`e171f96f…`, [20261214T115836Z-6f7394ea](../logs/runs/20261214T115836Z-6f7394ea/summary.md)): **13.167 ID/с** (`p50=12.987`, `p95=14.0`, `66 змін пікселів`, `VU1 = 5929.5 мс / 10.040 с`, `error=0`), `0x00162B80` повністю зник із топів `[perf:ee-loop]` (коливання ID/с між прогонами спричинені сценою камери в `MainMenu.fng` — `62.8M–63.3M` VU1 циклів/с при `~4.6M` на кадр vs `~3.6M` у `103002Z`).
  - **Залишкові гарячі точки EE (`[perf:ee-loop]`):** `0x001F6AA8`, `0x001FEF00` (`eRenderTarget::UpdateGifTagsOLD`), `0x001F35D8` (`eModel::ApplyReplacementTextureTable`).

## [2026-12-14] Винесення `MXCSR` (`FTZ+DAZ`) з внутрішнього JIT-циклу (`p95=18.54`, `p99=18.893`)

**Тип доказу: контрольний прогін `MainMenuBenchmark` (`20261214T115247Z-750011d8`) та юніт-тести `PS2VU1`.**

- **Зміни (`ps2_vu1_core.cpp`, оновлено [`ps2recomp-vu1-jit.patch`](../patches/ps2recomp-vu1-jit.patch)):**
  - Перенесено `FTZ + DAZ` (`0x8040u`) із кожної ітерації `s_vu1ChainFn` на рівень `VU1Interpreter::run()` (`0xE040u` для `VU1`), прибравши ~560k/с серіалізуючих `LDMXCSR`, з очищенням `0xE040u` у `flushPath1Batch()` / non-batched `finishXgkick()` перед викликом GS.
- **Перевірка (`EXE SHA: ef07e8e5d63cb49007857031ba4e9b9f7b760de4f474f317dbac8eb3f7b7b639`):**
  - `MainMenuBenchmark` 22 с ([20261214T115247Z-750011d8](../logs/runs/20261214T115247Z-750011d8/summary.md)): **`16.550 ID/с`** (`p50=16.992`, **`p95=18.54`**, **`p99=18.893`**, `83 змін пікселів`, `166` нових ID + `5` пропущених, `EE frame = 189` ітерацій за `11.360 с`, `VU1 = 6285.17 мс / 11.020 с` ≈ `570.3 мс/с`, `error=0`).
  - `PS2VU1` (`NFSMW_VU1_JIT=1`): **44 Passed / 6 Failed** (без регресій).

## [2026-12-14] Суперблок `minExitCycles` (**`17.093 ID/с`**, `p95=18.0`)

**Тип доказу: контрольний прогін `MainMenuBenchmark` (`20261214T103002Z-50b46a0e`), профіль `20261214T103030Z-dba24783` та юніт-тести `PS2VU1`.**

- **Зміни (`ps2_vu1_jit.h`, `ps2_vu1_core.cpp`, оновлено [`ps2recomp-vu1-jit.patch`](../patches/ps2recomp-vu1-jit.patch)):**
  - Додано обчислення `CompiledBlock::minExitCycles` (мінімальна глибина до зовнішнього виходу Суперблоку) і використано його в перевірці готовності `m_vfWritePipeline` / `m_viWritePipeline` замість одноблокового `jb.cycles`.
- **Перевірка (`EXE SHA: 7a5cb06fd1bca8921c835c96e9cc6c44b7ed384af32fa7b6e0502bc6097a372d`):**
  - `MainMenuBenchmark` 22 с ([20261214T103002Z-50b46a0e](../logs/runs/20261214T103002Z-50b46a0e/summary.md)): **`17.093 ID/с`** (`p50=17.0`, **`p95=18.0`**, **`p99=18.0`**, `86 змін пікселів`, `171` нових ID, `0` пропущених ID, **`EE frame = 193` ітерації** за `11.370 с`, `VU1 = 6322.75 мс / 11.010 с`, `error=0`).
  - `PS2VU1` (`NFSMW_VU1_JIT=1`): **44 Passed / 6 Failed** (без регресій).
  - **Примітка:** `0x0540`/`0x0548` та `0x1000`/`0x1008` усе ще мають ~`60k` виходів через апаратний RAW hazard `firstUse == 1 < rem`, який потребує або runtime-stall у `JitContext`, або швидкого локального `step()` в інтерпретаторі без перезаходу через `hotBlocks`/`aot`.

## [2026-12-14] VU1 `startXgkick()` без 64 КБ `memset` + діагностика `111k` fallback'ів (**`16.426 ID/с`**)

**Тип доказу: профіль `20261214T102405Z-bc6cfe5a` та `20261214T102632Z-c0fea3b1`, контрольний прогін `MainMenuBenchmark` (`20261214T102540Z-c816f6ac`) і юніт-тести `PS2VU1`.**

- **Знахідка (`ps2_vu1_core.cpp`, `ps2_vu1.h`):**
  - Профіль `20261214T102405Z-bc6cfe5a` показав, що 93% часу `xg` (`288.1` із `310.9 мс/с`) сиділо в `cb.startXgkick` (`136 269` викликів/с), де `m_xgkick = {};` обнуляв увесь **64 КБ** масив `XgkickPipeline::packet` (~8.7 ГБ/с марного `memset`).
  - Усі `94k–111k` fallback'ів/с припадають на два переходи по 2 інструкції: `0x0540`/`0x0548` (`vi2`, `55.9k/с`) і `0x1000`/`0x1008` (`vf` + `branchPending`, `55.2k/с`).
- **Зміни (оновлено [`ps2recomp-vu1-jit.patch`](../patches/ps2recomp-vu1-jit.patch)):**
  - У `VU1Interpreter::startXgkick()` замінено `m_xgkick = {};` на скидання лише 8 скалярних полів без обнулення 64 КБ `packet`.
- **Перевірка (`EXE SHA: ad6413b3e36b59305f761a4f86ff57fd82ddf905dd6602834cf771291a2e9b6b`):**
  - `MainMenuBenchmark` 22 с ([20261214T102540Z-c816f6ac](../logs/runs/20261214T102540Z-c816f6ac/summary.md)): **`16.426 ID/с`** (`p50=16.983`, **`p95=17.0`**, **`p99=17.0`**, `90 змін пікселів`, `181` нових ID, `0` пропущених ID, **`EE frame = 172` ітерації** за `10.290 с`, `VU1 = 6335.76 мс / 11.040 с` ≈ `573.9 мс/с`, `error=0`).
  - Профіль `NFSMW_VU1_JIT_PROF=1` ([20261214T102632Z-c0fea3b1](../logs/runs/20261214T102632Z-c0fea3b1/stdout.log)): `cb.startXgkick` впав із `288.1 мс` до **`7.8 мс/с` (у 37× швидше)**, увесь `xg` впав із `310.9 мс` до **`35.7 мс/с`**, `[perf:vu1] = 620.8 мс/с` (де `~250 мс/с` — поза-JIT витрати на `111k` fallback'ів `0x0540/0x0548` і `0x1000/0x1008`).
  - `PS2VU1` (`NFSMW_VU1_JIT=1`): **44 Passed / 6 Failed** (без регресій).

## [2026-12-14] Zero-alloc `GifArbiter` + пул буферів `GS::AsyncCmd`

**Тип доказу: контрольні прогони `MainMenuBenchmark` (`20261214T101906Z-860a39a3`, `20261214T102039Z-93df81aa`) та профіль (`20261214T101934Z-482bf0f3`).**

- **Зміни ([`ps2recomp-gs-async-buffer-pool.patch`](../patches/ps2recomp-gs-async-buffer-pool.patch)):**
  - У `GifArbiter` (`ps2_gif_arbiter.h`, `ps2_gif_arbiter.cpp`) замінено `m_queue.clear()` на перевикористання виділених векторів через `m_activeCount` та пропущено `std::stable_sort`, коли `m_activeCount <= 1`.
  - У `GS` (`gs_frontend.h`, `gs_frontend.cpp`) додано пул буферів `m_asyncFreeBuffers` (до 256 буферів ≤256 КБ) під єдиним `m_asyncMutex` у `enqueueAsyncBytes` та `notify_one()` лише коли воркер спить і черга була порожньою.
- **Перевірка (`EXE SHA: df14e79766d26e6acaeb1620f89400503f9bd668dd15074ced82c2541d95b822`):**
  - `MainMenuBenchmark` 22 с ([20261214T102039Z-93df81aa](../logs/runs/20261214T102039Z-93df81aa/summary.md)): **9.923 ID/с** (`p50=10.462`, **`p95=11.55`**, **`p99=11.91`**, `52 змін пікселів`, `103` нових ID + `5` пропущених, `EE frame = 108` ітерацій за `10.410 с`, `VU1 = 7778.97 мс / 11.030 с` ≈ `705 мс/с`, `error=0`).
  - **Висновок:** усунення `new[]/delete[]` і `notify_one()` стабілізувало піковий час (`p50=10.46`, `p99=11.91`, `108 EE ітерацій`), але `xg = ~275–290 мс/с` у профілі майже не впав, оскільки основна частка витрат сидить у самому частому per-MSCAL зливанні (`~30k/с`) та копіюванні пакетів, а також залишається `~72k/с` `vf`/`other` fallback'ів у VU1.

## [2026-12-14] Крок 4: Багатоблоковий Superblock JIT + прямий edge-commit (`10.421 ID/с`)

**Тип доказу: контрольний прогін `MainMenuBenchmark` (`20261214T093711Z-6cf76adb`), профіль `NFSMW_VU1_JIT_PROF=1` (`20261214T093746Z-540c184f`) та юніт-тести `PS2VU1`.**

- **Зміни (`ps2_vu1_jit.h`, оновлено [`ps2recomp-vu1-jit.patch`](../patches/ps2recomp-vu1-jit.patch)):**
  - Додано `SuperNode` CFG-побудову в `compileBlock` (до 12 базових блоків / 256 пар по `B`, `BAL`, `IBEQ`..`IBGEZ` під `NFSMW_VU1_SUPERBLOCK`, увімкнено за замовчуванням) з єдиним прологом/епілогом і збереженням `XMM8..XMM15` на весь суперблок.
  - Додано `canDirectCommitEdge(dst)` та `emitFlushOrQueue(directCommit)`: коли на переході між вузлами `rem <= dst.totalCycles` і `rem <= dst.firstRead/Write`, незавершені `pending*` записуються прямо в `VU1State` без `cb.queue*` і `hasPendingState = 1`, а перехід іде напряму через `jmp` із перевіркою бюджету `R14`.
- **Перевірка (`EXE SHA: afb1e778b61e53db7647f34593b07d8d2e19cbcc5f92b7bb7a67c299d53a9374`):**
  - `MainMenuBenchmark` 22 с ([20261214T093711Z-6cf76adb](../logs/runs/20261214T093711Z-6cf76adb/summary.md)): **`10.421 ID/с`** (`p50=10.0`, **`p95=11.0`**, `p99=11.0`, **`47 змін пікселів`**, `94` нових ID, `0` пропущених, `EE frame = 99` ітерацій за `9.510 с`, `VU1 = 6424.08 мс / 9.020 с`, `error=0`).
  - Профіль `NFSMW_VU1_JIT_PROF=1` ([20261214T093746Z-540c184f](../logs/runs/20261214T093746Z-540c184f/stdout.log)): `hits` впали з `491k/с` до **`172.8k/с`** (`-65%`), `cb` впав із `59 мс` до **`32.4 мс/с`**, `exec = 498.8 мс/с` (`xg = 275.0 мс/с`, чисте JIT-тіло `~191.4 мс/с`), `[perf:vu1] = 695.9 мс/с`.
  - `PS2VU1` (`NFSMW_VU1_JIT=1`): **44 Passed / 6 Failed** (без регресій).
  - **Новий головний ботлнек:** `xg = 275.0 мс/с` (~55% часу `exec`, ~40% всього VU1) — шлях передачі `XGKICK -> GifArbiter -> GS::AsyncCmd`.

## [2026-12-14] VU1-E1/E2 + Варіант 1 (`m_fdiv` JIT, zero-alloc 32 КБ `Path1` батч)

**Тип доказу: аудит VU1 JIT ([`vu1_bottleneck_audit.md`](file:///C:/Users/ayare/.gemini/antigravity/brain/2d653659-3cdb-4878-a2cd-545e704325f8/vu1_bottleneck_audit.md)), профілювання `20261214T080218Z-e32cec23`, контрольні прогони `MainMenuBenchmark` та юніт-тести `PS2VU1`.**

- **Зміни (`ps2recomp-vu1-jit.patch`, `ps2recomp-gs-async-flip-refresh.patch`, `nfs_overrides.cpp`):**
  - **E1.1 (`NFSMW_GS_ASYNC=1` + 32 КБ `Path1` batching):** у `applyNfsOverrides()` увімкнено `NFSMW_GS_ASYNC=1` за замовчуванням; у `GS::submitDisplayFlip` додано `if (!m_asyncEnabled) refreshAsyncMode();`, щоб async-черга активувалася навіть після `GS::init()`.
  - **E1.2 (Branchless sticky у `R15D`):** у `emitStickyFromXmm0` (`ps2_vu1_jit.h`) прибрано 2 умовні переходи (`jcc`) та 2 memory RMW на кожну FMAC-інструкцію — біти накопичуються в `R15D` (`vmovmskps` + `test` + `setneReg8` + `shl` + `or r15d, ecx`) і зливаються в `[RBP+kOffSticky]` один раз на виході з блока.
  - **E2.1 (`XMM8..XMM15` write-through `VF`-кеш):** додано збереження/відновлення `XMM8..XMM15` у пролозі/епілозі (`kFrameSize = 0x398`), 3-байтовий VEX у `vcvtps2pdYmmXmm`, `vshufpsXmm` і 8-слотовий LRU write-through кеш `VfCache` (`loadVfXmm` / `allocVfSlot` / `invalidateVf`).
  - **E2.2 (Прямий `self-loop` chaining у `compileBlock`):** `JitContext::budgetEnd` завантажується в `R14`; при `exitPc == startPc` та `cycle + totalCycles <= R14` (без `E`-біта й черги `pending`) блок стрибає напряму на `selfLoopEntry` без виходу в C++.
  - **Варіант 1 (`m_fdiv.valid` у JIT + zero-alloc `Path1` батч):** у `CompiledBlock` додано відстеження `firstQRead` (`uIsScalarQ`, `DIV`/`SQRT`/`RSQRT`, `WAITQ`), що дозволило прибрати заборону `!m_fdiv.valid` на вході в JIT із безпечним `advanceTo(m_fdiv.readyCycle)` при `firstQRead == 0` і комітом `m_fdiv` після JIT. `Vu1Path1BatchState` переведено з `std::vector` на фіксований 32 КБ буфер без алокацій і перемикання `MXCSR` на копіюванні (спроба відкласти `flushPath1Batch()` до кінця `processVIF1Data()` спростована через `0 змін пікселів` у `20261214T085656Z-1134a168`, тому per-run `flushPath1Batch()` збережено).
- **Перевірка:**
  - E1.1 (`NFSMW_GS_ASYNC=1`, `MainMenuBenchmark`, [20261214T075003Z-cc88033d](../logs/runs/20261214T075003Z-cc88033d/summary.md)): **9.182 ID/с** (`p50=9.0`, `p95=9.996`, `p99=9.999`, `EE frame = 95` ітерацій, `error=0`).
  - E1.2 + E2.1 + E2.2 (`d121f2d5…`, [20261214T075827Z-9ac2a4f9](../logs/runs/20261214T075827Z-9ac2a4f9/summary.md)): **7.659 ID/с** (`p50=7.992`, `p95=8.0`, `35 змін пікселів`, `error=0`).
  - Профіль `d121f2d5…` ([20261214T080218Z-e32cec23](../logs/runs/20261214T080218Z-e32cec23/stdout.log)): `paraLLEl-GS` воркер зайнятий лише `136–165 мс/с` (`worker_idle = 826–867 мс/с`, `q_full_wait = 0`), тоді як `[perf:vu1] = 768.5–786.9 мс/с` (`xg = 267–280 мс/с`, поза-JIT `~210 мс/с`, JIT-тіло `~223–237 мс/с`, `cb = 57–59 мс/с`).
  - Варіант 1 (`3c709f89…`, [20261214T093147Z-616872cc](../logs/runs/20261214T093147Z-616872cc/summary.md)): **8.440 ID/с** (`p50=8.0`, `p95=9.6`, `p99=9.92`, **`38 змін пікселів`**, `0` пропущених ID, `error=0`).
  - `PS2VU1` (`NFSMW_VU1_JIT=1`): **44 Passed / 6 Failed** (без регресій).
  - **Наступний крок (Крок 4):** багатоблоковий Superblock JIT + прямий edge-commit `pending*` для зняття `~210 мс/с` поза-JIT втрат і виходів `hasPendingState = 1`.

## [2026-12-14] R8: Виправлення порядку гостьових дедлайнів `EeScheduler` і зачистка `override_sub_002088A8`

**Тип доказу: аналіз коду (`0x002085A0`, `0x002082E0`, `0x00208350`, `0x00207F30`, `0x00208640`, `0x002088A8`), `[perf:sched]` лог, юніт-тести `PS2RuntimeInterrupt` і контрольний прогін гри.**

- **Діагноз (`EeScheduler.cpp`, `gs_frontend.cpp`, `nfs_overrides.cpp`):**
  - У `[perf:sched]` (`20261214T073258Z-2a146511`) підтверджено, що `EeScheduler` стабільно працює з `period_us=20000` (PAL 50 Гц) і викликає нативний `0x002085A0` (`PSX2VBlank`, який пише `0x0054B8EC`), але при ~8 ID/с `ee_cycle` просувається на ~15M циклів/с (~2.5 VBlank/с).
  - У `EeScheduler::waitForEvent:1939–1946` підтверджено баг R8.3: `timerHostDeadline < hostDeadline` порівнював wall-clock `steady_clock::now()` замість гостьових циклів.
  - У `gs_frontend.cpp:1843–1846` `GS_REG_FINISH` встановлює біт `0x2` у `CSR`, але поки не диспатчить `INTC 0` (`0x00208640` → `0x00207F30`), тому повне зняття `override_sub_00208350` відкладено до реалізації `INTC 0`.
- **Зміни (патч №38 [`ps2recomp-r8-ee-guest-deadlines.patch`](../patches/ps2recomp-r8-ee-guest-deadlines.patch), [`nfs_overrides.cpp`](../src/nfs_overrides.cpp)):**
  - У `EeScheduler::waitForEvent` порівняння переведено на гостьові цикли (`timerCycleDeadline < deadlineCycle`).
  - В `override_sub_002088A8` прибрано дублюючий ручний інкремент `0x0054B8EC` і перезапис `0x0054B8F8`/`0x00552B38` (нативний `0x002088A8` цього не робить).
- **Перевірка (`a9e8064c…`):**
  - `PS2RuntimeInterrupt`: **10/10 Passed**.
  - `MainMenuBenchmark` 22 с ([20261214T074005Z-ecf3f638](../logs/runs/20261214T074005Z-ecf3f638/summary.md)): **7.421 ID/с** (`p50=8.0`, `p95=8.94`, `EE frame = 83 ітерацій`, `error=0`).

## [2026-12-14] R6/VU1-prof: Профілювання 73% часу у VU1 JIT і батчинг `Path1` GIF (`6.999–8.591 ID/с`)

**Тип доказу: профіль `NFSMW_VU1_JIT_PROF=1`, контрольні прогони `MainMenuBenchmark` та юніт-тести `PS2VU1`.**

- **Профіль `NFSMW_VU1_JIT_PROF=1` ([20261214T071156Z-ca4cbef0](../logs/runs/20261214T071156Z-ca4cbef0/summary.md), [20261214T071403Z-462bd6dc](../logs/runs/20261214T071403Z-462bd6dc/summary.md)):**
  - За секунду в `MainMenu.fng`: `hits ~429k`, `cyc ~30.5M`, `exec = 613.8 мс/с`, з яких **`xg = 343.1 мс/с` (56% часу JIT!)**, `cb = 53.2 мс/с`, власне x86-64 JIT-код `~217 мс/с`.
  - Усі `111.5k` fallback'ів/с припадали на дві причини: `vf = 72.7k` (`m_activeVfWriteCount != 0u`) та `vi = 38.8k` (`m_activeViWriteCount != 0u`); `br=acc=efu=st=flg=bdg=xg=fail = 0`.
- **Реалізовані прискорення (`ps2_vu1_core.cpp`, оновлено `ps2recomp-vu1-jit.patch`, `nfs_overrides.cpp`):**
  - **Pre-stall `advanceTo` перед JIT:** коли `jb.firstVfRead[w.reg] == 0u`, `m_cycle` просувається до `w.readyCycle` перед входом у блок замість fallback'у в інтерпретатор.
  - **Блокове копіювання `progressXgkick()`:** копіювання `min(credit, remTagBytes)` одним `memcpy` замість по-16-байтної петлі + швидкий дренаж у `cb.startXgkick`.
  - **Батчинг `Path1` GIF-пакетів (`NFSMW_VU1_GIF_BATCH=1`):** об'єднання дрібних послідовних `XGKICK`-пакетів у межах `VU1Interpreter::run()` до 32 КБ на виклик `submitGifPacket` (усуває ~95 000 окремих mutex/callback викликів на секунду).
  - **Чистий VEX-128/VEX-256 (`ps2_vu1_jit.h`):** переведено SSE2-операції `X64Emitter` на VEX-128 (`emitVex0F`), прибрано `vzeroupper()` із кожної FMAC-інструкції (залишено лише перед `callAbs64` і `ret`).
  - **Зменшення `VI` та `VF` fallback'ів (`ps2_vu1_jit.h`, `ps2_vu1_core.cpp`):** додано відстеження `firstViRead[16]`/`firstViWrite[16]` та покомпонентного `firstVfRead[32][4]`/`firstVfWrite[32][4]` у `compileBlock`, підтримку `m_activeViWriteCount != 0u` на вході в JIT та `_mm_getcsr()` у `finishXgkick()`.
  - У [`nfs_overrides.cpp`](../src/nfs_overrides.cpp) за замовчуванням увімкнено `NFSMW_VU1_JIT=1`, `NFSMW_VU1_GIF_BATCH=1`, `NFSMW_GS_PIPELINED_READBACK=1`.
- **Перевірка (`430c3bc0…` / `3d1c7fc8…` / `12756c11…`):**
  - `MainMenuBenchmark` 22 с з `NFSMW_VU1_GIF_BATCH=1`: **[20261214T072023Z-60e018cf](../logs/runs/20261214T072023Z-60e018cf/summary.md)** — **8.591 ID/с** (`p50=8.487`, `p95=10.0`), після VEX-128 та `VI`-гейту **[20261214T073258Z-2a146511](../logs/runs/20261214T073258Z-2a146511/summary.md)** — **7.785 ID/с** (`p50=7.996`, `p95=8.55`, частка часу VU1 `63.8%`), після покомпонентного VF-гейту й `_mm_getcsr()` **[20261214T074431Z-310e78db](../logs/runs/20261214T074431Z-310e78db/summary.md)** — **7.161 ID/с** (`p50=7.0`, `p95=8.525`, `VU1 = 6536.28 мс / 10.000 с`, `error=0`).
  - `PS2VU1` (`NFSMW_VU1_JIT=1`): **44/50 Passed** (без регресій).

## [2026-12-14] R7: Усунення `wait_idle()` через 3-слотовий `ReadbackRing` + `Vulkan::Fence` і профіль GS

**Тип доказу: вимірювання `NFSMW_GS_GPU_PROF=1`, A/B-прогони `MainMenuBenchmark`, юніт-тести `PS2GS` (`r4-replay-verify.bin`).**

- **Базове профілювання GS перед змінами (`61ba9dfb…`, `NFSMW_VU1_JIT=1`, `NFSMW_GS_GPU_PROF=1`):**
  - Синхронний GS ([20261214T070228Z-6cc2a304](../logs/runs/20261214T070228Z-6cc2a304/summary.md)): у `MainMenu.fng` **6.782 ID/с**, `VU1 = 3498.89 мс / 5.000 с` (~70%), `gif_ms = 150–198 мс/с` (~95k викликів/с), `readback_ms = 44–49 мс/с` (`flips=7..8`); у `MW_LS_Splash.fng` (`flips=58..66`) `readback_ms = 407–438 мс/с`.
  - З `NFSMW_GS_ASYNC=1` ([20261214T070307Z-7189585d](../logs/runs/20261214T070307Z-7189585d/summary.md)): у заставці `flips=79..80`, але в `MainMenu.fng` **6.647 ID/с** (`VU1 = 4748.46 мс / 6.070 с`), бо домінує VU1/CPU, а не черга GS.
- **Реалізація R7 (`gs_parallel_backend.cpp`, патч №37 [`ps2recomp-gs-readback-ring.patch`](../patches/ps2recomp-gs-readback-ring.patch)):**
  - Замінено єдиний `readbackBuf` + `vkDev.wait_idle()` на 3-слотовий `ReadbackRing` із per-slot `Vulkan::Fence` (`vkDev.submit(cmd, &slot.fence)`), безпечним `drainReadbackRing` у `reset()` та деструкторі, і опціональним 1-кадровим перекриттям читання `NFSMW_GS_PIPELINED_READBACK=1` (вимкнено для `NFSMW_GPU_UPLOAD_DIAG=1` та тестів).
- **Перевірка (`21217718b54ce8dc4ddf1d8255617fd7e8c9033b7c5b8b8d60c93e30e1709de0`):**
  - `PS2GS` із `NFSMW_GS_REPLAY_FILE=r4-replay-verify.bin`: `GS autonomous replay matches MainMenu.fng frames 1:1` — **Passed** (`boundaries=4`, `479.85 ms/boundary`).
  - Із `NFSMW_GS_GPU_PROF=1` ([20261214T070606Z-e5560317](../logs/runs/20261214T070606Z-e5560317/summary.md)): у заставці `flips` зріс до **81–108**, `readback_ms` знизився до **167–245 мс/с** (майже вдвічі); у `MainMenu.fng` `readback_ms` знизився до **19.9–30.6 мс/с**.
  - Чистий `MainMenuBenchmark` 22 с без GPU-профайлера ([20261214T070638Z-683532b6](../logs/runs/20261214T070638Z-683532b6/summary.md)): **6.773 ID/с** (`p50=6.993`, `p95=7.595`, `p99=7.913`), `error=0`, `VU1 = 6620.26 мс / 9.020 с` (~73.4%). Це доводить, що для подальшого зростання FPS у `MainMenu.fng` головними цілями лишаються зменшення часу VU1 (~73%) та ~95k дрібних `gif_transfer` викликів (~18%), а не `readback` (<4%).

## [2026-12-08] R6: Виправлення x86-64 VU1 JIT (`ps2_vu1_jit.h`, `ps2_vu1_core.cpp`) — 7.898 ID/с і чистий 3D-рендер

**Тип доказу: аналіз коду, ізольоване поблочне порівняння з інтерпретатором, юніт-тести `PS2VU1` та контрольні прогони гри.**

- **Усунені кореневі причини в `ps2_vu1_jit.h` та `ps2_vu1_core.cpp`:**
  1. **Покомпонентне відстеження залежностей `vfReadyT[32][4]` (`ps2_vu1_jit.h`):** замінено 1D `vfReadyT[32]` на покомпонентне `vfReadyT[32][4]`; `LQ`/`LQI`/`LQD`/`MFIR` більше не створюють хибних stall'ів на регістр призначення; умову `if (p.uOp >= 0x3Cu)` обмежено лише до `ITOF*`/`FTOI*`/`ABS` (`uSp` `0x10..0x17`, `0x1D`), щоб не пропускати перевірку `uFt` на `CLIP` (`0x1F`), `OPMULA` (`0x2E`) та FMAC-to-ACC.
  2. **Вилучено хибний stall на `Q` (`ps2_vu1_jit.h`):** `MADDq`/`MULq`/`ADDq`/`SUBq`/`MSUBq` читають поточний `Q` негайно, без очікування `qReadyT`; на `qReadyT` чекають лише `WAITQ` (`0x3B`) та `DIV`/`SQRT`/`RSQRT` (`0x38..0x3A`). Перевірено ізольовано (`20261208T131303Z-9b58a453`): блок `0x1288..0x1498` збігся з інтерпретатором біт-у-біт (`jb.cycles=67 == interp`, `total dataDiffs=0`).
  3. **Таймінги `MFP` та `ERLENG` (`ps2_vu1_jit.h`):** прибрано хибний stall `MFP` (`sp == 0x64u`) на `pReadyT`; `ERLENG` (`0x73`) чекає `pReadyT - 1` (`m_efuResourceReady = latency - 1`), як у `ps2_vu1_core.cpp:1505`. Перевірено (`20261208T132203Z-4a8358ca`): розбіжність `0x0220` (`DIFF P`, `DIFF VF[4]`) зникла повністю.
  4. **Вилучено хибний `CLIP` stall та реалізовано `workingClip`/`pendingClip` (`ps2_vu1_jit.h`, `ps2_vu1_core.cpp`):** `FCGET`/`FCAND`/`FCEQ`/`FCOR` не чекають `clipReadyT`; замість одного `kStackClipVal` введено `kStackWorkingClip` (`0x2A0`) і чергу `pendingClip` (`kStackClipBase = 0x2B0`, 16 слотів, затримка 4 цикли), додано `curWorkingClip` у `cb.evalClip` та `cb.queueClip` для перенесення залишкових записів у `m_flagPipeline` наприкінці блоку.
  5. **Затриманий запис `ILW`/`ILWR` (`ps2_vu1_jit.h`):** `ILW` (`0x04`) і `ILWR` (`0x3E`) пишуть через `pendingVi` (`t + 4`) із фіксацією невичерпаних записів через `cb.queueVi`.
  6. **Безпечний дренаж перекритих `XGKICK` (`ps2_vu1_core.cpp`, `ps2_vu1_jit.h`):** прибрано тимчасову заборону входу `!m_xgkick.active` і додано `while (interp->m_xgkick.active) interp->progressXgkick();` у `cb.startXgkick`, завдяки чому послідовні `XGKICK` не обрізають попередній GS-пакет (усунено чорний корпус авто).
- **Упакування та конфігурація:** оформлено патч №36 [`ps2recomp-vu1-jit.patch`](../patches/ps2recomp-vu1-jit.patch) (перевірено `git apply --check --ignore-whitespace`), додано в [`compilar.ps1`](../scripts/compilar.ps1); у [`nfs_overrides.cpp`](../src/nfs_overrides.cpp) додано `NFSMW_AUTO_LEFT=1` і увімкнено `NFSMW_VU1_JIT=1` за замовчуванням (замість `NFSMW_VU1_AOT=1`).
- **Контрольні прогони (`61ba9dfb35ae76739f35441d334d34e0200569092582a9afbd39a4d0486c9a19`, `NFSMW_VU1_JIT=1`):**
  - `MainMenuBenchmark` 22 с ([20261208T132801Z-87ac7b0e](../logs/runs/20261208T132801Z-87ac7b0e/summary.md)): **7.898 ID/с** (`p50=7.996`, `p95=8.55`, `p99=8.91`), `79` нових ID, `0` пропущених, `error=0`; візуально чистий рендер BMW M3 GTR + гаража без артефактів.
  - `NFSMW_AUTO_LEFT=1` 22 с ([20261208T132953Z-be966990](../logs/runs/20261208T132953Z-be966990/summary.md)): **6.663 ID/с** (`p50=7.0`, `p95=7.997`, `p99=7.999`), `60` нових ID, без зависань, `error=0`.
  - Юніт-тести `PS2VU1` (`NFSMW_VU1_JIT=1`): **44/50 Passed**.

## [2026-12-07] R4: Першопричина рожевих текстур (`GIF_MODE.IMT=1` + `VIF_MSKPATH3`) та чорного екрана у вікні (`A=0xFF`)

**Тип доказу: аналіз коду, capture гри (`r4-3dmenu-main.bin`, `r4-3dmenu-eop2.bin`), BMP-дампи та візуальне підтвердження у вікні.**

- **Діагноз рожевих артефактів і чорних квадратів на мигалках:**
  - У `r4-3dmenu-main.bin` (прогін `20261207T074350Z-cf92b058`, 40 888 подій, `flip=341`, `r4-3dmenu-main-b0.bmp`) зафіксовано, що на початку кадру (`ev=7`) одним пакетом `2 408 896` Б завантажуються 234 текстури, які багаторазово перезаписують пул VRAM `0x3b20..0x3fff` (зокрема `0x3b22`, де небо на `ev=11923` очікувало `256x256` `T4`, але отримувало останнє завантаження `16x16`).
  - Аналіз `0x002080B0` (`ExecuteRenderStageQueue`) показав, що гра вмикає `GIF_MODE = 4` (`IMT=1`), запускає `sceDmaSend(GIF_CHAN)` (`0x1000A000`, `2.4 МБ` текстур у `33` групах `EOP=1`) першим, а `sceDmaSend(VIF1_CHAN)` (`0x10009000`, `2.23 МБ`) другим; усередині `VIF1` є `FLUSHA` → `MSKPATH3(0)` → `160 NOP` → `MSKPATH3(1)`. `PS2Memory::flushMaskedPath3Packets()` виливав одразу весь `2.4 МБ` буфер при першому `MSKPATH3(0)`.
- **Виправлення `IMT + MSKPATH3` (патч №28 [`ps2recomp-vif1-imt-path3-eop.patch`](../patches/ps2recomp-vif1-imt-path3-eop.patch)):**
  - У `ps2_vif1_interpreter.cpp` (`VIF_MSKPATH3(0)`) викликається `flushMaskedPath3Packets(true)`, а в `ps2_memory.cpp` при `GIF_MODE.IMT=1` випускається рівно один `EOP=1` GIF-пакет із `m_path3MaskedFifo` за кожне розмаскування (з O(1) зсувом у `front`, без переміщення 2.4 МБ буфера). Додано юніт-тест `"VIF MSKPATH3 unmask paces one EOP=1 packet under GIF_MODE.IMT"` у `ps2_memory_tests.cpp`.
  - Перевірено на `MW_LS_Splash.fng` ([20261207T080048Z-3d48b45e](../logs/runs/20261207T080048Z-3d48b45e/summary.md), `r4-3dmenu-eop-b0.bmp` — зникли чорні квадрати на мигалках і логотипі) та на 3D `MainMenu.fng` ([20261207T080151Z-f480687c](../logs/runs/20261207T080151Z-f480687c/summary.md), `r4-3dmenu-eop2-b0.bmp` `flip=390` — чисті матеріали BMW, гаража, диму й UI).
- **Діагноз чорного екрана у вікні користувача:**
  - У `r4-3dmenu-eop2.bin` центр кадрового буфера мав `RGB=(111,111,104), A=0` (ліворуч `A=72`, текст меню `A=127`). `inspect_gs_replay.py` примусово ставив `alpha=255`, тоді як `ps2_runtime.cpp:450` копіював сирий альфа-канал у `s_uploadBuffer`, а Raylib `DrawTexturePro` малював текстуру з `BLEND_ALPHA` поверх чорного фону.
- **Виправлення хост-презентації (патч №29 [`ps2recomp-host-scanout-opaque-alpha.patch`](../patches/ps2recomp-host-scanout-opaque-alpha.patch)):**
  - У `ps2_runtime.cpp` при копіюванні в `s_uploadBuffer` виставляється `A=0xFF` (`src32[x] | 0xFF000000u`), як на апаратному відеовиході PS2 CRTC.
  - Контрольний прогін [20261207T080525Z-edd7e82d](../logs/runs/20261207T080525Z-edd7e82d/summary.md) (`c686cbfb…`, 45с, `MainMenuBenchmark`): `MainMenu.fng ready` на рядку 729, 50 нових ID (`1.508 ID/с`, `p50=1.967`), `stderr error=0`; користувач візуально підтвердив чистий рендер у вікні.

## [2026-12-07] R2.5: 1:1 GPU capture & replay через збереження `RegisterState`

**Тип доказу: синтетичний тест і capture гри.**

- **Виправлення (`gs_parallel_backend.h/.cpp`, `gs_frontend.cpp`):** додано `snapshotRegisterState` та `restoreRegisterState` для збереження й відновлення внутрішнього `ParallelGS::RegisterState` у `clutSnap` файлу `GSRP` v2. Оформлено в патч №27 [`ps2recomp-gs-replay-register-state.patch`](../patches/ps2recomp-gs-replay-register-state.patch).
- **Перевірка 1:1:** новим `ps2EntryRunner.exe` (`0318e34b…`, прогін [20261207T073553Z-0d9a80ca](../logs/runs/20261207T073553Z-0d9a80ca/summary.md)) знято `nfsport/artifacts/r4-replay-verify.bin`. Прогін `ps2x_tests.exe` із `NFSMW_GS_REPLAY_FILE=r4-replay-verify.bin` дав **399 Passed / 59 Failed**, а тест `GS autonomous replay matches MainMenu.fng frames 1:1` пройшов на всіх 4 межах (`boundaries=4`, `elapsed_ms=1525.03`, `381.26 ms/boundary`, **Passed**).

## [2026-12-07] R4.3 (`uploadImageNative` chunking) та capture `MainMenu.fng`

**Тип доказу: аналіз коду, capture гри й розбір GIF-потоку.**

- **R4.3 (`gs_parallel_backend.cpp`):** прибрано маскування `qwords & 0x7FFFu` для великих `uploadImageNative` (>524 272 Б) — передача тепер розбивається на послідовні `IMAGE`-чанки по `0x7FFFu` qwords із `EOP=1` лише на останньому чанку. Збережено в патчі №26 [`ps2recomp-gs-upload-chunking.patch`](../patches/ps2recomp-gs-upload-chunking.patch).
- **Capture `MainMenu.fng`:** у прогоні [20261207T072141Z-66b50f01](../logs/runs/20261207T072141Z-66b50f01/summary.md) (`520eb0d5…`) знято `nfsport/artifacts/r4-menu-capture.bin` (11 830 766 Б, 1205 подій, 4 boundaries). У кадрі 0 (`ev=0..160`) виявлено паси постобробки (`ev=134..152`): `FRAME_1(fbp=345, psm=10 CT16S)`, завантаження LUT у `dbp=11008` (`ev=141`), вибірка `TEX0_1(tbp=11040, psm=0 CT32)` у `fbp=128` (`ev=145–147`), а у кадрі 1 (`ev=162..485`) — великі завантаження 307 200 Б (`ev=169, 339`). У `runReplayFile` через `ps2x_tests.exe` виявлено розбіжність на `boundary=0 ev=161` (144 dirty pages), оскільки `GSParallelBackend::reset()` скидає внутрішні регістри `paraLLEl-GS` і не відновлює `m_ctx[0..1]` із `GsReplayFrontendState`.

## [2026-12-07] R3.1 / R3.2 / R3.3: `GsSetCrt` → `SMODE1` PAL та порівняння raw vs forced scanout

**Тип доказу: аналіз коду, траса гри й BMP-дампи.**

- **Першопричина R3.2 (`System.cpp`):** `GsSetCrt` оновлював `gs.smode2` та `eeScheduler`, але залишав `gs.smode1 == 0`, через що `GSParallelBackend::present` примусово вмикав `CMOD_NTSC` (`512x448`). Додано запис `gs.smode1` (`CMOD_PAL=3`, `LC_ANALOG=32` для `0x03`; `CMOD_NTSC=2` для `0x02`) і прибрано тихий `CMOD_NTSC` fallback у `gs_parallel_backend.cpp`. Збережено у патчі №25 [`ps2recomp-gs-pal-smode1.patch`](../patches/ps2recomp-gs-pal-smode1.patch).
- **Діагностика raw vs forced (R3.3 / R3.4):**
  - [20261207T071728Z-03180d54](../logs/runs/20261207T071728Z-03180d54/summary.md) (`NFSMW_GS_RAW_SCANOUT=1`, `NFSMW_GPU_UPLOAD_DIAG=1`): `smode1=0x6100`, `res=512x512`, `pmode=0x8023` (обидва контури `EN1=1, EN2=1`), `df1=0x11000` (`rawPsm=2` `CT16`, `knownPsm=0` `CT32`, `ctx0=0/0`). Без `fixDispFb` (`CT16→CT32`) scanout інтерпретує 32-бітний буфер `FBP=0` як 16-бітний (вертикальні смуги, підтверджено скріншотом користувача).
  - [20261207T071803Z-4c43c44f](../logs/runs/20261207T071803Z-4c43c44f/summary.md) (`NFSMW_GS_RAW_SCANOUT=0`, `NFSMW_GPU_UPLOAD_DIAG=1`): `gpu_readback_300_t0000000263.bmp` показує чисту заставку `MW_LS_Splash.fng` (`512x512`, легкий обріз тексту знизу по краю `DH=448`), тоді як у `MainMenu.fng` (скріншот користувача) центр екрана темний, є рожеві квадрати зліва й відсутня частина UI/3D-матеріалів BMW (блокер R4).

## [2026-12-07] R1.5 / R1.6 (`run_report.py`) та R2.3 / R4.4 (`processNativePackedGIFPacketImpl`)

**Тип доказу: аналіз коду та перевірка на збережених логах.**

- **R2.3 / R4.4 (`gs_frontend.cpp`):** у `GS::processNativePackedGIFPacketImpl` запис у `s_gsReplayRecorder` (`evType=2u`) та оновлення `m_knownFramePsmByFbp` перенесено перед викликом `m_parallelBackend->gifTransfer`, видалено недосяжний мертвий CPU-цикл після `return true`. Патч [`ps2recomp-gs-gpu-only-cleanup.patch`](../patches/ps2recomp-gs-gpu-only-cleanup.patch) оновлено й перевірено `git apply --ignore-whitespace --check --reverse`; `ps2EntryRunner.exe` і `ps2x_tests.exe` перезібрано інкрементально.
- **R1.5 / R1.6 ([`run_report.py`](../scripts/run_report.py)):** додано `common_range` (`start_line..end_line`), `unreliable_attribution`, перцентилі `p50`/`p95`/`p99` для внутрішніх вікон (`present`, `vu1`, `ee_frame`), визначення `gs_backend` / `vulkan_device` окремо від OpenGL `> Renderer:` та класифікацію `stderr_severity` (`error`, `warn`, `info`, `other`).
- **Перевірка `run_report.py`:** на логах `20261207T070523Z-99ae5be3` із `--out nfsport/temp/r1-report-verify`: `GS backend — GSParallelBackend (NVIDIA GeForce RTX 4060 Laptop GPU)`, `ID/с по вікнах — p50=2.0, p95=3.0, p99=3.0`, `common_range=749..898 (unreliable_attribution=False)`, `stderr=73 (error=0, warn=32, info=41, other=0)`.

## [2026-12-07] R0a (порт GS-тестів) та R1.1 / R1.3 / R1.4 (DisplayFlip)

**Тип доказу: аналіз коду, синтетичні тести й траса гри.**

- **Порт тестів у `ps2_gs_tests.cpp`:** переведено на `gs.ReadVram` тести `GIF IMAGE`, `GIF FLG=3 (IMAGE2)`, `GIF REGLIST` (2 тести) і `GS PSMT4 host-local upload keeps position across split IMAGE packets` — усі 5 стали **Passed** на `paraLLEl-GS`. У повному 458-тестовому прогоні `ps2x_tests.exe` (`NFSMW_VU1_AOT=1`, до останньої правки PSMT4) зафіксовано **398 Passed / 60 Failed** за 1 хв 54 с (вперше пройдено всі сьюти без зависання).
- **R1.1 (`nfs_overrides.cpp`):** у `override_sub_002088A8` прибрано умову `isPerfEnabled() &&` перед `submitDisplayFlip(true, applyDisplay)` — публікація кадру тепер не залежить від `NFSMW_PERF`.
- **R1.3 / R1.4 (`gs_frontend.cpp`):** `GS::submitDisplayFlip` тепер завжди виконує `apply()` на потоці викликача (EE-потоці) під `m_stateMutex`, формує незмінний snapshot (`GSPresentationRequest`, `csrSnapshot`, `smode1Snapshot`, `knownPsmSnapshot`) і лише його передає в `m_asyncQueue` при `NFSMW_GS_ASYNC=1` (усуває dangling `applyDisplay [&]` та `applyPrivRegs(r)` із replay).
- **Патчі й збірка:** оновлено `ps2recomp-gs-gpu-only-cleanup.patch` і `ps2recomp-gs-test-shared-instance.patch` (обидва пройшли `git apply --ignore-whitespace --check --reverse`). Перезібрано `ps2EntryRunner.exe` (SHA-256 `e02a422d6d57029982f3710afe99dfe81150c6be013a6ba321b8b5a278bb1898`).
- **Контрольні прогони `e02a422d…`:**
  - [20261207T070523Z-99ae5be3](../logs/runs/20261207T070523Z-99ae5be3/summary.md) (`MainMenuBenchmark`, 25 с): меню готове на рядку 725 stdout; за 13 вікон (13.009 с) — 32 нових ID (`2.460 ID/с`), 0 пропущених, 0 без ID.
  - [20261207T070607Z-a3e709d1](../logs/runs/20261207T070607Z-a3e709d1/summary.md) (`NFSMW_PERF=0`, 25 с): завершено за `time_limit` без збоїв.

## [2026-12-07] R0a: усунення зависання тестів і зачистка `m_backend` у `gs_frontend.cpp`

**Тип доказу: аналіз коду, синтетичні тести й траса гри.**

- **Причина зависання `ps2x_tests.exe`:** кожен із 56 локальних `GS gs; gs.init(...)` у `ps2_gs_tests.cpp` створював окремий `Vulkan::Context` + `Vulkan::Device` + `paraLLEl-GS` (~2,4 GiB slab), через що прогін зупинявся в районі 45-го тесту. Переведення на спільний `getSharedTestGs(...)` скоротило прогін усього сьюту до ~13–15 с.
- **Виправлення `gs_frontend.cpp`:** прибрано 76 залишкових посилань на `m_backend` / `GSCpuBackend` (`gs_frontend.h` не змінювався, щоб уникнути перекомпіляції 20 542 файлів `generado/`). У `GS::writeRegister` для `m_parallelBackend` відновлено оновлення `m_privRegs->siglblid` та `m_privRegs->csr` для `GS_REG_SIGNAL`, `GS_REG_FINISH` (із `flush()`) і `GS_REG_LABEL`.
- **Патчі й збірка:** додано тематичні патчі №23 `ps2recomp-gs-gpu-only-cleanup.patch` і №24 `ps2recomp-gs-test-shared-instance.patch` у `patches/` і `compilar.ps1` (обидва пройшли `git apply --ignore-whitespace --check --reverse` на базі 22 попередніх патчів). Інкрементальна збірка в `nfsport/temp/r0a-build-z7` дала `ps2EntryRunner.exe` (SHA-256 `0c18b9d4a33c237a3aa2431ab5ebd97d510475ecadd70c864634b17be17d39af`).
- **Перевірка тестів (`ps2x_tests.exe`, `NFSMW_VU1_AOT=1`):** **81 Passed / 36 Failed**. Тест `GS SIGNAL and FINISH set CSR bits that clear by CSR write-one acknowledge` перейшов у `Passed`. Переведення тесту `FBA forces the framebuffer alpha high bit on CT32 writes` з прямого читання `vram.data()` на `gs.ReadVram`/`gs.WriteVram` також дало `Passed` на `paraLLEl-GS`. Із 36 відмов: 1 — `VU random helpers...`, 1 — `GS autonomous replay` (проти старого `gs-replay-menu.bin`), 34 — тести `ps2_gs_tests.cpp`, які ще читають CPU `vram.data()`, тестують видалені CPU-методи (`clearFramebufferContext`, `consumeLocalToHostBytes`, `GetTransferSnapshot`, `GS texture page buffer`) або `GIF PACKED A+D DISPFB1/2` / `display flip IDs`.
- **Контрольний прогін:** [20261207T065220Z-9fde5d57](../logs/runs/20261207T065220Z-9fde5d57/summary.md) (`0c18b9d4…`, 25 с, `MainMenuBenchmark`): меню готове на рядку 721 stdout; за 10 вікон (10.006 с) — 600 викликів показу, 27 нових ID (2.698 ID/с), 14 змін пікселів, 0 пропущених ID, 0 показів без ID.

## [2026-12-06] Підготовка скілу та MCP для Antigravity

**Доповнення — локальна адаптація скілу:** у `../../ps2-recomp-Agent-SKILL/SKILL.md` і релевантних довідниках узгоджено пріоритет інструкцій користувача та `AGENTS.md`, PowerShell-only, межі сесії, фактичні шляхи порту, MSVC/Ninja, заборону прямого сканування generated/runner та збереження документації. Код порту й конфігурації збірки не змінювали. Це зміни в окремому сторонньому локальному репозиторії скілу, не у складі Git репозиторію порту.

**Тип доказу: перевірка конфігурації та синтетична MCP-перевірка.** Створено стан `../../PS2_PROJECT_STATE.md` за шаблоном скілу, з посиланнями на чинні документи й правилами цього проєкту. Код порту, конфігурацію гри та збірку не змінювали; гру й тести порту не запускали.

GhydraMCP `e944495e2b8a9c9252c821fcef8a04cf751328e4` зібрано під Ghidra 12.2 після локальної зміни стороннього `tools/GhydraMCP/.../StructService.java`: API `remove(struct, monitor)` замінено на наявний у 12.2 `remove(struct)`. Збірка Maven пройшла з `-DskipTests`; розширення розпаковано до `nfsport/ghidra-tools/ghidra_12.2_PUBLIC/Ghidra/Extensions/Ghydra`. У власному Python venv `mcp==1.6.0` потребував `pydantic==2.12.5`. Окремий MCP-клієнт виконав initialize/list_tools: 68 інструментів Ghydra та 30 PCSX2-MCP (готовий пакет v1.0.0). Це **не** перевірка живого з'єднання з Ghidra чи PCSX2 і не перевірка в Antigravity.

За явним дозволом користувача порожній `C:/Users/ayare/.gemini/antigravity/mcp_config.json` заповнено двома мостами; підготовлена копія в `nfsport/temp/antigravity-mcp-config.prepared.json`. Потрібні перезапуск Antigravity, активація/перевірка плагіна у відкритому CodeBrowser з PAL ELF і окремий запуск PCSX2 DebugServer для наскрізної перевірки.

Новий план замінює стару безумовну ціль «50 нових кадрів/с»: спочатку виміряти ритм конкретної PAL-сцени. Лічильник present, pixel changes і кількість полів не є FPS гри.

## [2026-12-04] Аудит документації, коду, прогонів і зовнішніх аналогів

**Обсяг:** аналіз коду та наявних артефактів; нову гру, збірку, GS/VU replay і тести в цій сесії не запускали. Runtime/генератор/funcmap не змінювали. `query_func.py`, `find_memory_refs.py` використано за правилами; останній перебудував власний memory-index. SHA шести входів callgraph manifest збігаються; повний hash усієї generated C++ колекції заново не перевірявся. Нового Ghidra reanalysis не було.

### Ідентичність дослідженого стану

- ELF із маніфестів: `1b27fc7cd80e2e3fb13e7673c9d1711c8e446b906efc8b110d7afccc805f4abc`.
- Поточний `nfsport/clean-recomp-check/out/build/ps2xRuntime/ps2EntryRunner.exe`, SHA перевірено 04.12: `4929158ac32a69f08109007f2c121a6d36e4dea8ba54be031f804e3595ad018e`.
- HEAD локального зміненого runtime: `e5636981a1c9de368f6b71e819c3dc188dfedbf4`; paraLLEl-GS HEAD: `cc6184af7e0c03da603045ca371ffa5dae9b0655`.
- `common.ps1:14` декларує інший pin `c5a9d02573410a2085a4b4b831b0b68ba3515440`. `compilar.ps1` має 18 ordered patches; існуючий AOT patch не включений, а extra-patch guard забороняє такий стан. Vulkan `.cpp/.h` — untracked у RT; CMake лінкує абсолютні локальні `.lib`. **Аналіз коду:** історичне clean-build твердження не поширюється на поточну збірку.
- До початку редагування вже були користувацькі зміни STATUS/CURRENT_ISSUE/ROADMAP, `compile_vu1.py` і `scripts/tests/`. Документаційний baseline збережено в `nfsport/documentation-baseline-20261204/`; кодові зміни залишено.

### Новіші прогони, яких бракувало в резюме

**Тип доказу: збережені траси гри**, повторно прочитані 04.12. У всіх шести нижче Release, parallel GS, AOT=1, manual=1, PERF/menu hold; ELF однаковий. Номери рядків — відібрані `present` вікна `stdout.log`; повні flags/SHA — у manifest кожної папки.

| Run / EXE | Menu ready | Вікна stdout | ID / секунди | ID/с |
|---|---:|---:|---:|---:|
| [134022-db205f5f](../logs/runs/20261203T134022Z-db205f5f/manifest.json), `2c6d5492…` | 703 | 731–1302 | 153 / 33,017 | 4,634 |
| [134120-867db4d3](../logs/runs/20261203T134120Z-867db4d3/manifest.json), `4929158a…` | 708 | 738–1289 | 145 / 33,031 | 4,390 |
| [134344-b76e7658](../logs/runs/20261203T134344Z-b76e7658/manifest.json), `4929158a…` | 714 | 742–1318 | 158 / 33,018 | 4,785 |
| [134447-b709616c](../logs/runs/20261203T134447Z-b709616c/manifest.json), `2c6d5492…` | 699 | 730–1276 | 145 / 33,001 | 4,394 |
| [134700-1a3a1d2d](../logs/runs/20261203T134700Z-1a3a1d2d/manifest.json), `2c6d5492…` | 707 | 735–1297 | 151 / 33,003 | 4,575 |
| [134757-e5125a79](../logs/runs/20261203T134757Z-e5125a79/manifest.json), `4929158a…` | 709 | 741–1300 | 149 / 33,028 | 4,511 |

**Висновок:** діапазони перекриваються; стабільний виграш нового AOT не доведений. Це порівняння двох EXE на GPU, не CPU проти GPU. Поточний EXE і код містять ERLENG/MFP; не починати повторно старе завдання «реалізувати 0x0220» без перевірки нового профілю.

Додатково: [133908-42a0a54d](../logs/runs/20261203T133908Z-42a0a54d/manifest.json) на `4929158a…`, AOT=0/manual=1: 111 ID / 33,018 с, stdout 736–1213. [133756-a7f911eb](../logs/runs/20261203T133756Z-a7f911eb/manifest.json) з профілем і miss sampling: 138 ID / 32,053 с, stdout 857–2623; фінальні sampled guards L2638–2661. Ці різні режими не об'єднувати в чисту серію.

Старий [092817-7bd59b58](../logs/runs/20261203T092817Z-7bd59b58/report.json) належить EXE `2c66c13c…`: 99 ID / 29,185 с, menu ready L715, present L740–1156. Тому **3,392 ID/с не є актуальним єдиним baseline**.

**Уточнення історичного тексту:** `run_report.py:64–79` пропускає boot і перше post-ready вікно; твердження старих записів про включення boot у всі summary неправильне. Це перевірено також у report.json зазначених runs. Водночас VU/EE/present мають різні знаменники, а кумулятивні sampled counters потребують віднімання стартового snapshot.

### Синтетичні тести: наявні логи, не новий запуск

[erleng-mfp-aot0-final.log](../../nfsport/compiler-temp/erleng-mfp-aot0-final.log) і [aot1-final.log](../../nfsport/compiler-temp/erleng-mfp-aot1-final.log), L597–599: **452 Passed / 462 / 10 Failed**. L532–535: entry `0220`, бюджети 60/61/65; AOT=1 має hits 0/1/1 і той самий state/data hash як AOT=0; оброблено 32/32 replay samples. Це обмежена еквівалентність інтерпретатору, не апаратна точність PS2.

Відмови: VU random helper formatting (L22), texture-page/TEXFLUSH (L133), чотири host-presentation cases (L151/152–162), два VIF DIRECT IMAGE continuation (L216/218), SifInitRpc (L452), JR VI visibility (L521). Перші сім графічних/VIF відмов і VU JR релевантні задачі. Не називати їх автоматично «відомими upstream і неважливими». Старі 451/462 збережені в історії.

### Виявлені межі ризику в коді

**Аналіз коду, ще не причина конкретного дефекту гри:**

1. `nfs_overrides.cpp:3086`: PERF змінює шлях фіксації кадру. Три overrides пишуть VBlank поряд із нативним `0x002085A0`; `find_memory_refs.py` підтвердив 18 посилань на `0x0054B8EC`, зокрема writer guest PC `0x002085BC`.
2. `gs_parallel_backend.cpp:369–414`: NTSC fallback, CT16→CT32 підміна, progressive/anti-blur і field із tick. Усі потребують PAL replay, не механічного перемикання.
3. `present:460`: device-wide wait, потім CPU copy і host upload. Його частку в новому live critical path ще треба виміряти.
4. `gs_frontend.cpp:1492–1495`: fast packed GPU return перед recorder `:1525`, на відміну від raw/native IMAGE. Повноту GPU capture треба виправити/перевірити перед використанням як еталона.
5. `gifTransfer:250–257`, `uploadImageNative:310–317`: один parser path, padding і NLOOP mask — перевірити контракт/фрагментацію/розмір synthetic тестом; досяжність дефекту у грі ще не доведена.
6. `GSPresentationRequest` не містить CSR/SMODE1; вони читаються окремо при present. `PresentationFrame` не володіє GPU image/fence — перешкода для коректного async presenter.

7. Наявна opt-in async-черга (`gs_frontend.cpp:190/275`) має owned byte payload і limits, але `submitDisplayFlip:824` копіює reference-capturing `applyDisplay` з wrapper `:3080`; worker викликає guest function через callback `:387`. Латентний lifetime/shared-context ризик при async, не встановлена причина поточних runs без async. Пошук аналогічного `flipApply`/`submitDisplayFlip` виконано в overrides, patches, локальному GS runtime й базовому PS2Recomp; повний аудит усіх типів callbacks ще R1/R8.

Точні залежності, рядки, порядок змін і критерії — [ROADMAP](ROADMAP.md). Зовнішні джерела підтвердили практичні підходи: повний GS dump, тестування CLUT/feedback, fenced readback ring, VU state contracts; див. [RESEARCH_EXAMPLES](RESEARCH_EXAMPLES.md).

### Зміни документації

Старі експериментальні записи збережено в [архіві STATUS до 03.12](archive/STATUS_THROUGH_20261203.md). Поточні STATUS/CURRENT_ISSUE/ROADMAP розділяють докази, блокери й дії. Виправлено застарілий опис GPU/VU/RAM, готовності replay та clean build; скорочено повтори. Обов'язкові AGENTS точки входу залишено. У цій сесії не заявлено виправлення рендера чи досягнення PAL FPS.

### Перевірка документаційної зміни

Перевірено 11 активних MD (README, 9 docs, patches README): відсутніх локальних цілей і внутрішніх anchors — 0; git diff --check пройшов. Історичний STATUS машинно звірено з baseline: увесь попередній текст збережено, змінені лише відносні links і додане попередження архіву. Обсяг 9 активних docs скоротився приблизно на 76% (історія враховується окремо). Обов'язкові точки входу AGENTS збережені; додатковий великий план-файл не створювався.

## [2026-12-04] Виконання R0: відтворювана ізольована збірка Vulkan + AOT

**Зміни:**
- [common.ps1](../scripts/common.ps1): оновлено `$PS2RecompCommit = e5636981a1c9de368f6b71e819c3dc188dfedbf4`, додано `$ParallelGSCommit = cc6184af7e0c03da603045ca371ffa5dae9b0655`, `Get-NativeGit`, `Get-ParallelGSDir`; `Enter-VsEnvironment` переведено на чистий PowerShell без `cmd.exe` і без COM, `TEMP/TMP` перенаправлено в `nfsport/temp/build-tmp`.
- [patches/](../patches/README.md): актуалізовано `ps2recomp-vu1-aot-menu.patch` (№19), додано `ps2recomp-vif1-direct-profile.patch` (№20) та `ps2recomp-gs-parallel-backend.patch` (№21) із конфігурованими `NFSMW_PARALLEL_GS_ROOT` / `NFSMW_PARALLEL_GS_BUILD_DIR` замість абсолютних шляхів у CMake.
- [compilar.ps1](../scripts/compilar.ps1): додано перевірку `git rev-parse HEAD == $PS2RecompCommit`, явний порядок 21 патча (з маркером `.nfsmw_applied_patches`), автоматичну генерацію `ps2_vu1_aot_menu.inc` через `compile_vu1.py` та `-DCMAKE_MSVC_DEBUG_INFORMATION_FORMAT=Embedded` (`/Z7`).
- [ejecutar.ps1](../scripts/ejecutar.ps1): додано `-ExePath`, перевірку існування й SHA-256 та вимогу однозначного кандидата без `-ExePath` (збережено з UTF-8 BOM для PowerShell 5.1).

**Перевірка (ізольована збірка з нуля в `nfsport/temp/r0-verify`):**
- Зібрано `ps2EntryRunner.exe` (`f7a56532c8a8716100a38ba681286316179f923d13439557f1c296f963ecd5b6`) з чистого `PS2Recomp` `e5636981` + 21 патч + `parallel-gs` (`build-md`).
- Тести `ps2x_tests.exe` (з директорії `ps2xTest`, `NFSMW_VU1_AOT=1`): **452 Passed / 462 / 10 Failed** — ідентично попереднім final logs.
- Контрольний прогін [20261204T094340Z-c864c359](../logs/runs/20261204T094340Z-c864c359/summary.md) (25 с, Vulkan `paraLLEl-GS`, `AOT=1`, `HOT_BLOCKS=1`): меню готове на рядку 717 stdout; за 11 вікон (11.025 с) — 39 нових ID (3.537 ID/с, 0 пропущених, 0 без ID).

## [2026-12-04] Рішення GPU-only і план очищення

За прямою вказівкою користувача CPU GS більше не є підтримуваною ціллю. ROADMAP доповнено R0a: видалення CPU backend/fallback/патчів/специфічних тестів, перенесення спільних перевірок, єдина структура build/runtime/artifacts та перевірене очищення дублікатів. Майбутні A/B — GPU baseline/candidate; незалежний еталон — зовнішній PCSX2/dumps. Старі CPU цифри лишаються історичними доказами. Тип зміни: план/документація; фізичного видалення або нової збірки не виконано.

## [2026-12-04] Перевірка свіжого upstream PS2Recomp

Тип доказу: live GitHub API + локальний аналіз коду, без pull/merge/build/game run. API compare `e5636981...ccc1655f` повернув ahead=1, 90 files; main HEAD `ccc1655f4fe015b1615eb1a5d63e15acf6d69561`, 24.11.2026. Кешована web commits page відставала, тому висновок спирається на прямий API. Наш common.ps1 тепер pin `e5636981…`; нові записи R0 в CURRENT_ISSUE враховано.

- [Merged #359](https://github.com/ran-j/PS2Recomp/pull/359): великий пакет IOP/SDK, presentation snapshots, discovery/resume/delay slots, audio й CPU GS optimizations. Для GPU-only потрібне вибіркове зіставлення з нашими patches; один squash не означає малу зміну. Сумісність 90 файлів із нашим patch chain ще не перевірена.
- [Open #446](https://github.com/ran-j/PS2Recomp/pull/446): автор повідомляє MSVC build failure нового main через GCC attributes у GS source, пропонує portable macros. Навіть без CPU renderer перевірити спільний ps2_gs_memory.cpp. Це зовнішній звіт, локально новий main не збирали.
- [Open #411](https://github.com/ran-j/PS2Recomp/pull/411): unmasked FINISH/SIGNAL → scheduler → EE INTC cause 0; пріоритетний кандидат для R8. У дослідженому локальному GS header/scheduler немає setInterruptCallback/GsInterrupt. Адаптувати до GPU command ordering/completion, не копіювати CPU writeRegister hook сліпо.
- [Open #437](https://github.com/ran-j/PS2Recomp/pull/437): wrap MPG по micro memory; локальний VIF0 MPG на рядках 180+ обрізає копію на кінці пам'яті. Кандидат R6 з перевіркою VU0/VU1 та markCodeModified/AOT invalidation.
- [Open #445](https://github.com/ran-j/PS2Recomp/pull/445): MOVZ/MOVN low64 зі збереженням upper64, special_translator.cpp; кандидат незалежного ISA тесту і наступної регенерації EE, не доведена причина поточного артефакту MW.
- [Open #418](https://github.com/ran-j/PS2Recomp/pull/418): JR/JALR current VI; у нас уже є такий runtime fix у ps2recomp-vu1-lower-jr-hazard.patch. PR також виправляє старе очікування тесту JR — перевірити його замість повторного внесення того самого runtime fix.

Рекомендація: залишити робочий pin до ізольованого compatibility audit; спочатку розглянути #411/#437/#445, узгодити JR test із #418. Звичайний pull main не включає відкриті PR і не є готовим виправленням Vulkan/FPS. Жодної заяви про виграш на грі без локального тесту.

## [2026-12-04] R0a: перевірка незавершеного GPU-only кандидата

**Аналіз коду та перевірка застосування патчів.** У наявному незакоміченому стані `ps2recomp-gs-cpu-opt.patch` вилучено з диска і списку, а `ps2recomp-gs-parallel-backend.patch` змінено. Підготовлено незалежне дерево `nfsport/temp/r0a-source-audit` через `git archive` з `e5636981a1c9de368f6b71e819c3dc188dfedbf4`; усі **20** патчів із поточного ordered list послідовно застосувалися з `git apply --ignore-whitespace`. Це не перевірка збірки, правильності виконання або повноти втраченої спільної логіки.

У підготовленому дереві CPU source і `ps2xTest/gs_cache` залишаються, хоча основний `ps2_runtime` більше не компілює `gs_cpu_backend.cpp`, а CMake не підключає `gs_cache`. Frontend зберігає гілки `m_backend`; є перевірка типу Vulkan CPU device. Потрібні класифікація спільних тестів, перевірка поведінки, очищення й відтворювана збірка до визнання R0a завершеним. Історичні 21 патч / 452 із 462 / `f7a56532…` не характеризують поточний кандидат.

**Спроба збірки:** ізольований CMake configure з локальними залежностями в `nfsport/temp/r0a-build-audit` не завершився та був перерваний; компіляцію, тестування та гру не запускали. Local `git clone` невдало викликав MSYS `sh` із помилкою `NtCreateDirectoryObject`; безпечним обхідним способом читання вихідного стану був `git archive`. `nfsport/clean-recomp-check` має недоступне посилання на Git worktree metadata, тому його dirty state не перевірено через Git; нічого з нього не видалено.

**Захист від застарілих патчів:** `compilar.ps1` тепер записує ім'я та SHA-256 кожного патча і зупиняється при зміненому вмісті, вилученому патчі або старому маркері лише з іменами. Для старого підготовленого дерева потрібне нове ізольоване дерево; маркер із SHA сам по собі не доводить відсутності сторонніх змін runtime. Синтетично перевірено парсер PowerShell, прийняття коректного маркера і відхилення старого та вилученого запису; повний pipeline не запускався. `git diff --check` вказав trailing whitespace у раніше зміненому `ps2recomp-vu1-aot-menu.patch`.

## [2026-12-04] Повторна спроба збірки R0a

Окремий configure MSVC/Ninja із локальними FetchContent sources повторно дійшов до завершення повідомлень libdwarf (Install prefix), але не завершився; перервано. Кеш не створено, компіляцію і RecordRun не виконано. Артефакти: `nfsport/temp/r0a-source-audit` і `nfsport/temp/r0a-build-audit`. Наступна діагностика — CMake trace після libdwarf/FetchContent rabbitizer; попередній EXE не видавати за поточну збірку.

## [2026-12-04] CMake/Ninja та заборона cmd.exe

Аналіз згенерованого файлу `nfsport/temp/r0a-build-audit/CMakeFiles/CMakeScratch/TryCompile-1e3o36/CMakeFiles/rules.ninja` показав, що правило C_EXECUTABLE_LINKER викликає `C:\WINDOWS\system32\cmd.exe /C`. Раніше запуск CMake/Ninja міг неявно викликати cmd.exe, попри PowerShell-команди агента; процес зупинено після виявлення. Самі cl і ninja відповідають на version/help. Подальшу збірку через цей generator зупинено до реалізації і перевірки конвеєра без cmd.exe; завершення configure, build і прогону не підтверджено.

## [2026-12-04] Спроба збірки GPU-only кандидата

Користувач дозволив внутрішній виклик cmd.exe інструментами CMake/Ninja; зовнішні команди запускаються через PowerShell. Попередні конфігурації були перервані передчасно: завершена конфігурація в `nfsport/temp/r0a-build-z7` тривала близько 66 с. Один окремий запуск виявив MSVC C1902; наступний configure з /Z7 пройшов. Залежності FetchContent взято з попередньої збірки. FFmpeg zip із попереднього дерева, SHA-256 `b985887dbca8c0a9a4c47f9d2bac7ec3ab994335b1b7fe7000bdb1dcd772ac68`, повторно використано через URL_HASH лише в ізольованому CMakeLists; це не перевірка повністю автономного pipeline. Код гри скопійовано з попереднього підготовленого runner, не регенеровано.

Компіляція ps2_runtime пройшла; ps2x_tests спершу зупинився на двох залишкових CPU FastMode tests, які використовували видалену PageTableZ32. Вилучено два специфічні тести з GPU-патча; перевірки Z24, depth comparison і alpha blend потрібні у GPU fixtures. Патч перевірено git apply --check --reverse на підготовленому дереві. Обидві цілі збираються повторно; результат і прогін ще не підтверджені. В ізольоване дерево вручну додано include path для runner, як у compilar.ps1. Історичний GPU frame dump: поточний gs_parallel_backend.cpp має NFSMW_GPU_FRAME_DUMP_DIR для BMP; потрібні фактичний прогін і перевірка збереження.

Для BMP у поточному коді потрібно одночасно задати `NFSMW_GPU_UPLOAD_DIAG=1` і `NFSMW_GPU_FRAME_DUMP_DIR`; capture має запускатися окремо від заміру продуктивності. Наявність коду ще не є перевіркою запису файлу.

Побажання користувача: надалі підтримувати одне активне дерево та одну збірку і використовувати вже підготовлені напрацювання. Поточну перевірку завершити, унікальні зміни й докази зберегти перед об'єднанням і видаленням дублікатів за правилами R0a.

### Результат першого кандидата R0a

Ізольовано скомпоновано `ps2EntryRunner.exe` SHA-256 `2fa7ebe8d4067b71c9bee10ae8cd90897228a1bd63e842028aad97450d0e15bb` і `ps2x_tests.exe`. Для компонування видалено лише CPU histogram callbacks із GS frontend окремим `ps2recomp-gs-remove-cpu-hist.patch`; обидва актуальні GS patches пройшли reverse apply check. Попередні 20 патчів і новий патч окремо перевірено, повний pipeline після змін ще не запущено.

Тест AOT=1 (`nfsport/temp/r0a-gpu-tests.log`) перервано після тривалого очікування на GS T4HL; до того є численні failures, включно з тестами, що читають CPU shadow, і помилкою cwd. Повний підсумок невідомий; CPU shadow не вважати GPU VRAM oracle.

[35-секундний прогін](../logs/runs/20261204T143605Z-a55b6897/summary.md) і [90-секундний із GPU upload діагностикою](../logs/runs/20261204T143655Z-60d96fa4/summary.md): меню не підтверджене, окремі ранні BMP збережено у `nfsport/artifacts/r0a-gpu-frames`; кадр 004 чорний. В обох періодах RTX 4060, завершення за лімітом. 90-секундний лог: loading_boot L229–233, StoreRaceList DONE L1366, vault L1368; останні профільні PC 0x00153680 / 0x002B3E58. Старий baseline `20261204T094340Z-c864c359` має ту ж межу race/vault L257–259 та Loading.fng L267, menu L717. Причина і перша невірна подія не встановлені.

**Важливе уточнення:** у цього кандидата `PS2X_ENABLE_RUNTIME_LOGS=ON`, тоді як у baseline OFF. Це можливий фактор швидкості, тому 90 секунд не доводять регресію GPU-only. Запущено перезбірку в тому ж дереві з усіма трьома log flags OFF; порівняти після завершення. Діагностичний BMP capture не використовувати як тест продуктивності.

### GPU-only: усунення чорного кадру

**Доказ і виправлення:** із flags OFF EXE `5655124382bdfe16d6479757fb8b8b96086efcc68f4a0b6272aeb4b6cacdbec1` досяг MainMenu у [151645-fca67d0a](../logs/runs/20261204T151645Z-fca67d0a/summary.md), але 0 pixel changes. У [capture 151743-b4a3fbac](../logs/runs/20261204T151743Z-b4a3fbac/stdout.log) L846 menu ready, L891/L1166 GPU readback: tick=0, SMODE2=0, 640x224; BMP `nfsport/artifacts/r0a-gpu-frames-release/gpu_readback_360_t0000000000.bmp` чорний. Аналіз коду: `submitDisplayFlipImpl` заповнював presentation request лише за наявності `m_backend`, який у GPU-only null. `ps2recomp-gs-presentation-request.patch` формує snapshot для обох backend; reverse apply check пройшов.

Після інкрементальної збірки EXE `5e5ee1cc085fd0ee6c29552800359451748aaf4902ed83d67c295ab0d7774ae3` [151930-bd0e85f9](../logs/runs/20261204T151930Z-bd0e85f9/summary.md) дійшов до меню L852; GPU diag L891/L1122: tick 265/281, SMODE2=1, 512x448; BMP `nfsport/artifacts/r0a-gpu-frames-snapshot/gpu_readback_360_t0000000281.bmp` показує меню й артефакти. Це доказ виправлення порожнього snapshot, не доказ точності PAL. Без діагностичного capture [152023-53ddf57a](../logs/runs/20261204T152023Z-53ddf57a/summary.md) — меню L713, 134 ID / 33.010 с = 4.059 ID/с, 67 змін пікселів; це один вимір, не acceptance performance. Повна відповідність patch chain і перенесення CPU tests потребують роботи.

Повтор suite після виправлення у cwd `nfsport/temp/r0a-source-audit/ps2xTest` (`nfsport/temp/r0a-snapshot-tests.log`, AOT=1) знову зупинився без нового виводу після назви GS T4HL upload; через понад хвилину перервано. Завершеного підсумку немає, а точне місце зависання в тесті не трасовано. Це окремий blocker, а не доказ що сам GPU upload у грі несправний.

## [2026-12-23] Завершення Pack 04 (`SNDDRV` / `Snd::Dma` / AEMS / 50 Hz `EeScheduler`)

- **Діагностика падіння FPS і повільного запуску:** виявлено, що хостовий `sleep_for` у `eDisplayFrame` (`override_sub_002088A8`) не зараховував цикли `EeScheduler`, через що `VBlankStart` і `SNDDRV_thread` (`T4`) просідали до ~1 Hz під час `Loading.fng`. Додано `accountCycles(5898240u)` у `override_sub_002088A8` — запуск до `MainMenu.fng` повернувся до ~7–10 с (`p50=30.0 ID/s` у `20261223T071153Z-6bfc762d`).
- **Виправлення `SNDPLATFORM_restore` (`0x0046A840`):** `eeCheckpointDueSlow` блокує витіснення при `t_guestBranchDepth > 0`, тому цикл очікування на `T1` (`0x0046A8C0..0x0046A8D0`) не віддавав керування `T4`. Додано `runtime->eeWaitVSyncTicks(1u, callerRa)` в `override_sub_00462E20` при `callerRa == 0x0046A8C8u` — `5BEE80` нативно тікає, `SNDPLATFORM_restore` завершується, `SndDriver_IsIdle` нативно скидає `0x005BEC60=0`, і `QuickGame::IsStateDone` доходить до `qgState=6 (audio=1)` без `SNDI_gettag`/`Csis`-помилок (`20261223T070742Z-a089c4c4`, `20261223T071153Z-6bfc762d`).
- **Патчі:** оформлено `ps2recomp-snddrv-vblank-tick.patch`, `ps2recomp-r5900-dynamic-interp.patch` і `ps2recomp-r5900-fpu-cvt-ws.patch` та додано в `compilar.ps1`. `pack-04` перенесено в `docs/packs/archive/`.
- **Наступне (`pack-03`):** проаналізувати зупинку в `QuickGame` `qgState=6` після `CommitAssets #2` (логіка `0x003FED48`, відновлення потоку `T7` у динамічному коді AEMS `0x00BA74E8`, невалідні інструкції `0x00D8BA78`/`0x00DA90C0`).

## [2026-12-28] Pack 03: Виправлення `0xC00000FD` Stack Overflow та райдужних текстур у `Quick Race` (`InGame`)

- **Виправлено `0xC00000FD` (Host Stack Overflow, 8 MiB) у `Quick Race`:**
  - Трасування `[FULL-STACK]` (`20261228T144852Z-0cb2effb`) та `[DEPTH-JUMP-43693C]` (`20261228T145528Z-a9442a42`) показали рекурсивний ріст хостового стеку (`+8..+13` рівнів на кадр, до `depth=375 / 8059 KB`) через `override_sub_0015C2E0` (`bList::Sort`).
  - Першопричина: у `override_sub_0015C2E0` (та ще у 2 оверрайдах: `0x0049B950`, `0x0015BA64`) перед `dispatchGuestBranch` не встановлювався регістр `$ra` (`setRegU32(ctx, 31, retPc)`), через що функція порівняння (`0x0038FD40`, `0x00327CB0`, `0x001F20E8`) поверталася на старий `$ra` (`0x00313800` у головному циклі).
  - Виправлено всі 4 виклики `dispatchGuestBranch` у `nfs-mw-pc/src/nfs_overrides.cpp`. Верифіковано у прогонах `20261228T145827Z-2fd546bb` (60 с, `exit code 0`) та `20261228T150426Z-497fdb13` (70 с, `exit code 0`, `FE::Update #1470`, 0 `[HOST-STACK]` / `[DEPTH-JUMP]`).
- **Виправлено райдужні текстури в `Quick Race` (`InGame`):**
  - Синхронний тест (`20261228T141604Z-41d9798e` з `NFSMW_GS_ASYNC=0`, `NFSMW_VU1_GIF_BATCH=0`) підтвердив, що артефакти не залежать від асинхронності GS/VU1.
  - Аудит `GS-BAD` (`20261228T145147Z-594d4555`) та `DMA-ORDER` (`20261228T150011Z-aed9cd82`) виявив, що в `m_path3MaskedFifo` накопичувалося `51–53` застарілих кадри (по ~3.6 МБ), через що `VIF1` малював поточну геометрію з текстурами/палітрами давніших кадрів (`staleTbp=2156`, `badCbpDpsm=181..522`).
  - У `ps2_memory.cpp` (`submitGifPacket(GifPathId::Path3)`) та `ps2recomp-vif1-imt-path3-eop.patch` додано скидання застарілих буферів `m_path3MaskedFifo` при надходженні нового великого (`>64 KiB`) кадрового `Path3` DMA.
  - Верифікація (`20261228T150211Z-b2e387f2`): на `f=1250` `staleTbp=0`, `badCbpDpsm=0`, `missingCbp=0`; кадр `gpu_readback_1260` (Lexus IS300, оточення, дорога, тіні) рендериться без артефактів.
- **Відкриті задачі `pack-03`:**
  - Зависання на `0 FPS` під час їзди вперед (`20261229T124644Z-bd8bd1a9` з `NFSMW_TEST_DRIVE=1` + `NFSMW_HANG_WATCHDOG=1`): `[HANG-WATCHDOG]` зафіксував повну зупинку на `liveTgt=0x002088A8` (`liveSrc=0x0020DAFC`, `dispCnt=46379026`, `dma=3161`, `id=1 status=0`).
  - Відсутній HUD у гонці (`FE::Update` у `flowState=6` має `scr=[0x00000000, 0x00000000, 0x00000000]`).
  - Автомобілі зникають/пізніше провантажуються після вступної заставки при старті гонки (спостереження користувача).


## [2026-12-29] Pack 03: Виправлення `0 FPS` зависання під час їзди та діагностика HUD

- **Виправлено `0 FPS` фриз під час їзди в `Quick Race`:**
  - Поетапне профілювання `[HANG-WATCHDOG]` (`20261229T125608Z-f49293fb`, `20261229T130049Z-1ff3590f`, `20261229T130426Z-a561ed5a`, `20261229T130650Z-0d900e1d`, `20261229T131121Z-b4ab5302`, `20261229T132013Z-09a175ca`) показало, що вкладений потік `gifWorker` у `GSParallelBackend` (`gs_parallel_backend.cpp`) накопичував 1.8–2.9 МБ у `pendingGif` і застрягав у `GSInterface::gif_transfer()`, блокуючи `gs_async_worker` у `drainGifWorker()` та головний потік у `VRAMView` (`0x002088A8`).
  - Додатково у `parallel-gs` (`gs/gs_interface.cpp`, експортовано у `patches/parallel-gs-gif-transfer-bounds.patch`) виправлено розрахунок `nloops_to_run` в `optimized_draw_handler`: використано `(size - i) / nreg` з перевіркою `(size - i) >= nreg` замість `size / nreg` (захист від OOB-читання та 0-крокового циклу).
  - Вимкнено вкладений `gifWorker` за замовчуванням (`asyncGifEnabled = false` у `gs_parallel_backend.cpp` та `_putenv_s("NFSMW_ASYNC_GS_GIF", "0")` у `nfs_overrides.cpp`), оскільки `GS` вже працює асинхронно через `NFSMW_GS_ASYNC=1`.
  - Верифікація (`NFSMW_TEST_DRIVE=1`, 90 с): прогони `20261229T132210Z-4762eb73` (`FE::Update #2220`), `20261229T132618Z-68e9cfb8` та `20261229T135039Z-2ed84351` завершилися з `exit code 0` без жодного `[HANG-WATCHDOG]`.
- **Діагностика відсутнього HUD (`InGame`):**
  - Логи `20261229T135039Z-2ed84351` підтвердили, що `LocalPlayer::SetHud` (`type=1`), `FEngHud::FEngHud` (`fng='HUD_SingleRace.fng'`), `cFEng::PushNoControlPackage` (`screenObj=0x00C79E80`), `FEngHud::Update`, `FEngHud::SetHudFeatures` (`0x3DED4C7E`) та `FinishedRenderingFEngLayer` (`0x0020DD08`, `v54EEEC=0x0054B880`, `v54EEF0=0x0054B8A0`, `hudRes=2`) виконуються.
  - Наступний крок: з'ясувати, чому полігони `HUD_SingleRace.fng` не доходять до фінального кадру в `eDisplayFrame`, а також перевірити тимчасове зникнення авто після стартової заставки.
