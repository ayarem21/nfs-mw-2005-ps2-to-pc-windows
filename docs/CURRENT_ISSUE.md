# Поточна проблема: Чорний екран при рендерингу (GS sourceFbp=0, nb=97302)

> Дата аналізу: 2026-11-23 | Лог: `logs/ejecutar.log` (214 KB, 83 кадри)

---

## Стан системи (що вже працює)

- ✅ Рушій стабільно запускається, 6 EE-потоків активні
- ✅ Всі 48 C++ конструкторів виконано
- ✅ `loading_boot.fng` відкрито (`screenObj=0x00C77E70`)
- ✅ Пропуск `MC_Bootup.fng` реалізовано у `override_sub_00243368` (рядок 3061)
- ✅ Auto-advance `flowState=3` реалізовано у `override_sub_00244608` через `sub_0026B278`
- ✅ VRAM містить 276 KB реальних пікселів (132 сторінки ненульові)
- ✅ GS знаходить `nb=97302` (97,302 ненульових пікселя) у `sel1Fbp=0`
- ✅ 83 кадри завантажено (`[frame:upload] idx=0..83`)

---

## ⚠️ ПОТОЧНА ПРОБЛЕМА: `sourceFbp=0` = чорний екран попри `nb=97302`

### Симптоми з логу

```
[gs:diag] #60 dispFbp1=0 sel1Fbp=0 sel1Psm=2 nb1=97302 dispFbp2=0 sel2Fbp=0 sel2Psm=2 nb2=97046
           ctx0fbp=0 ctx1fbp=0
[frame:upload] idx=60 tick=62 displayFbp=0 sourceFbp=0 size=512x448 preferred=0
```

GS **знаходить** 97,302 пікселів у `FBP=0` (PSM=2 = `PSMCT16S`), але `sourceFbp=0` у
`[frame:upload]` означає, що `UploadFrame` вибирає **чорний буфер за замовчуванням** (FBP=0 порожній),
а не той FBP=0 CT16S де є пікселі.

### Перші кадри (до завантаження текстур)

```
[gs:cand-eval] fbp=0   fbw=10 psm=0  ok=1 nb=0   size=512x448  sample=(0,0,0,0)
[gs:cand-eval] fbp=0   fbw=8  psm=0  ok=1 nb=0   size=512x448  sample=(0,0,0,0)
[gs:cand-eval] fbp=404 fbw=4  psm=10 ok=1 nb=0   size=256x256  sample=(0,0,0,0)
[gs:cand-eval] fbp=128 fbw=8  psm=0  ok=1 nb=0   size=512x448  sample=(0,0,0,0)
[gs:vram-scan] totalNonZeroBytes=0 nonZeroPages=0
```

Перші ~10 кадрів VRAM ще порожня — це норма.

### Після завантаження `loading_boot.fng` (кадри 25–60)

```
[gs:upload-image] idx=4  size=64    dir=0 dbp=14920  copied=0  (CLUT 8x2)
[gs:upload-image] idx=5  size=512   dir=0 dbp=14922  copied=0  (Texture 16x16)
[gs:upload-image] idx=16 size=64    dir=0 dbp=14920  copied=0  (CLUT 8x2)
[gs:upload-image] idx=17 size=32768 dir=0 dbp=14922  copied=0  (Font 128x128 PSMT8)
```

**Критичне:** всі `upload-image` мають `copied=0` — пікселі **НЕ копіюються** у VRAM-буфер бекенду.

### Кадр #60 — є пікселі але вікно чорне

```
[gs:diag] sel1Fbp=0 sel1Psm=2 nb1=97302
[frame:upload] sourceFbp=0 preferred=0
```

GS-бекенд знаходить 97,302 пікселів у `FBP=0` із `PSM=PSMCT16S` (2), але `preferred=0` —
тобто `copySource()` з параметром `allowPreferred=false` — активний буфер ігнорується.

---

## Аналіз першопричин

### Причина A: `copied=0` — пікселі не потрапляють у VRAM-масив рантайму

Поле `copied=0` у `[gs:upload-image]` означає, що `GSCpuBackend::UploadImage` або
`GSCpuBackend::WritePixel` отримує дані з `IMAGE mode` GIF-пакета, але не записує їх
у внутрішній масив `m_vramData[]`.

**Можливі підпричини:**
1. `m_transferState.direction != 0` при надходженні GIF `IMAGE` пакета (стан `idle/completed`),
   через що `UploadImage` повертає `false` і відкидає дані.
   - На PS2 перед `IMAGE` обов'язково записується `TRXDIR=0` у регістр GS `0x53`.
   - Якщо рантайм не обробляє цей запис через `WriteReg`, `direction` залишається `3`.
