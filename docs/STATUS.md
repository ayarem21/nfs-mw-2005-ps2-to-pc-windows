# Поточний стан і журнал досліджень

Оновлено **2026-12-07**. Ціль: `SLES-53857`, European Black Edition, штатний темп PAL і правильне зображення. [План реалізації](ROADMAP.md) · [Блокери](CURRENT_ISSUE.md) · [Гіпотези](HYPOTHESES.md).

## Актуальне резюме

| Частина | Підтверджено | Не підтверджено |
|---|---|---|
| Boot / ресурси / ввід | Збережені прогони доходять до `MainMenu.fng`; попередні boot/input проблеми усунено | Повний заїзд, career, save/load і звук |
| GS | GPU-only кандидат `5e5ee1cc…` показує меню після виправлення snapshot; 1×; GPU→CPU→OpenGL | PAL scanout, матеріали й UI щодо незалежного еталона; видимі артефакти |
| VU1 | Інтерпретатор, manual blocks, opt-in AOT із EFU/recovery; обмежений replay меню | Повна точність ISA, покриття інших сцен і гарантований приріст |
| Продуктивність | Поточний EXE: три чисті GPU записи 4,390–4,785 нових ID/с | Cadence оригіналу; стабільний парний CPU/GPU результат цього EXE |
| Тести | `ps2x_tests.exe` (`r0a-build-z7`, `AOT=1`) завершується без зависання: **81 Passed / 36 Failed** (`GS SIGNAL/FINISH` і `FBA` виправлено) | 36 відмов (переважно CPU-shadow `vram.data()` і CPU GS API в `ps2_gs_tests.cpp`, плюс 1 VU comment test і 1 replay); повна міграція єдиного дерева |
| Відтворюваність | 29 патчів у `compilar.ps1` перевірено `git apply --check`; локальні бінарники `c686cbfb…` | Повна чиста перезбірка з нуля (R0a merge) |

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
