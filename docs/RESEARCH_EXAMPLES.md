# Дослідження референсних проєктів (Research & Sister Projects)

У папці `examples/` зібрано чотири ключові проєкти рекомпіляції та декомпіляції, які слугують архітектурним та кодовим орієнтиром для порту *Need for Speed: Most Wanted (PS2)*.

---

## 1. Огляд референсних проєктів

| Проєкт у папці `examples/` | Джерело / Автор | Тип проєкту | Цінність для нашого порту |
|---|---|---|---|
| [`nfs-mw-recopilations`](file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/examples/nfs-mw-recopilations) | RevEngin3 / dbalatoni13 | Декомпіляція NFS MW (PS2, GC, X360, PC) | 15 994 символи PS2, точні імена функцій, структури рушія, типи, глобальні змінні |
| [`god-of-war-recomp`](file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/examples/god-of-war-recomp) | Waffle565 / ran-j | Статична рекомпіляція PS2 (God of War) | Повна архітектура PS2Recomp: секторний стрімінг з диска (`.disc_layout`), AOT мікрокод VU1 (`vu1n_gen.py`), GS OpenGL рендерер, HLE DualShock 2 |
| [`nfsu1-recompiled`](file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/examples/nfsu1-recompiled) | codepdbh | Статична рекомпіляція x86 C | Споріднений рушій EAGL, структура архівів `.bin`/`.bun`/`.zdir`, frame pacing |
| [`nfsu2-recompiled`](file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/examples/nfsu2-recompiled) | codepdbh | Статична рекомпіляція x86 C | Споріднений рушій EAGL, аудіо-стрімінг, виправлення widescreen FOV, синхронізація фізики |

---

## 2. Детальний аналіз: `nfs-mw-recopilations` (RevEngin3)

### А. Таблиці символів PS2
У каталозі `examples/nfs-mw-recopilations/symbols/PS2/` розташовані файли метаданих, отримані з DWARF/отладочних збірок:
- **`PS2_functions.nothpp` (8,42 МБ)**:
  - Містить сигнатури, деманглені імена функцій, класи, розміри блоків та розподіл регістрів MIPS.
  - Формат заголовка: `/* <hex_addr> <hex_size> */ <return_type> <ClassName>::<MethodName>(<args>) { ... }`
  - Приклад: `/* 00100000 0000064c */ AITrafficManager* AITrafficManager::AITrafficManager(Sim::Param params)`
- **`config/SLUS-21351/symbols.txt` (15 994 символи)**:
  - Манглені та деманглені експорти для PS2 версії Black Edition.
- **`PS2_globals.hpp` (527 КБ)**:
  - Точні глобальні екземпляри та їх адреси в пам'яті `.data` / `.bss` (наприклад `TheOneCopManager` за адресою `0x005da0ac`, `AITrafficManager::mTrafficMinSpawnDist` за `0x005d9fc4`).
- **`PS2_types.nothpp` (4,31 МБ)**:
  - Повні описи структур класів EA EAGL: `IVehicleCache`, `Attrib::Gen`, `bTree`, `TrackStreamer`, `Sim::Param`.

### Б. Співпадіння адрес з нашим бінарником SLES-53857
Нижче наведено приклади зіставлення адрес із довідковою картою `SLUS-21351`. Вони не доводять повну тотожність PAL/NTSC: roadmap фіксує piecewise-зсуви й часткове покриття символами. Перед заміною функції перевіряти інструкції, ABI, виклики та побічні ефекти саме `SLES_538.57`.

| Гостьова адреса | Наша назва у `funcmap.csv` | Реальне ім'я з декомпіляції | Підсистема рушія |
|---|---|---|---|
| `0x00100000` | `sub_00100000` | `AITrafficManager::AITrafficManager` | AI трафіку |
| `0x00100650` | `sub_00100650` | `AITrafficManager::~AITrafficManager` | AI трафіку |
| `0x001008AC` | `sub_001008AC` | `AITrafficManager::Construct` | Фабрика об'єктів |
| `0x00100920` | `sub_00100920` | `AITrafficManager::OnQueryVehicleCache` | Кеш машин |
| `0x00100A80` | `sub_00100A80` | `AITrafficManager::OnAttached` | Об'єктна модель COM/EAGL |
| `0x00100BE8` | `sub_00100BE8` | `AITrafficManager::NextSpawn` | Спавн трафіку |
| `0x00100E38` | `sub_00100E38` | `AITrafficManager::GetAvailableTrafficVehicle` | Пул трафіку |