2. `WritePixel` відсікає пікселі через scissor test, z-test, або alpha-test,
   хоча для FEng 2D UI ці тести мають бути вимкнені або прозорими.
3. Пікселі записуються у сторінки VRAM що не відстежуються `m_vramData` через
   неправильне обчислення `blockAddress` для формату `PSMT8` (8-bit indexed).

### Причина B: `sel1Psm=2` (PSMCT16S) ≠ реальний формат буфера

GS-бекенд знаходить 97,302 пікселів у `FBP=0 PSM=PSMCT16S`, але:
- Це може бути **той самий** помилковий кандидат що раніше давав артефактні квадрати
  (32-бітні дані FBP=0 CT32 декодовані як 16-бітний CT16S, подвоюючи кількість пікселів).
- Реальний рендер FEng відбувається у `FBP=0 PSM=PSMCT32`, але `nb=0` для CT32 —
  значить пікселі туди не потрапили.

### Причина C: Неправильний `dispfb1` / `ctx0fbp`

```
dispfb1=0x11000  → FBP=0, FBW=8, PSM=CT32
ctx0fbp=0, ctx1fbp=0
```

`ctx0fbp=0` означає що обидва контексти малюють у `FBP=0 CT32`.
Але `nb=0` для CT32 → пікселі туди не записуються.
При цьому `nb=97302` для CT16S → може бути хибне детектування як у попередньому баги
з "артефактними квадратами".

---

## Порівняння з попереднім успіхом (коміт 21b31d5)

Коли раніше виводився текст копірайту EA (`© 2005 Electronic Arts Inc. All Rights Reserved.`):
- `sourceFbp=404` (не 0) — рендер відбувався у буфер сплешу.
- `nb=92579` у `FBP=404 PSM=PSMCT16S` — реальні пікселі сплешу.
- `upload-image` **мали** ненульові `copied` значення.

Зараз різниця:
- `sourceFbp=0` (завжди) — вибирається дефолтний чорний буфер.
- `upload-image` всі `copied=0` — дані не потрапляють у VRAM масив.
- `nb=97302` у `FBP=0 CT16S` — підозрілий, може бути хибне détection.

---

## Можливі рішення

### Рішення 1 (ПЕРШЕ ДО ПЕРЕВІРКИ): Аудит `TRXDIR` запису перед `IMAGE` mode

**Файл:** `gs_cpu_backend.cpp` або `gs_frontend.cpp`

Перевірити: чи `WriteReg(GS_TRXDIR, 0)` викликається до `IMAGE` GIF-пакета.
Якщо `m_transferState.direction` = 3 (idle) при надходженні `IMAGE` → `UploadImage` повертає
`false` і відкидає 8192+ байт пікселів.

**Що перевірити:**
```
У processGIFPacket / processImageData:
  - Чи встановлюється direction=0 через запис у GS_TRXDIR (0x53)?
  - Або потрібно форсувати direction=0 при надходженні IMAGE пакета якщо BITBLTBUF вже виставлений?
```

**Якщо це причина:** Додати fallback: якщо `IMAGE` пакет приходить при `direction=3`,
але `BITBLTBUF.dbp` вже виставлений → автоматично встановлювати `direction=0`.

### Рішення 2: Перевірити чи `nb=97302 CT16S` — хибне détection

**Файл:** `gs_cpu_backend.cpp` → функція `countNonBlackPixels` / кандидат-сканер

Перевірити: чи кандидат `(fbp=0, psm=PSMCT16S)` читає дані з тих самих сторінок що
й `(fbp=0, psm=PSMCT32)`. Якщо так — 32-бітні нулі `0x00000000` при декодуванні як
16-бітний CT16S дають `R=0, G=0, B=0, A=0x80` (напівпрозорий чорний), що при перевірці
`!= 0` вважається кольоровим пікселем.

**Якщо це причина:**
- Вилучити кандидат `(fbp=0, PSM=PSMCT16S)` якщо вже існує кандидат `(fbp=0, PSM=PSMCT32)`.
- Або додати системний пріоритет: 16-бітний кандидат не може перекрити 32-бітний навіть з більшим `nb`.

### Рішення 3: Форсувати `allowPreferred=true` у `copySource()`

**Файл:** `gs_cpu_backend.cpp` → `copyLatchedHostPresentationFrame` або `Present`

З лога: `preferred=0` у `[frame:upload]` → `allowPreferred=false` при виклику `copySource()`.

**Якщо `preferred` кандидат (активний буфер що щойно малювався) містить `nb=97302`:**
- Змінити виклик `copySource()` щоб `allowPreferred=true` у всіх гілках.
- Або: якщо `bestNonBlack > 0` → завжди виводити кращий кандидат незалежно від `preferred`.

### Рішення 4: Форсований вибір sourceFbp на основі `ctx0fbp`

