> **[АРХІВ / ЗАМІНЕНО 2026-12-21]:** Актуальний стан порту див. у [CAPABILITIES.md](CAPABILITIES.md), а поточні задачі — у [packs/](packs/). Цей файл збережено для історичних посилань.

# План: правильний Vulkan-рендер і штатний темп PAL

Оновлено 2026-12-08 після завершення **R6 (x86-64 VU1 JIT, `ps2recomp-vu1-jit.patch`, 7.898 ID/с)**. Старіший опис нижче фіксує базовий план; актуальні прогони й SHA — [STATUS](STATUS.md), блокери — [CURRENT_ISSUE](CURRENT_ISSUE.md), зовнішні аналоги — [RESEARCH_EXAMPLES](RESEARCH_EXAMPLES.md).

**Рішення користувача 2026-12-04: порт стає GPU-only (Vulkan/paraLLEl-GS). CPU GS видаляємо, а не залишаємо fallback або окрему підтримувану версію.** Нижче описано майбутню міграцію; поточні CPU-згадки в описі коду/старих вимірах — історичний стан.

## 1. Що саме вважаємо готовим

Ціль — зображення та швидкість оригінальної **SLES-53857 PAL**, спочатку `MW_LS_Splash.fng`, потім нерухоме `MainMenu.fng`, далі відтворюваний заїзд із дорогою, автомобілем, HUD, сонцем/перекриттями і прозорістю. Наявність меню не підтверджує gameplay.

- Визначити cadence кожної сцени за еталоном: 50 полів/с PAL не означає автоматично 50 нових зображень/с. Для кадру через два поля бюджет 40 мс; через одне — 20 мс. До вимірювання поле «цільові нові кадри/с» залишається невідомим.
- Зберегти темп фізики, анімацій, введення і звуку. Не досягати показника FPS штучним VBlank, повторними показами, вимкненими ефектами чи прискоренням ігрового часу.
- Порівняти обидва поля, viewport/crop, UI, матеріали, CLUT, колір, alpha/depth і постобробку. Для синтетичних передач/палітр вимагати точний збіг; для реальної растеризації локально обґрунтувати допустиму різницю, а не приховувати її загальним SSIM.
- Приймання продуктивності: три відтворювані 60-секундні ділянки після прогріву; частота нових ID відповідає встановленому еталону, p50/p95/p99 і пропуски не гірші за погоджений baseline. Звітувати CPU/GPU модель, драйвер і живлення ноутбука. Числові бюджети нижче — план, не обіцяний результат.

## 2. Реальний стан і порядок робіт

Поточний EXE `4929158a…` на Vulkan має три чисті записи **4,390 / 4,785 / 4,511 ID/с**. Попередній EXE `2c6d5492…` — **4,634 / 4,394 / 4,575 ID/с**. Діапазони перекриваються; це не доказ стабільного прискорення EFU/AOT. Старий CPU→GPU→CPU тест був на іншому EXE. Зниження продуктивності саме через Vulkan поки не встановлено; візуальну регресію повідомлено, але її першу неправильну GS-подію ще не знайдено.

```text
R0: відтворювана збірка + точний вибір EXE
 └─ R0a: видалення CPU GS + єдина структура директорій
 └─ R1: frame ID / PERF-незалежність / єдині вікна вимірювання
     ├─ R2: еталон PAL + повнота GS capture
     │   └─ R3: регістри scanout / поля / формат буфера
     │       └─ R4: GIF → VRAM → CLUT → blend/depth → UI
     ├─ R5: парне GPU baseline/candidate вимірювання критичного шляху
     │   ├─ R6: VU1 guards і залишковий інтерпретатор
     │   └─ R7: presentation/readback без device-wide wait
     └─ R8: автентичні waits, IRQ та PAL pacing
R3+R4+R6+R7+R8 → R9: регресії трьох сцен і приймання
```

R5 можна готувати разом із R2; оптимізацію приймати тільки після перевірки правильності. R8 починається з трасування; видалення синхронізаційних заглушок залежить від доведеного FINISH/IRQ і безпечних resume-points.

## 3. Карта коду для виконання плану

Номери рядків перевірено 04.12 у робочому дереві; після правок шукати також за назвою функції. `RT` нижче = `nfsport/clean-recomp-check/ps2xRuntime`; це **локальне змінене дерево**, а не доказ застосування всіх патчів. Зміни RT мають повертатися тематичними патчами в `nfs-mw-pc/patches/` і явним порядком у `compilar.ps1`.

