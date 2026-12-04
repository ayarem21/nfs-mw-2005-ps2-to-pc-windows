# Правила відтворюваного дослідження

Оновлено 2026-12-04. Конкретні наступні зміни й критерії — [ROADMAP](ROADMAP.md); цей документ містить тільки спільний протокол. [Блокери](CURRENT_ISSUE.md) · [Докази](STATUS.md) · [Гіпотези](HYPOTHESES.md).

## Наявне й заплановане

| Інструмент | Фактичний стан | Межі |
|---|---|---|
| query_func / memory refs | Працюють, є manifest і Ghidra fields | Непрямі targets/ABI/active overrides не виводяться автоматично |
| RecordRun / run_report | SHA EXE/ELF/logs, flags, menu boundary, skip first window | Exact EXE у ejecutar, спільний time slice/warmup/p95 — потребують R0/R1 |
| VU replay | 32 menu samples, AOT/manual differential, EFU budgets | Не arbitrary state і не незалежний PS2 oracle |
| GS replay / Vulkan | Локальні capture/replay та live backend існують | Packed GPU recorder bypass, initial VRAM і PCSX2 format adapter треба перевірити |
| Clean build | Історична перевірка старого набору | Поточний Vulkan/AOT/pin/order не підтверджені |
| Event ring / wait graph | Пропозиція | Не вигадувати CLI, яких немає |

## Один цикл

1. Вказати симптом, scene/input, ELF/EXE SHA, renderer/device/mode і H-ID. Прочитати актуальне резюме, потім потрібний історичний запис.
2. Визначити last-good boundary й наступну перевірювану межу. Наприклад: правильний GIF → неправильна CLUT generation → перший невірний draw.
3. Сформулювати очікуваний результат, який відрізняє дві гіпотези. Identity matrix, один статичний кадр або хеш без контексту часто не розрізняють реалізації.
4. Зняти короткий capture із bounded events/часом. Продуктивність міряти іншим прогоном без важкого capture/printf.
5. Виправляти клас доведеної помилки. Якщо workaround шкідливий — прибрати його, перевірити аналогічні patterns глобально; не нашаровувати нову евристику.
6. Вузький synthetic/differential test → scene run → повторний чистий A/B. Записати результат/обмеження/наступний крок у STATUS і зміну H-ID.

## Формат доказу

Кожен висновок має тип: **траса гри / аналіз коду / синтетичний тест / зовнішній звіт / гіпотеза**. Мінімум: дата, ELF/EXE, commit+dirty state, сцена/ввід, PAL/fields, params, run ID, файл і рядки/події. Зовнішній issue — кандидат, не локальний факт. `processed` replay не тотожний assertions passed, stderr line count не тотожний помилкам.

Порівнювати однакові входи й однаковий інтервал. CPU submit, GPU execution і waits можуть перекриватися; inclusive й exclusive профілі не підсумовувати без розкладу. Нові ID, VBlank, presents і pixel changes рахувати окремо.

## PAL і графіка

Cadence вимірювати для конкретної сцени. 50 полів/с самі по собі не доводять 25 або 50 нових зображень. `SMODE1/2`, CSR.FIELD, PMODE, DISPLAY/DISPFB, FRAME і VRAM generation мають належати одному snapshot. Render-target height, видима область і сигнал — різні величини; не міняти 448→512 без регістрів/еталона.

GS dump не виконує EE/VU заново. Для capture посеред сцени потрібні актуальна VRAM, registers, parser/path state і pending transfers, або доведена чиста межа. CPU shadow у GPU режимі може бути застарілим. Native packed/image paths повинні потрапити в capture так само, як raw GIF.

VU replay має включати pipeline/Q/P/flags/delay/MPG/TOP/ITOP/XGKICK стан або перевірені передумови їхньої відсутності. Збіг AOT з інтерпретатором доводить збереження перевіреної поведінки, не точність PS2. Для ISA — незалежні expected outputs.

## Запуск, середовище й збереження

Нові контрольні запуски: `scripts/ejecutar.ps1 -RecordRun -Segundos <додатне число>`, для меню — `-MainMenuBenchmark`. **Спочатку R0 exact EXE selection:** нинішній wrapper шукає дерево `nfsport/PS2Recomp`, а поточний Vulkan EXE — у `clean-recomp-check`. Не передавати заплановані, але відсутні CLI flags.

Перерахунок звітів зберігати в нову output-папку через `--out`, не перезаписувати первинні report/summary. TEMP/TMP/tool caches — тільки в межах сесії E:. PowerShell-only; `common.ps1` ще має заборонений cmd/vcvars шлях, тому pipeline потребує R0. Не запускати цей шлях як готовий.

Чисту збірку перевіряти ізольовано, зі збереженням поточного dirty tree. Manifest має пов'язати pin, ordered patch SHA, compiler/config, generated inputs, dependencies, EXE/ELF і дозволені flags. Не копіювати все environment із секретами.

## Оновлення документації

STATUS — поточні докази й короткі нові записи; великий старий журнал — archive. CURRENT_ISSUE — тільки активні блокери. ROADMAP — дії/залежності/приймання. ARCHITECTURE — runtime, architecture_map — guest addresses, known_stubs — overrides. HYPOTHESES зберігає спростування та умову перегляду; RESEARCH_EXAMPLES — зовнішні джерела.

Після змін карт/експортів/EE generation — повний `build_callgraph.py`. Лише MD-правки не потребують гри, компіляції чи регенерації. Посилання/номери рядків та узгодженість тверджень перевіряти перед завершенням.