**Висновки для впровадження**:
Збагачена карта вже існує окремо у `config/funcmap_symbols.csv` та `symbols_database.json`; межі функцій визначає `funcmap.csv`. Наступне покращення — показувати джерело й упевненість назви у запиті адреси, зберігати конфлікти, а не автоматично приймати перенесену назву за факт.

---

## 3. Детальний аналіз: `god-of-war-recomp` (Еталон PS2Recomp)

Проєкт `god-of-war-recomp` має найбільшу архітектурну спорідненість з нашим портом: він також використовує середовище PS2Recomp, CMake, Ninja, MSVC та рендерер Raylib/OpenGL.

### А. Читання диска та файлова підсистема (.disc_layout)
- **Проблема**: Гра викликає низькорівневі виклики PS2 `sceCdRead(lbn, sectors, buf, &mode)` для читання файлів за номерами секторів LBA на DVD.
- **Рішення в GoW**:
  - Інструмент `tools/iso_extract.py --layout` аналізує образ ISO9660 і генерує:
    1. Текстовий маніфест `.disc_layout` (шлях файлу, початковий LBA сектор, розмір).
    2. Файл метаданих `.disc_meta` (сектори таблиць директорій, дескрипторів томів PVD/SVD).
  - Рантайм PS2Recomp підхоплює `.disc_layout` і під час виклику `sceCdRead` віддає дані прямо з розпакованих файлів на диску ПК без необхідності монтувати 4-гігабайтний ISO-файл.

### Б. Мікрокод векторних процесорів VU1 (vu1n_gen.py)
- **Проблема**: Графіка PS2 базується на завантаженні мікропрограм у VU1 (`.vutext` та оверлеї). Виконання їх в інтерпретаторі створює колосальні просідання FPS (до 5–10 кадрів/с).
- **Рішення в GoW**:
  - Скрипт `tools/vu1/vu1n_gen.py` розбиває бінарний мікрокод VU1 на базові блоки інструкцій і генерує прямолінійний C++ код (`vu1n_part*.cpp`).
  - Використовується список відомих адрес входу `vu1n_heads.txt`.
  - Інтерпретатор залишається лише як фолбек для невідомих блоків.

### В. Пакет введення контролера DualShock 2 (gow_pad2_packet.h)
- Введення контролера PS2 реалізується через пряме заповнення структури `libpad2`:
  - 18 байт корисного навантаження: бітова маска кнопок, осі стіків `RX`, `RY`, `LX`, `LY`, а також 12 байтів аналогової чутливості до натискання кожної кнопки.
  - Це дозволяє підключити XInput / SDL2 / клавіатуру напряму до пам'яті PS2 без складної емуляції чіпа SIO2.

---

## 4. Детальний аналіз: `nfsu1-recompiled` та `nfsu2-recompiled` (EAGL Engine)

Обидва проєкти рекомпілюють ігри серії *Need for Speed*, що працюють на тій же кодовій базі EAGL (Electronic Arts Game Library).

### А. Робота з архівами та хешами
- Всі ресурси гри упаковані в архіви `.bun` та `.bin` з індексним файлом `zdir`.
- EA використовує швидке хешування імен рядків (32-бітний хеш bTree). В обох проєктах наведено реалізацію хешування та парсингу чанків (BChunk ID: геометрія, текстури, колізії, звуки).