| Вузол | Файл і рядок | Залежність / місце перевірки |
|---|---|---|
| Build pin | `scripts/common.ps1:14` | Задекларовано `c5a9d025…`; досліджений RT має HEAD `e5636981…`; поточний pipeline не доводить checkout цього pin |
| Патчі | `scripts/compilar.ps1:60`, `:87` | 18 імен, але `ps2recomp-vu1-aot-menu.patch` існує поза списком; перевірка зайвих патчів завершується помилкою |
| Vulkan link | `RT/CMakeLists.txt:386`, `:511` | Локальні `gs_parallel_backend.*`, абсолютні шляхи до `parallel-gs/build-md/*.lib` |
| Вибір EXE | `scripts/ejecutar.ps1:16–17` | Шукає перший EXE в `nfsport/PS2Recomp/out/build`, а досліджений EXE лежить у `clean-recomp-check` |
| Статистика | `scripts/run_report.py:50–105` | Відкидає boot і перше вікно кожного лічильника; різні лічильники мають різні часові межі |
| Flip wrapper | `src/nfs_overrides.cpp:3073`, `:3086` | `isPerfEnabled()` керує `submitDisplayFlip`; RA після JAL = `0x0020DB04` |
| Штучні waits | `src/nfs_overrides.cpp:3093`, `:3120`, `:3142` | Три шляхи змінюють `0x0054B8EC`, тоді як `0x002085A0` зареєстрований нативно |
| Наявна async-черга | `RT/src/lib/gs/gs_frontend.cpp:190`, `:275`, `:386`, `:819`; `gs_frontend.h:281–299` | Є opt-in worker, 8192 commands / 16 MiB / 2 flips; `flipApply` відкладає guest callback із reference captures |
| Коміт кадру | `RT/src/lib/gs/gs_frontend.cpp:831–930` | `apply` → snapshot → `present` → ID; CSR/SMODE1 читаються окремо від `GSPresentationRequest` |
| Тип кадру | `RT/include/runtime/gs/gs_types.h:277–318` | Snapshot не містить SMODE1/CSR; `hasGpuImage` без ownership handle/fence |
| GPU scanout | `RT/src/lib/gs/gs_parallel_backend.cpp:350–416` | NTSC fallback; `fixDispFb` CT16→CT32; forced progressive/anti-blur |
| GPU readback | той самий файл `:436–468` | copy image → submit → `wait_idle()` → host pixels; зберігає `rowPitchBytes` |
| Показ | `RT/src/lib/ps2_runtime.cpp:354`, `:398`, `:2532–2579` | `UploadFrame` → копія → host texture → `EndDrawing` → облік ID |
| GIF transport | `RT/src/lib/ps2_memory.cpp:1990–2011` | PATH3 masking → arbiter → drain; зберегти порядок при асинхронності |
| VIF DIRECT | `RT/src/lib/ps2_vif1_interpreter.cpp:398`, `:483–524` | MSCAL/MSCALF → VU1; DIRECT/DIRECTHL → PATH2 |
| VU1 | `RT/src/lib/vu/ps2_vu1_core.cpp:1765`, `:1859`, `:1912`, `:2942` | `progressXgkick` → PATH1; `flushPipelines`; `run` |
| AOT dispatch | той самий файл `:3068–3085`, `:3730`, `:4675` | manual → автоматичний AOT → interpreter; pending-entry guards |
| AOT generator | `scripts/compile_vu1.py:113`, `:442`, `:551`, `:924`, `:945` | recovery splits, статичний розклад, відмова overlapping/pending EFU |
| Scheduler | `RT/src/lib/Kernel/EeScheduler.cpp:1273`, `:1765`, `:1897–1944` | вибір 20 000 мкс для PAL; guest deadlines проти host-clock order |
| Replay/tests | `nfsport/clean-recomp-check/ps2xTest/src/ps2_vu1_tests.cpp:2213`, `:2544` | pending VF4–6 у 1778; меню 32 семпли, бюджети 0220, GIF bytes |

### Залежності гостьових функцій

Перевірено через `query_func.py` і Ghidra-поля кешу; назви з SLUS — довідкові. Стрілка тут означає статичний виклик, не доказ виконання кожної гілки у конкретній сцені.

```text
0x00313650 (всередині PC 0x00313740)
 → 0x00313490 dispatcher
   → 0x00313320
     → 0x0020B2E8 eDisplayFrame
       ├→ 0x003F1080 RenderFrontEndCars
       ├→ 0x00243C88 / 0x00244530 (кандидати UI; роль уточнити трасою)
       ├→ 0x0021A008 RenderMWVisualLook
       │   → 0x001FDAD8, 0x00208968,
       │     0x00218B28, 0x00218D08, 0x00219210, 0x00219818
       ├→ 0x002082E0 WaitUntilVSync
       ├→ 0x00208350 eWaitUntilRenderingDone
       ├→ 0x00201AB0 eSwapScreenBuffers
       └→ 0x002088A8 VRAMView → 0x002086D8 SetVRAMView
```

Точна фінальна ділянка `eDisplayFrame`: JAL `0x0020DAF4` → `0x00201AB0`, delay slot `0x0020DAF8` записує попередній VBlank у `0x0054B8E8`; JAL `0x0020DAFC` → `0x002088A8`, повернення `0x0020DB04`. Раніше у функції є ще виклик swap із `0x0020B7D8`: не рахувати кожен swap як завершений кадр.

