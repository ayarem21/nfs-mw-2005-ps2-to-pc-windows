# Поточний стан і журнал досліджень

Оновлено **2026-12-04**. Ціль: `SLES-53857`, European Black Edition, штатний темп PAL і правильне зображення. [План реалізації](ROADMAP.md) · [Блокери](CURRENT_ISSUE.md) · [Гіпотези](HYPOTHESES.md).

## Актуальне резюме

| Частина | Підтверджено | Не підтверджено |
|---|---|---|
| Boot / ресурси / ввід | Збережені прогони доходять до `MainMenu.fng`; попередні boot/input проблеми усунено | Повний заїзд, career, save/load і звук |
| GS | CPU GS і локально інтегрований Vulkan paraLLEl-GS; 1×; кадр проходить GPU→CPU→OpenGL | Правильність PAL scanout, матеріалів і UI щодо незалежного еталона |
| VU1 | Інтерпретатор, manual blocks, opt-in AOT із EFU/recovery; обмежений replay меню | Повна точність ISA, покриття інших сцен і гарантований приріст |
| Продуктивність | Поточний EXE: три чисті GPU записи 4,390–4,785 нових ID/с | Cadence оригіналу; стабільний парний CPU/GPU результат цього EXE |
| Тести | Наявні final logs: **452/462**, 10 відмов в обох режимах AOT | Чиста test suite; тотожність тестового EXE поточним sources за повним provenance |
| Відтворюваність | Є робочий локальний EXE і історична перевірка патчів | Поточний Vulkan/AOT не відтворюється доведеним чистим pipeline |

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

## [2026-12-04] Рішення GPU-only і план очищення

За прямою вказівкою користувача CPU GS більше не є підтримуваною ціллю. ROADMAP доповнено R0a: видалення CPU backend/fallback/патчів/специфічних тестів, перенесення спільних перевірок, єдина структура build/runtime/artifacts та перевірене очищення дублікатів. Майбутні A/B — GPU baseline/candidate; незалежний еталон — зовнішній PCSX2/dumps. Старі CPU цифри лишаються історичними доказами. Тип зміни: план/документація; фізичного видалення або нової збірки не виконано.