### Б. Синхронізація кадрів (Audio Frame Pacing)
- У PC-портах обмежувач частоти раніше засинав, утримуючи доступ до гостьової машини. Реалізація зберігає контекст потоку і відпускає машину до дедлайну, щоб аудіо, стрімінг і мережа могли працювати. Для MW PS2 це аргумент перевірити, які очікування блокують `EeScheduler`, і зіставити їх із часом обробки кадру. Зв’язок кроку фізики з виведенням кадру слід виміряти окремо на `SLES_538.57`. [Локальний звіт NFSU2](../../examples/nfsu2-recompiled/docs/AUDIO_FRAME_PACING.md)

---

## 5. Історична матриця адаптації для NFS MW

Матриця описує ранній стан порту. Поточні виміри та порядок реалізації наведено в [STATUS.md](STATUS.md) і [ROADMAP.md](ROADMAP.md).

| Підсистема | Поточний стан у `nfs-mw-pc` | Заплановане рішення на базі прикладів |
|---|---|---|
| **Символи функцій** | 16 969 безіменних `sub_00XXXXXX` | Python-скрипт злиття `symbols/PS2/PS2_functions.nothpp` -> `funcmap.csv` |
| **Файлова система** | Заглушки `sceCd*` повертають успіх, але реальні бандли не читаються | Впровадження `.disc_layout` або прямого мапінгу файлів `NFS/ZZDATA*.BIN` |
| **Графіка GS** | Вікно Raylib/OpenGL відкрито, GIF-пакети не розбираються | Кастомний OpenGL-транслятор GIF/DMA пакетів та завантажувач текстур |
| **Мікрокод VU1** | Секція `.vutext` та 9 блоків `.DVP.overlay` не задіяні | Адаптація генератора C++ блоків `vu1n_gen.py` |
| **Керування** | Заглушка, введення відсутнє | Пакет `libpad2` на базі XInput / Raylib за зразком `gow_pad2_packet.h` |
| **Звук** | Miniaudio ініціалізовано, стрімінг не підключено | Відтворення аудіострімів `IRX281*.BUN` та SPU2 голосів |

## 6. Що застосувати до 50 FPS і текстур

### Локальні приклади