Нативний `0x002085A0` записує VBlank на guest PC `0x002085BC` і викликає `0x00201B58`. `0x00207F30` (`ServiceRenderStageQueue`) викликає `0x00207F08`, має xref із `0x00208640`. Реєстрацію/доставку IRQ і фактичне виконання цих шляхів треба простежити окремо.

## R0. Зберегти робочий стан і зробити його відтворюваним

**Залежності:** немає. **Результат:** однозначний baseline, який можна зібрати в ізольованій папці сесії.

1. Зберегти diff порту/RT, SHA EXE/ELF, стан submodules paraLLEl-GS/Granite, генератора й generated include. Не скидати користувацькі зміни `compile_vu1.py` і `scripts/tests/`.
2. Узгодити pin у `common.ps1:14` із базою патчів. Перевірити реально виконуваний checkout/assert HEAD; сама змінна pin нічого не гарантує. Вибір між `c5a9d025…` і `e5636981…` робити після diff, не довільно.
3. Актуалізувати AOT-патч щодо теперішніх EFU/recovery/guards/tests; явно включити його після потрібних base/hot patches. Окремими темами оформити Vulkan adapter, capture та presentation. Не переносити весь dirty RT одним патчем.
4. Замість абсолютних `.lib` у CMake додати конфігурований root та targets залежностей; зафіксувати paraLLEl-GS `cc6184af7e0c03da603045ca371ffa5dae9b0655` як досліджену версію, окремо Granite/submodules і MSVC runtime `/MD`. Шейдерні assets та пошук їх шляхів включити в встановлення/запуск.
5. `Enter-VsEnvironment` (`common.ps1:91–112`) перевести на дозволений PowerShell Developer Shell або вже підготовлене MSVC-оточення. Перевірити Ninja commands: не запускати приховані `cmd.exe`/`.bat`. TEMP/TMP/кеші — всередині сесії на E:.
6. Додати **новий, поки відсутній** параметр `-ExePath` у `ejecutar.ps1`, перевіряти існування й SHA; без параметра вимагати однозначний кандидат, а не `Select-Object -First 1`. Прокинути exact path у `run_report.py capture`.
7. У новому каталозі застосувати весь список через `git apply --ignore-whitespace`, згенерувати include, зібрати runner/tests, зіставити імена тестових відмов і контрольний scene run. Не називати просте incremental-link clean build.

**Приймання:** новий каталог відтворює функціональність без ручного копіювання runtime; є provenance manifest. Невідстежувані `gs_parallel_backend.*` більше не є необхідною прихованою залежністю. Відсутній/невпорядкований патч — явна помилка.

## R0a. Видалити CPU renderer і впорядкувати директорії

**Залежності:** R0 фіксує попередній GPU baseline і походження коду; R0a завершується до нових робіт R1–R9. Кандидат зібрано в підготовленому дереві; після виправлення snapshot меню видно, але відтворюваність pipeline й завершення suite не доведені. CPU source, fixtures та гілки frontend залишаються. Деталі — у [журналі](STATUS.md).

1. **GPU стає обов'язковим.** `gs_frontend.cpp:183` зараз створює `GSCpuBackend`; `:419–428` вибирає parallel і може fallback. Прибрати CPU construction, renderer selector і fallback; Vulkan initialization failure має давати чітку помилку з device/driver, без тихого software renderer. Перевірити actual Vulkan device type; lavapipe/інший CPU Vulkan не приймати як GPU baseline.
2. **Прибрати всі CPU-only гілки.** Аудит `gs_frontend.cpp` (`m_backend` guards, raw/native packed/image, Flush/Sync/Present, snapshots/replay) і `gs_backend.h`, `gs_cpu_backend.h/.cpp`. Замінити перевірки готовності CPU-об'єкта перевірками GPU state; не просто видалити allocation і залишити `if (!m_backend) return`. Видалити CPU rasterizer, BandPool/FastMode/CPU texture caches, CPU scanout candidate search і пов'язані env flags/лічильники. Спільні GS registers, GIF arbitration, transfer semantics і swizzle helpers класифікувати за реальними GPU callers; потрібну логіку перенести в нейтральні модулі.
3. **Патчі та build.** Вилучити CPU-only `ps2recomp-gs-cpu-opt.patch` з ordered list і каталогу після перевірки його спільних змін; потрібні загальні виправлення перенести в тематичні patches. Переробити committed-frame/profile patches так, щоб вони не залежали від видалених CPU класів. Видалити CPU source entries/includes/link dependencies, непотрібні options та застарілі fallback defaults. Свіжий upstream checkout може містити CPU source, але підготовлене дерево/target порту має видаляти його відтворюваним patch, а не лише ручним очищенням.
4. **Тести й інструменти.** Видалити CPU-specific rasterizer tests/benchmarks/replay executables. Перенести корисні тести GIF, IMAGE continuation, CLUT, PCRTC, fields і frame IDs на GPU або renderer-independent fixtures; не втратити regression coverage разом із backend. Synthetic expected bytes і зовнішній PCSX2/paraLLEl-GS replay замінюють CPU oracle. Новий baseline suite матиме іншу кількість тестів; скласти mapping old→retained/ported/removed з причиною.
**Проміжний mapping тестів R0a (04.12):** два тести GS FastMode 7 / GS FastMode 5 вилучено як прив'язані до CPU rasterizer і його PageTableZ32. Їхні перевірки порівняння Z24, збереження старшого байта та alpha blend ще не перенесено на GPU; це відкрита втрата покриття. Інші тести потребують окремої класифікації.