**Файл:** `gs_cpu_backend.cpp` → `UploadFrame` / `PresentFromLocalMemory`

З лога: `ctx0fbp=0` — поточний rendering context малює у FBP=0.
Додати логіку: якщо `ctx0fbp != 0` або `ctx1fbp != 0` і там є пікселі → вибирати той буфер.
Якщо `ctx0fbp=0` → шукати у FBP=0 CT32 (не CT16S).

### Рішення 5: Аудит `m_pendingImageBytes` після попередніх змін VIF1

**Файл:** `gs_frontend.cpp` → `processGIFPacket`

Поле `m_pendingImageBytes` було додано для коректної обробки IMAGE режиму між пакетами.
Перевірити: чи не скидається воно передчасно між пакетами завантаження текстур FEng,
що може призводити до пропуску частини байт.

**Критична перевірка:**
```
upload-image idx=0..3: size=8192 dbp=12896 — чотири пакети по 8KB (разом 32KB текстури)
upload-image idx=16  : size=64   dbp=14920 — CLUT
upload-image idx=17  : size=32768 dbp=14922 — шрифт 128x128
```
Всі `copied=0`. Якщо `m_pendingImageBytes` залишається > 0 між пакетами і наступний пакет
розбирається як IMAGE-продовження замість нового GIF тега → зміщення потоку.

---

## Пріоритет перевірки

| # | Перевірка | Складність | Шанс успіху |
|---|---|---|---|
| 1 | `TRXDIR=0` / `direction` стан при IMAGE mode | Низька | Висока |
| 2 | Хибне `nb=97302 CT16S` детектування | Низька | Висока |
| 3 | `allowPreferred=true` у `copySource()` | Низька | Середня |
| 4 | Форсований sourceFbp з `ctx0fbp` | Середня | Середня |
| 5 | Аудит `m_pendingImageBytes` / VIF1 stream | Середня | Середня |

---

## Допоміжні дані для діагностики

### Корисні адреси
| Символ | Адреса |
|---|---|
| `GS_TRXDIR` register | `0x53` (GS register index) |
| `m_transferState` direction field | у `gs_cpu_backend.cpp` |
| `loading_boot.fng` screenObj | `0x00C77E70` |
| FBP=0 CT32 кандидат | VRAM сторінка 0, `fbw=8`, `512x448` |
| FBP=14920 (CLUT) | Палітра шрифту FEng |
| FBP=14922 (Font) | 128x128 PSMT8 шрифт |

### Команди для поглибленої діагностики

```powershell
# Запустити з повним GS-трейсингом
$env:NFSMW_DIAG = "1"
powershell -ExecutionPolicy Bypass -File nfs-mw-pc/scripts/ejecutar.ps1 -Segundos 5

# Пошук TRXDIR записів у логу
Select-String -Path nfs-mw-pc/logs/ejecutar.log -Pattern "trxdir|TRXDIR|direction|transfer"

# Пошук хибного CT16S кандидата
Select-String -Path nfs-mw-pc/logs/ejecutar.log -Pattern "cand-eval.*psm=2.*nb=[1-9]"

# Перевірка copied у upload-image (мають бути > 0)
Select-String -Path nfs-mw-pc/logs/ejecutar.log -Pattern "upload-image.*copied=[1-9]"
```

---

## ✅ СТАТУС: ВИРІШЕНО (2026-11-23)

1. **Діагностика `copied=0` у `UploadImage`:**
   - Виявлено, що лог виводився на початку функції, до циклу копіювання.
   - Логування перенесено в кінець: підтверджено фактичне завантаження пікселів (`copiedPixels=2048`, `totalCopied=2048`, `copiedPixels=4096` тощо).

2. **Природа синіх артефактів та фантомних 97 302 пікселів:**
   - Підтверджено математично: 32-бітний альфа-канал `0xFF` (`PSMCT32`), прочитаний 16-бітним декодером `ReadCT16` (`PSMCT16S`), ставав значенням `(0xFF >> 2) & 31 = 31` (максимальний синій колір $B \approx 255$, $G \approx 128$, $R = 0$).

3. **Системне вирішення у `GSCpuBackend::PresentFromLocalMemory`:**
   - Введено детекцію розбіжності форматів `contextMismatch = displayIs16Bit && is32BitContext`.
   - При невідповідності 16-бітний фантомний лічильник `bestNonBlack` скидається в 0, а кандидат `FBP=0 CT16` взагалі виключається з розгляду.
   - Рантайм штатно обирає автентичний 32-бітний буфер (`sel1Psm=0`, `nb1=3122`).
   - **Результат:** Сині артефакти повністю усунено! `frame_latest.bmp` та `frame_27.bmp` містять чистий автентичний білий текст (`RGB(255, 255, 255)`, `X=[160..424], Y=[240..254]`) на чорному тлі.