- **God of War, вимірювання.** `scripts/probar_rendimiento.ps1` вимикає дампи і вибирає режими VU1/GS, а `GOW_PERF_FRAME_PC=0x001837B8` фіксує вхід у `vid::Flip` цієї версії гри. Звіти зіставляють виклики flip із презентацією. README фіксує близько 53–56 `vid::Flip`/с для нерухомої камери на кораблі та обмеження у важких сценах. Для MW потрібен аналогічний профіль зі своїм flip `0x002088A8` і підтвердженням готовності кадру GS. [Локальний профіль GoW](../../examples/god-of-war-recomp/scripts/probar_rendimiento.ps1) · [README GoW](https://github.com/KIexster/god-of-war-recomp#readme)
- **God of War, швидкий VU1.** `vu1n_gen.py` будує прямолінійні C++ блоки зі знімків 16 КіБ мікропам’яті й прив’язує їх до PC та слів мікрокоду. Непідтримані блоки виконує точний інтерпретатор. У звіті GoW вимкнення очікувань залежностей змінило понад 80% пікселів контрольного кадру. Для MW переносити підхід до генерації й порівняння блоків, зберігши цикли, затримки записів і порядок `XGKICK` поточного рантайму. [Генератор](../../examples/god-of-war-recomp/tools/vu1/vu1n_gen.py) · [Виміри й експерименти VU1](../../examples/god-of-war-recomp/docs/RENDIMIENTO.md)
- **God of War, контроль графіки.** Експеримент з оригінальним GS PCSX2 зберігає залишок неповної quadword для кожного PATH і має керовані тести CLUT/FOG/пікселів та маршрутизації PATH1–PATH3. Документація показує, що native packed/IMAGE шляхи теж мають передавати дані дзеркалу. Для MW спочатку відтворити коротку сцену або синтетичний потік через обидва рендерери. Час дзеркала та readback вимірювати поза профілем гри. [Експеримент PCSX2 GS](../../examples/god-of-war-recomp/docs/PCSX2_GS.md) · [Локальні синтетичні контролі](../../examples/god-of-war-recomp/tools/render/pcsx2_probe/README.md)
- **NFS MW, шлях від пакета до текстури.** PS2-символи містять `TexturePack::AttachTextureTable`, `AttachTextureInfo` і `GetLoadedTexture`. `TextureInfoPlat.hpp` оголошує `SetImage`, `eSwizzle8bitPalette` і `eUnSwizzle8bitPalette`. Локальний `TextureInfoPlat.cpp` порожній. Це орієнтири, де в нашому ELF фіксувати ідентифікатор ресурсу й метадані до DMA. Адресу й поведінку перевіряти за `SLES_538.57` перед встановленням оверрайду. [Таблиця PS2-символів](../../examples/nfs-mw-recopilations/symbols/PS2/PS2_functions.nothpp) · [PS2 TextureInfoPlat](../../examples/nfs-mw-recopilations/src/Speed/PSX2/Src/Ecstasy/TextureInfoPlat.hpp)
- **NFS Underground 1/2, профілювання PC-порту.** В обох графіка проходить через D3D9. У NFSU2 `d3d9_trace.c` вимірює `Present`, створення і використання ресурсів. Для MW корисні лічильники викликів, ресурси й контрольований сценарій кадру. Семантику GIF, GS VRAM і CLUT звіряти з PS2-реалізаціями. [NFSU1 README](../../examples/nfsu1-recompiled/README.md) · [NFSU2 D3D9-профіль](../../examples/nfsu2-recompiled/docs/D3D9_USAGE.md)

### Відкриті реалізації та документація

- **PCSX2, відтворення й точність GS.** Офіційний GS Dump Runner програє запис без виконання гри і порівнює результати двох збірок чи рендерерів. `GSState.cpp` дає еталон обробки GIF і передач, `GSClut.cpp` — умов завантаження палітри за `CLD` і режимів CLUT. Для MW це спосіб відокремити різницю в потоці гри від різниці в декодуванні і знайти першу помилку. [PCSX2 GS Dump Runner](https://pcsx2.net/docs/advanced/gsdumprunner/) · [GSState](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/GS/GSState.cpp) · [GSClut](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/GS/GSClut.cpp)
- **PCSX2, швидкий VU.** `microVU` має пошук уже скомпільованого мікрокоду та запуск з PC і бюджетом циклів. Для MW почати з AOT-блоків для виміряної програми меню й перевірити, скільки виконання реально покрито. [PCSX2 microVU](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/x86/microVU.h)
- **paraLLEl-GS, Vulkan compute.** Реалізація обліковує перетин текстур, CLUT і render targets у VRAM за блоками та масками й робить unswizzle у GPU. Порт `BT3_PC` описує робочий варіант підключення такого бекенду з власними замірами, прив’язаними до сцени та обладнання. Для MW перевірити коректність на тому самому захопленні, потім порівняти CPU/GPU-час і копіювання за нативної роздільності 1×. [Опис автора paraLLEl-GS](https://themaister.net/blog/2024/07/03/playstation-2-gs-emulation-the-final-frontier-of-vulkan-compute-emulation/) · [Інтеграція BT3_PC](https://github.com/c1b3r0s/BT3_PC/blob/main/README.md)

Порядок робіт і файли для змін наведено в [плані графіки](ROADMAP.md#план-відновлення-текстур-і-правильного-кадру) та [плані 50 FPS](ROADMAP.md#план-стабільних-50-fps).


## Відомі проблеми PS2Recomp та PCSX2

Джерела переглянуто під час дослідження 2026-12-01. Це звіти авторів інших портів і офіційні матеріали PCSX2. Наявність цих дефектів у поточному MW runtime цим оглядом не перевірялася. Перед зміною зіставити ревізію upstream, локальні патчі та реально викликаний шлях. Статус issue/PR може змінитися; жодне посилання нижче саме по собі не підтверджує merged fix.

| Джерело / випадок | Що описано автором | Перевірка для MW |
|---|---|---|
| [PS2Recomp #370](https://github.com/ran-j/PS2Recomp/issues/370), FIFA Street 2 | Delay slot за межею функції замінювався синтетичним NOP; губилося завантаження аргументу й падав віртуальний виклик | Аудит меж разом із фактичним результатом трансляції: слово після останньої гілки має зберігати семантику ELF. Зовнішня карта не гарантує коректності. |
| [#258](https://github.com/ran-j/PS2Recomp/issues/258), Ridge Racer V | Асинхронний стек починався там само, де стек перерваного потоку; handler затирав RA | Перевірити неперетин діапазонів SetupThread/CreateThread/callback і вкладених викликів; розрізняти base і top. Збільшення RAM не є доказом виправлення. |
| [#361](https://github.com/ran-j/PS2Recomp/issues/361), ICO PAL | HLE sceVu0MulMatrix множив джерела у зворотному порядку; перевірка з identity цього не ловила | Спочатку перевірити, чи MW викликає цей HLE. Порівняти з PAL-функцією на некомутативних матрицях, наприклад rotation + translation. |
| [#362](https://github.com/ran-j/PS2Recomp/issues/362), ICO PAL | Спільні ребра трикутників отримували подвійне покриття й повторний blend | Порахувати покриття контрольного quad/strip; звірити правило включення граничних пікселів із незалежним еталоном. Автор не заявляє перевірки точного tie-break реального GS. |
| [#360](https://github.com/ran-j/PS2Recomp/issues/360), ICO PAL | EE sceCdStatus постійно повертав READ після init, гра чекала PAUSE | Перевірити відповідність status/sync/callback реальному стану операції. Константа PAUSE придатна лише до відповідної синхронної моделі, не як загальний async-fix. |

### NFS Most Wanted: графічні сценарії

У [GameIndex PCSX2](https://github.com/PCSX2/pcsx2/blob/master/bin/resources/GameIndex.yaml) для `SLES-53857` (PAL-M3 Black Edition) записані:

| Налаштування PCSX2 | Пояснення в джерелі |
|---|---|
| `cpuCLUTRender: 1` | Фінальна корекція кольору через LUT |
| `gpuTargetCLUT: 1` | Сонце не просвічує крізь мости разом із спеціальним half-pixel режимом |
| `nativeScaling: 2` | Виправлення постефектів |
| `halfPixelOffset: 5` | Виправлення розмитості |
| `bilinearUpscale: 2` | Сонячне сяйво при масштабуванні наближене до native |
| `drawBuffering: 1` | Зменшення кількості draw і покращення продуктивності |

Такі самі записи є для `SLUS-21351`. Висновок для тестування: перевіряти палітри та LUT, залежні від результату рендерингу, сонячні ефекти, координати семплу й постобробку. Це не доказ причини відсутнього матеріалу BMW і не набір констант для копіювання в GSCpuBackend. Порівнювати з масштабом 1× і записаними налаштуваннями PCSX2.

### PAL, еталони й повторне виконання

- [PCSX2 Counters.cpp](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/Counters.cpp) — режими відеосигналу, таймери й поведінка поля. Вимірювати cadence конкретної сцени, не прирівнювати present до нового кадру.
- [PCSX2 #10756](https://github.com/PCSX2/pcsx2/issues/10756) — GT4 PAL із 480p-патчем: автор описує розходження очікувань фізики 50 Гц та режиму 59,94 Гц. Приклад класу ризику, не підтверджений баг MW.
- [GS Dump Runner](https://pcsx2.net/docs/advanced/gsdumprunner/) — повтор і порівняння GS-дампів із зображеннями відмінностей. Не відтворює весь EE/VU, потрібна ідентичність початкового GS-стану й потоку.
- [ps2autotests](https://github.com/unknownbrackets/ps2autotests) — тести з `.expected`, отриманими на PS2. ELF-тести призначені для EE, IRX — для IOP; адаптація до нашого pipeline ще запланована.

Специфікація локальних інструментів, критерії приймання та межі доказів — у [INVESTIGATION_GUIDE.md](INVESTIGATION_GUIDE.md). Загальні скарги користувачів на низький FPS не використані як доказ конкретної першопричини.