5. **Єдине дерево:** `nfs-mw-pc/` — тільки versioned source/config/patches/scripts/docs; `nfsport/PS2Recomp/` — єдиний активний підготовлений runtime; `nfsport/parallel-gs/` — pinned GPU dependency з Granite; `nfsport/generado/` — EE generation; `nfsport/build/gpu-release/` — єдина Release build; `nfsport/temp/` — тимчасові outputs; `nfsport/artifacts/` — replay captures/reference images. `nfs-mw-pc/logs/runs/` поки зберегти як canonical run archive, щоб не ламати докази. Узгодити common/compilar/ejecutar, CMake paths і report tooling з цією схемою; це цільова структура, не вже наявний CLI.
6. **Прибрати дублікати після міграції.** Інвентаризувати root `PS2Recomp/`, `nfsport/clean-recomp-check/`, старі build directories, compiler-temp, CPU runners і scratch copies. Спочатку перенести всі унікальні dirty changes у patches, captures/logs — у canonical artifacts зі збереженням SHA і оновленням links. Зібрати/запустити GPU із нового дерева. Тільки потім видалити дублікати й CPU build outputs за явним списком перевірених абсолютних шляхів усередині сесії, через PowerShell `Remove-Item -LiteralPath`. Не видаляти ROM, Ghidra project/exports, helper cache, examples або унікальні користувацькі файли як «сміття» без класифікації.
7. **Документація й фінальна перевірка.** Оновити карту шляхів/рядків у цьому плані, README, patches registry, tests baseline і run commands після фізичної міграції. Історичні CPU measurements зберегти в research archive; прибрати CPU інструкції з активного quick start. Перевірити `rg` по source/patches/scripts/CMake на GSCpuBackend/CPU-only options і пояснити кожний залишок; перевірити clean build, startup failure без GPU, три сцени PAL і відсутність посилань на старі дерева.

**Приймання:** один GPU renderer, жодного CPU fallback/CPU rasterizer target, відтворювана чиста GPU build, однозначний launcher і задокументоване розміщення всіх artifacts. EE/VU виконання на CPU, host staging/readback і OpenGL показ готової GPU-картинки не є CPU GS; їх оптимізація лишається R6/R7. Історичні виміри не потребують збереження виконуваної CPU-версії.

## R1. Відокремити поведінку кадру від вимірювання

**Залежності:** R0. **Причина:** без цього PERF on/off порівнює різні шляхи виконання.

1. У `override_sub_002088A8:3086` прибрати саме залежність публікації кадру від `isPerfEnabled()`, зберігши перевірку правильного виклику `callerRa == 0x0020DB04` та виключення init. Логування лишити під кешованим PERF. Перед зміною перевірити, що wrapper не публікує незавершений frame: dispatch/checkpoint, GS completion, стан flags.
2. Додати ID на узгодженій межі: frame generation, GIF sequence, VRAM version, raw PCRTC, display/source FBP, field. Повтор показу того самого пакета зберігає ID; наступне завершене зображення з ідентичними пікселями отримує інший ID.
3. Перед будь-яким `NFSMW_GS_ASYNC=1` усунути lifetime/thread ризик: `applyDisplay = [&]` (`nfs_overrides.cpp:3080`) передається у `AsyncCmd::flipApply` (`gs_frontend.cpp:824`) і виконується worker (`:387`) після повернення wrapper. Захоплення локальних pointer-змінних за посиланням може стати dangling; capture-by-value сам по собі не усуває гонку спільного R5900Context. Виконати guest display update на EE-потоці з коректним resume, поставити в ordered GS queue тільки власний незмінний register snapshot. Перевірити всі producers `submitDisplayFlip` і відкладені guest callbacks, зокрема replay lambda `[&]` у `gs_frontend.cpp:2677`. Тест: затриманий worker, wrapper уже повернувся, наступний EE frame змінив ctx — попередня команда лишається коректною.
4. Перенести CSR/SMODE1/FIELD у snapshot `GSPresentationRequest`; не читати їх пізніше з mutable `m_privRegs` у `submitDisplayFlipImpl:896–900`. Провести snapshot до backend і host presentation.
5. У `run_report.py:50–105` додати спільний часовий інтервал/ID-діапазон для всіх фаз. Нинішнє відкидання першого вікна кожної категорії корисне, але не забезпечує однакові знаменники. Додати p50/p95/p99 тільки за внутрішніми інтервалами вибраного діапазону, warmup і прапорець недостовірної атрибуції.
6. Записувати actual GS backend і Vulkan device окремо від OpenGL `Renderer:`; startup може відкотитися на CPU. Класифікувати stderr за severity: 73 рядки Granite initialization не дорівнюють 73 помилкам.

**Тести:** init без ID; повтор із тим самим ID; два однакові RGBA з різними ID; поля 0/1; кадр не готовий; PERF off/on не змінює потік команд чи raw scanout; sample log з різними межами фаз не дає хибного сумарного ms/frame. `NO_READBACK` не дає presented FPS, поки вікно не отримує GPU image.

## R2. Отримати незалежний PAL-еталон і повний capture

**Залежності:** R1. **Результат:** відтворюваний дефект до/після конкретної події.

1. У PCSX2 зафіксувати версію/commit, той самий ELF SHA, PAL/мову, 1×, renderer, deinterlacing, автоматичні gamefixes, без 60 FPS/graphics patches. Зберегти введення й номер сцени/поля. Hardware і software PCSX2 порівнювати як окремі реалізації, не як автоматичну апаратну істину.
2. Зняти заставку, 3D+UI меню й доступний заїзд. Виміряти guest VBlank та нові render/flip generations, а не тільки OSD VPS. Отримати штатний cadence й темп симуляції.
3. Аудит `gs_frontend.cpp:1480–1535`: Vulkan fast packed branch повертає на `:1495` **до recorder-коду `:1525`**. Зробити recorder спільним перед розгалуженням CPU/GPU, зберігши «рівно один запис на прийняту команду». Додати тест fast/slow path з однаковим capture.
4. Capture має зберігати register writes, raw GIF, native packed, native IMAGE, порядок PATH1/2/3 після арбітражу, flip і PCRTC. Поточний v2 має SMODE1; не повторювати історичну претензію до v1 як до поточного формату.
5. Звірити стартову VRAM: CPU shadow після переходу на exclusive GPU не вважати актуальною автоматично. Для capture зробити явний синхронізований GPU VRAM snapshot або почати з reset і включити всі наступні команди. Readback — лише у capture-прогоні.
6. Застосувати PCSX2 GS dump runner / paraLLEl-GS replayer для їхнього формату. Локальний NFSMW replay не оголошувати сумісним із PCSX2 dump v8 без адаптера. Спершу synthetic round-trip, потім однаковий потік через GPU baseline/candidate та зовнішній PCSX2.

**Приймання:** один короткий capture відтворює дефект без boot; документовано last-good event, first-bad event, PC/пакет, регістри, VRAM/CLUT сторінки та pixel ROI. Відрізняти дефект генератора GIF від дефекту GS.

## R3. Виправити scanout і поля без евристичного підфарбовування

**Залежності:** R2. **Перші місця:** `GSParallelBackend::present`, `SetVRAMView`, committed-frame packet.

1. Записати raw `PMODE/SMODE1/SMODE2/CSR.FIELD/DISPLAY1/2/DISPFB1/2`, `FRAME_1/2`, `TEX0`, ширину/stride і VRAM version перед flip. Порівняти з PCSX2 в тій самій сцені й фазі.
2. `present:369`: якщо SMODE1 нульовий, з'ясувати, хто не передав `SetGsCrt`; не підставляти NTSC для PAL. Виправляти виробника/передачу режиму; невідомий режим позначати явно.
3. `fixDispFb:373–378` змінює CT16 на CT32 на основі останнього FRAME. Це не доводить помилку: PS2 може навмисно переінтерпретовувати VRAM. Порівняти raw і transformed scanout в replay. Якщо евристика маскує неправильний producer — виправити producer і прибрати евристику, а не додати новий список FBP.
4. `vsync:407,413–414`: звірити `vsyncTick & 1` із CSR.FIELD; дослідити `force_progressive=true`, `anti_blur=true` проти автентичного режиму. Ввести керовану діагностичну матрицю raw/forced, вибрати режим за доказом. Два boolean не є самостійним «фіксом».
5. CPU `preferredDisplaySourceFrame`/candidate search і Vulkan sourceFbp=displayFbp — різні політики. Зіставити копію render→display і момент очищення. Не переносити CPU fallback у GPU без відтворення відповідної команди.
6. Перевірити обидва PMODE circuits, alpha output, crop/offset, top/bottom field, CT16/CT32 і `rowPitchBytes`. Розмір 512×448 не змінювати на 512×512 лише через назву PAL.

**Тести:** кольорові парні/непарні рядки; різні зображення у двох circuits; CT32 render + справжній CT16 reinterpret; reused FBP з новим форматом; flip→clear→present показує саме збережену generation; stride 2560 vs 2048. Чотири наявні падіння presentation-тестів дослідити тут, а не називати нерелевантним upstream baseline.

## R4. Локалізувати дефекти матеріалів, кольору й UI

**Залежності:** R2; оцінка фінальної картинки — після R3.

1. [x] Локалізовано дефекти `MW_LS_Splash.fng` (чорні квадрати на мигалках/логотипі) та `MainMenu.fng` (рожеві текстури, чорні перекриття): першопричини — миттєве зливання `PATH3` (`2.4 МБ`, 33 `EOP=1` групи) без покрокового дозування `GIF_MODE.IMT=1 + VIF_MSKPATH3(0)` (`ps2recomp-vif1-imt-path3-eop.patch`) та альфа-блендинг `A=0` при хост-презентації Raylib (`ps2recomp-host-scanout-opaque-alpha.patch`).
2. GIF adapter `gifTransfer:239–257` усе подає в `gif_transfer(0, ...)` і доповнює неповні 16 байтів нулями. Перевірити контракт арбітра: чи гарантовано повні пакети, чи можливе перемикання PATH посеред payload. Для доведених фрагментів зберігати залишок/стан, не вставляти дані. Тест interleaved PATH + IMAGE continuation; не дублювати другий arbiter без потреби.
3. [x] `uploadImageNative:310–317`: реалізовано чанкування по `0x7FFFu` qwords із `EOP=1` лише на останньому пакеті (`ps2recomp-gs-upload-chunking.patch`).
4. [x] `FRAME` tracking на `processNativePackedGIFPacketImpl` приведено у відповідність (`ps2recomp-gs-gpu-only-cleanup.patch`).
5. [x] Перевірено через `r4-3dmenu-main.bin` / `r4-3dmenu-eop2.bin`: `RenderMWVisualLook` та `MainMenu.fng` рендеряться без рожевих матеріалів і чорних перекриттів після фіксів `IMT+MSKPATH3` і `A=0xFF` (`20261207T080525Z-edd7e82d`).
6. Збережено для порівняння з незалежним PCSX2 PAL еталоном (R2.1–R2.2) та сцен заїзду (R9).

**Приймання:** для кожного дефекту є вузький регресійний тест і порівняння сцени; немає видалення постефектів задля FPS. Старі MixMap byteswap і `TRXDIR 3→0` не повертати.

## R5. Виміряти критичний шлях CPU/GPU на одному стані [ВИКОНАНО]

**Статус:** Виміряно на `c686cbfb…` (`20261207T081608Z-88810a76` `AOT=0`, `20261207T081731Z-bf11dedb` `AOT=1`, `20261207T115307Z-256b6db7` чистий `AOT=1` = `4.672 ID/с`, `20261207T115409Z-a16e17d1` `MISS_SAMPLE=1`). Доведено, що `GS` займає <10% часу, а **`VU1` домінує (84–90%)** → наступний крок **R6**.

**Залежності:** R0–R1. **План:** GPU baseline→candidate→baseline щонайменше три цикли, один ELF, однакові AOT/manual/async, input і warmup. EXE можуть відрізнятися лише досліджуваною зміною; SHA обох фіксувати. Для runtime-перемикача використовувати один EXE. Окремо AOT off/on; CPU renderer більше не потрібний для приймання.

- Чистий прогін: `NFSMW_PERF=1`, menu benchmark; без VU profile, miss sampling, GIF/VRAM dump і GPU readback diagnostics. Додатковий PERF=0 visual run — для контролю R1.
- Профіль окремо: `NFSMW_VU1_PROFILE`, `NFSMW_GS_GPU_PROF`, короткий miss sample. Виміряти manual/AOT/residual exclusive, nested XGKICK, VIF DIRECT, arbiter, queue wait, CPU submit, GPU execution, readback wait/copy, GL upload/present, scheduler wait/pace.
- Не додавати nested XGKICK двічі; не додавати GPU elapsed до CPU elapsed як послідовні величини, якщо вони перекриваються. Узгодити один ID-діапазон. Визначити час шляху до видимого кадру, черги та повну затримку вводу.
- Warmup shader cache відділити від steady-state; зафіксувати power/thermal та background load. `NO_READBACK` використовувати лише як діагностику вартості обміну, не як ігровий результат.

**Вибір наступної оптимізації:** VU residual/guards домінують → R6; readback/serialization домінують → R7; GPU shader time домінує → RenderDoc + обмежений capture за R4; wait/pace домінує → R8. Ціль сумарного critical path ≤40 або ≤20 мс визначається R2. За поточних ~4,5 ID/с потрібно близько 5,5× для 25 або 11× для 50; один presentation-фікс цього не обіцяє.

## R6. Прискорити VU1 системно й зберегти семантику

**Залежності:** R5 + валідний VU replay. **Не починати зі старого завдання «додати 0x0220»:** поточний генератор уже має ERLENG/MFP, а final logs показують AOT hit на бюджетах 61/65 і безпечний fallback на 60.

1. Новий baseline: `erleng-mfp-aot{0,1}-final.log` = 452/462; окремо зафіксувати VU JR failure. Перевіряти списки відмов і skipped replay, не лише кількість «32/32 processed».
2. Актуальний профіль `20261203T133756Z-a7f911eb`, L2638–2661: залишки `0x2180`, `0x0878`, `0x0A60`, `0x0440`, `0x2CD8`, `0x1DE0`, `0x27A8`, `0x2EA8`. Це кумулятивні sampled estimates; перед пріоритезацією відняти snapshot після menu-ready та відділити cost checks від interpreter episodes.
3. Для `0878/0A60` видно active XGKICK; для `0440/2CD8/1DE0/27A8` — pending pipeline. У генераторі й `run` побудувати спільний entry contract: pending VF/VI/ACC/flags/P/Q/store, earliest read/write cycle, branch delay, budget, XGKICK progress. Не відключати guard заради hit-rate.
4. Дозволяти pending-entry лише коли всі читання бачать потрібну generation в потрібному циклі. Використати bounded 1778 path як досліджений приклад, не скопіювати його VF4–6 умови на довільний блок. XGKICK продовжувати з точною видимістю VU memory/GIF order.
5. Оптимізувати пошук/dispatch та декод без зміни семантики; кешувати скомпільований блок за microcode content/generation, PC і потрібним pipeline contract. MPG invalidation, TOP/ITOP, wrap і зміна overlay повинні інвалідовувати відповідні записи.
6. Після кожної групи: differential AOT/manual on/off, pending states, бюджети перед/на/після межі, NaN/zero/flags, GIF bytes, VU data, replay 32 samples + нові splash/race captures. Окремо незалежні тести PS2 для точності JR/EFU.

**Приймання:** зменшився exclusive ms/новий кадр і поліпшився repeated A/B понад шум; зображення/GIF і guest cycles не регресували. Якщо три чисті повтори не показують виграшу — не оголошувати оптимізацію завершеною й не нашаровувати наступний fast path без нового профілю.

## R7. Прибрати зайве очікування GPU та копіювання

**Залежності:** R3 + виміряний профіль R5. Поточне місце — `present:436–468`, `UploadFrame`, `PresentationFrame`.

1. Спочатку виміряти `wait_idle`, transfer, host copy та GL upload окремо. Обсяг копіювання й number of presents/ID — частина звіту.
2. Перший керований варіант — bounded readback ring (2–3 slots) із per-slot fence/timeline, ownership кадру, stride, ID, field і snapshot. Споживати тільки завершений slot; не перезаписувати незчитаний; явно рахувати drops/backpressure. Не замінювати `wait_idle()` просто на його видалення.
3. `PresentationFrame` повинен володіти результатом/готовністю. Один `lastScanoutImage` і boolean `hasGpuImage` недостатні для кількох in-flight frames. Reset/resize/destruction мають дочекатися саме потрібних робіт; layout і memory visibility перевірити validation layers поза чистим performance run.
4. За недостатнього ефекту — прямий Vulkan presenter/swapchain або перевірений external-memory/semaphore interop із GL. Це окремий архітектурний етап із Windows/device compatibility, resize, aspect, input/UI і lifetime. Вибрати за виміром, не переписувати вікно до R3.
5. Використати й перевірити **вже наявну** opt-in GS-чергу (`refreshAsyncMode`, `enqueueAsyncCmd`), не реалізовувати другу. Її поточні limits: 8192 commands, 16 MiB, 2 flips. До ввімкнення усунути відкладений guest callback за R1; payload bytes уже належать команді, але це не вирішує lifetime `flipApply`. Асинхронну GS-чергу вмикати після GIF arbitration. Команди володіють payload, мають sequence і bounded queue; читання VRAM, FINISH, SIGNAL, flip і reset мають fences. Не зберігати pointer на VU scratch, який EE вже перезаписує. Перевірити Granite thread index: поточний adapter реєструє всіх як index 0, це потребує перегляду при новій threading-моделі.

**Приймання:** немає device-wide wait на кожний нормальний кадр; той самий кадр/поле й порядок команд; повтори не створюють ID; стабільні latency/p95 і пам'ять, коректні resize/reset. Порівняння з BT3_PC — лише архітектурний орієнтир, його 0,06 мс на іншій машині не наш бюджет.

## R8. Відновити PAL-очікування та єдине джерело VBlank

**Залежності:** R1–R3; зміни ядра лише після перевірки upstream #396/#423 та локального шляху.

1. Bounded trace на `0x0054B8EC`, `0x0054ED90/94`, `0x0054B8F0/F4`, `0x00552B34/38`: writer PC, thread, SP/RA, guest cycles, IRQ, flip ID. `find_memory_refs.py` підтверджує три wrapper-writers і native writer `0x002085BC`; їхнє реальне дублювання встановити трасою.
2. Перевірити SetGsCrt→scheduler PAL period 20 000 мкс, CSR.FIELD, INTC VBlank і GS FINISH→`0x00207F30`→ready. Стан «DMA відправлено» не прирівнювати до «GPU закінчив».
3. Перевірити `EeScheduler::waitForEvent:1940–1944`: локальний код має той самий клас host deadline comparison, що описаний у issue #423 на `e563698`. Synthetic timer-before-VBlank із різною host затримкою має зберігати guest порядок; потім game trace. Це не доказ поточної причини низького FPS.
4. Після підтверджених IRQ/FINISH по одному відновити нативні `WaitUntilVSync`, `eWaitUntilRenderingDone`, VRAMView. Зберегти безпечне відновлення guest frame й перевірку `eeCheckpointDue`; не покладатися на локальні C++ RA/SP через yield.
5. Глобально перевірити подібні direct `::sub_*` wrappers, ручні frame-ready/VBlank інкременти, funcmap boundaries і split delay slots; `0x002086D8` нині leaf за кешем, але його ABI/exit PC перевірити перед зміною callback. При missing-target — повний аудит за AGENTS, не додавання однієї адреси.

**Приймання:** один коректний VBlank producer, справжнє очікування завершення, однаковий guest event order при host jitter, штатний cadence й швидкість гри; немає starvation/deadlock або перетину стеків.

## R9. Завершальна матриця й подальший gameplay

| Сцена / контроль | Що підтвердити |
|---|---|
| Splash | BMW, Press START, мигалки, колір, обидва поля, input transition |
| MainMenu | усі 2D пункти, 3D автомобіль, LUT/blur/bloom, stable camera, повторний вхід |
| Заїзд | дорога/матеріали, HUD, відблиски, sun occlusion, motion blur, фізика/звук/input |
| GPU baseline/candidate + PCSX2 | однаковий потік; локалізована різниця, baseline кадри й ms; PCSX2 — зовнішній oracle |
| AOT/manual | on/off differential; microcode generation і pending-state coverage |
| Стійкість | щонайменше 10 хвилин, сцена→меню→сцена, resize, reset, bounded memory |
| Збірка | чистий patch chain, SHA/provenance, реальні shader/runtime dependencies |

Після графіки й темпу: pressure-sensitive input (спершу перевірити поточний `updateNfsPadData`), доступність race, streaming, memory card/save-load, повний звук і career. 60/120 FPS, upscale/HD textures, заміна фізики й косметичний рефакторинг — поза поточною ціллю.

## Контрольні прогони і звіти

З кореня сесії, PowerShell. Наявні команди аналізу:

```powershell
python -B tools/recomp_helper/query_func.py 0x002088A8 --code --max-code-lines 100
python -B tools/recomp_helper/query_func.py 0x0021A008 --json
python -B tools/recomp_helper/find_memory_refs.py 0x0054B8EC --max 30
python -B tools/recomp_helper/find_memory_refs.py FRONTB.LZC --string --max 20
python -B nfs-mw-pc/scripts/run_report.py report --run-dir nfs-mw-pc/logs/runs/20261203T134757Z-e5125a79 --out nfsport/pal-plan-report-20261204 --windows 30
```

Наявна команда нового контрольного запуску (виконувати **після R0**, звіривши фактичний EXE; зараз вона за замовчуванням вибирає інше дерево):

```powershell
$env:NFSMW_GS_BACKEND = 'parallel'
$env:NFSMW_VU1_AOT = '1'
$env:NFSMW_VU1_HOT_BLOCKS = '1'
& .\nfs-mw-pc\scripts\ejecutar.ps1 -Segundos 120 -RecordRun -MainMenuBenchmark
```

Перед чистим benchmark прибрати успадковані діагностичні прапорці зі свого процесу, зберігши їхні початкові значення для відновлення; дозволений набір параметрів записати в manifest. Нові `-ExePath`, warmup і slice options — **завдання R0/R1, зараз їх немає**. Після змін карт/експортів/генерації EE запустити повний `build_callgraph.py`; документаційні правки цього не потребують.

## Перші конкретні зміни

1. R0/R0a: pin/patch order/PowerShell toolchain, exact EXE selection, видалення CPU GS і очищення директорій.
2. R1: незалежний від PERF committed frame + цілісний register snapshot.
3. R2: перенести recorder перед fast-path return, верифікувати GPU VRAM initial state.
4. R3: replay PAL raw registers проти forced scanout; розв'язати відповідні failed tests.
5. R4: один дефект BMW/UI до першого неправильного draw; виправлення тільки після локалізації.
6. R5 → R6/R7: парні заміри, потім найвартісніша доведена оптимізація.
7. R8/R9: автентичні waits і повна PAL acceptance matrix.
