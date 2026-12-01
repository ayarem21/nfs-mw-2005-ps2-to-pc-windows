# Поточні проблеми графіки та продуктивності

> Аудит 2026-11-30 спирається на поточний код і збережені прогони 27–29.11.2026.

## Два активні напрями

| Проблема | Що вже відомо | Перший крок |
|---|---|---|
| **Повільне меню** | Синтетичний тест підтверджує ID та парність у GS latch і його копії. У 120-секундному прогоні всі 6 541 показ залишилися без ID. Траса обох PAL-полів підтвердила, що scanout вибирає сторінку 0 або 128 за сталого `DISPFB1/2=0/0`. У трьох із 21 знімка RGBA розійшлися зі знімком VRAM на межі `VRAMView`. | Почати перевірку гарячого входу VU1 за часом виконання, станом і GIF. Узгоджений ID у вікні потрібен для підтвердження приросту FPS. [Траса GS](../logs/runs/20261130T145536Z-a5094964/stdout.log#L1095) · [План 50 FPS](ROADMAP.md#план-стабільних-50-fps) |
| **Відсутні текстури та неправильний кадр** | У попередніх запусках заставка й 3D-фон меню вже рендерились. Для відсутніх матеріалів і 2D-шару місце першої розбіжності ще відкрите. | Захопити `MainMenu.fng` у PCSX2 і в порті. Простежити один відсутній матеріал та один UI-елемент через draw, GIF, VRAM, CLUT і scanout. [План відновлення графіки](ROADMAP.md#план-відновлення-текстур-і-правильного-кадру) |

Історичне `dir=3, copiedPixels>0, totalPx=0` слід читати разом зі станом **до** виклику `UploadImage`. У поточному коді такий запис з’являється після штатного завершення Host→Local. Виправлений 16-байтовий зсув у заставці стосувався вирівнювання `FRONTB.LZC`. Підстави перевірити окрему втрату фрагмента 24-бітного пікселя описано в [журналі аудиту](STATUS.md#2026-11-30-аудит-низького-fps-і-дефектів-текстур).

Контрольні запуски меню зберігати через `ejecutar.ps1 -RecordRun -MainMenuBenchmark`. Звіт розрізняє зміни пікселів, виклики показу та підтверджені ID. Вікна, де всі покази залишилися без ID, не дають значення FPS. [Команди та формат доказів](ROADMAP.md#контрольні-прогони-і-звіти)

---

## Попередній блокер та Phase 3.5 ВИРІШЕНО ✅ (`MW_LS_Splash.fng` → `MainMenu.fng`)

- ✅ **Виправлено конвеєр вводу (`0x004A6AD8` / `0x004A73C8`):** Замінено хибний `override_strncpy` на `override_strcmp` за адресою `0x004A6AD8` та прибрано хибний оверрайд `override_strlen` із Sony newlib `fflush` (`0x004A73C8`). Таблиця дій `0x00572500` більше не пошкоджується під час `qsort`, `InputMapping::ctor` будує 56 вузлів, `START` (`0x0800`) розблоковує `MW_LS_Splash.fng` і відкриває **`MainMenu.fng`** (`pkg=0x060E06B0`).
- ✅ **Завершено Phase 3.5 (`compilar.ps1` + `nfs_overrides.cpp`):**
  - Усі 4 regex-ін'єкції зі скрипту збірки перенесено у чисті C++ оверрайди (`override_sub_00161058`, `override_sub_00161210`, `override_sub_002BAEB8`, `override_sub_0015A760`).
  - Видалено мертві/надлишкові заглушки (`override_sub_00327B40`, `override_sub_00327B48`, `override_ret1`; `0x00327A08`/`B40`/`B48` працюють нативно) та тимчасові `[nfsmw-pad]`/`[nfsmw-fe-in]` трасери.
- ✅ Верифіковано 125-секундним прогоном: чистий [`ejecutar_err.log`](../logs/ejecutar_err.log), `frame #1380` (`nb1=185445`), у [`frame_latest.bmp`](../logs/frame_latest.bmp) рендериться 3D BMW M3 GTR фон головного меню.

---

## Суміжні задачі меню

1. **Навігація та 2D FEng інтерфейс `MainMenu.fng`:**
   - Перевірити рендер 2D UI пунктів головного меню поверх 3D фону в `MainMenu.fng`.
   - Додати синтез байтів аналогового натиску (`0xFF`) у буфері DualShock 2 (`updateNfsPadData`) для лицьових кнопок (`Cross` / `Circle` / `Triangle` / `Square`), оскільки у таблиці `0x4ECED0` вони мають `type=1`.
2. **Глобальне розрізання вбудованих vtable/прологів у `config/funcmap.csv`:**
   - Продовжити аудит функцій на кшталт `0x001E9738`, `0x001EAD70`, `0x00140B18`, `0x001D5230`, `0x001ED4D0`, `0x001EE8B0`, `0x001F0CF0` для заміни C++ дублікатів нативно перекомпільованим кодом.

---

## Архітектурне тло (історичний лог 23.11.2026 — вирішено)

> Нижче збережено довідковий аналіз попереднього стану до впровадження системних патчів.

- ✅ Рушій стабільно запускається, 8 EE-потоків активні
- ✅ Всі 48 C++ конструкторів виконано
- ✅ `loading_boot.fng` відкрито (`screenObj=0x00C77E70`)
- ✅ Пропуск `MC_Bootup.fng` реалізовано у `override_sub_00243368` (рядок 3061)
- ✅ Auto-advance `flowState=3` реалізовано в `override_sub_00244608` через `sub_0026B278`
- ✅ Fast-forward до `MW_LS_Splash.fng` спрацював: `Fast-forwarding BootFlow queue from 'MC_Bootup.fng' directly to MW_LS_Splash.fng`
- ✅ `MW_LS_Splash.fng` успішно відкрито: `PushScreen RETURNED: v0=0x00634344`
- ✅ VRAM містить ~3122 ненульових пікселів (CT32, `FBP=0`, `fbw=8`)
- ✅ GIF/DMA активні: `dma=689, gif=344` (tick=5760)
- ✅ 360 кадрів відрендеровано (`*** Frame #360 finished ***`)
- ✅ Сині артефакти усунено: `contextMismatch` детектор + `bestNonBlack` фолбек виправлено

---

## Історичний розбір чорного екрана `MW_LS_Splash.fng`

Розділ містить джерела й гіпотези з 23.11.2026. Рішення щодо поточних змін визначає план Phase 4. Евристику `TRXDIR=3` → Host→Local або примусовий повтор переходу BootFlow за результатами цього старого прогону відхилено.

### Симптоми з лога (23.11.2026 19:xx)

```
[gs:cand-eval] fbp=0   fbw=8  psm=0  ok=1 nb=3122 size=512x448 sample=(29,29,29,255)
[gs:cand-eval] fbp=128 fbw=8  psm=0  ok=1 nb=0    size=512x448 sample=(0,0,0,0)
[gs:cand-eval] fbp=404 fbw=4  psm=10 ok=1 nb=0    size=256x256 sample=(0,0,0,0)

[gs:diag] #120 dispFbp1=0 sel1Fbp=0 sel1Psm=0 nb1=3122 ctx0fbp=0 ctx1fbp=0
[frame:upload] idx=120 tick=124 displayFbp=0 sourceFbp=0 size=512x448 preferred=0

[gs:upload-image] idx=18 size=8192 dir=3 dbp=12896 rrw=64 rrh=32 copiedPixels=2048 totalCopied=2048 totalPx=0
[gs:upload-image] idx=22 size=64   dir=3 dbp=14920 rrw=8  rrh=2  copiedPixels=16   totalCopied=16   totalPx=0
[gs:upload-image] idx=23 size=512  dir=3 dbp=14922 rrw=16 rrh=16 copiedPixels=256  totalCopied=256  totalPx=0
```

GS-бекенд знаходить `FBP=0, PSM=CT32, nb=3122` пікселів та обирає його як sourceFbp=0 — але відображуваний вміст відповідає лише ~3122 пікселям (розміром приблизно 55x56 пікс у лівому куті) на 512x448 чорному фоні.

Решта кадру залишається чорною — `MW_LS_Splash.fng` повинен заповнювати весь екран.

---

## Аналіз першопричини

### Історична гіпотеза A про `upload-image dir=3`

```
dir=3 = TRXDIR_DEACTIVATED (мав бути dir=0 = Host→Local)
copiedPixels=2048, totalPx=0
```

- `dir=3` означає, що регістр `TRXDIR` ще **не записано** або записано `0x03` (деактивований стан).
- Пікселі копіюються у внутрішній C++ буфер через `WritePixel`, але `totalPx` (лічильник для VRAM-scan) = 0.
- **Причина**: `UploadImage` накопичує пікселі в очікуванні фактичного запису TRXDIR=0, але гра записує TRXDIR лише як частину GIF PATH3 пакету. Якщо парсер PATH3 не обробляє `A+D` запис у TRXDIR=0 перед завантаженням пікселів — вони не потрапляють у VRAM.
- **Файл для перевірки**: `ps2xRuntime/src/gs_cpu_backend.cpp` — функція `UploadImage` / `WritePixelsToVRAM`.

### Проблема B: `nb=3122` — лише шрифт FEng, без спрайтів Splash

```
FBP=0, PSM=CT32, nb=3122 — 3122 ненульових пікселів
FBP=14920, PSM=PSMT8 (CLUT) — CLUT палітра шрифту
FBP=14922, PSM=PSMT8 — 128x128 растровий шрифт
```

Присутні тільки: 3122 пікселів CT32 (шрифт/loader) + CLUT + font atlas.
**Відсутні**: великі текстури Splash (`MW_LS_Splash.fng` — повноекранна картинка ~512x448 CT16).

Лічильник фіксував вміст вибраного кадрового буфера. Стан текстурних сторінок і наявність примітивів потребували окремого заміру.

### Проблема C: `flowState=3` залишається 3 після виходу на Splash

```
[nfsmw-fe] FE::Update #360: flowState=3 queue=0x022D17B0 scr=[0, 0, 0]
```

Незважаючи на те що `MW_LS_Splash.fng` відкрито (`PushScreen` повернув `v0=0x634344`), `flowState` залишається 3. Ймовірно `FE::Update.flowState` ще не оновився після PushScreen.
- Поле `scr=[0, 0, 0]` — масив екранів (можливо ще не оновлено до нового стеку).
- Це може бути нешкідливим, якщо `OpenScreen` / `FindLoadedFng` вже обробили перехід.

---

## Пріоритет виправлень

| # | Проблема | Файл | Пріоритет |
|---|----------|------|-----------|
| 1 | `upload-image dir=3` — текстури не потрапляють у VRAM | `gs_cpu_backend.cpp` / PATH3 parser | **КРИТИЧНО — BLOCKER** |
| 2 | `nb=3122` — лише шрифт, Splash-текстури відсутні у VRAM | `gs_cpu_backend.cpp` / `UploadImage` | Залежить від #1 |
| 3 | `flowState=3` не виходить після PushScreen Splash | `nfs_overrides.cpp` / `override_sub_00244608` | Середня |

---

## Гіпотези та рішення

### Гіпотеза 1 (BLOCKER): PATH3 GIF пакети не парсяться до TRXDIR запису

**Суть:** GIF PATH3 stream пересилає текстури через `TRXPOS`, `TRXREG`, `TRXDIR=0`, `IMAGE DATA`.
Якщо GIF парсер `GSCpuBackend::ProcessGifPacket` не обробляє `A+D` запис `0x53=TRXDIR` правильно перед блоком даних — `dir` залишається 3 (деактивований).

**Уточнення після аудиту.** Зіставляти `A+D` до `0x53` і фрагменти `IMAGE` у порядку GIF. Використовувати обмежену діагностику з кешованим прапорцем. Стан `TRXDIR=3` залишати деактивованим до нового запису напряму.

### Гіпотеза 2: GIF PATH1/PATH2 — VIF1 stream

**Суть:** Частина текстур може передаватися через VIF1 DIRECT/DIRECTHL (не через PATH3), де GIF пакет формується VIF1 рушієм окремо.
Якщо `ps2recomp-vif1-image-stream.patch` не обробляє всі DIRECT команди — деякі текстурні блоки пропускаються.

**Рішення B:** Перевірити `vif=2` (лише 2 VIF трансфери за 360 кадрів) — підозріло мало для Splash екрану. Додати лог у VIF1 DIRECT handler.

### Гіпотеза 3: `flowState=3` — зависання FE

**Суть:** `s_triggeredBootFe=true` після першого виклику `sub_0026B278`. Якщо `sub_0026B278` не змінює `flowState` — наступні кадри FE::Update все одно бачать `flowState=3` і нічого не роблять.

**Подальший результат.** Журнал від 23.11.2026 фіксує, що ранній `sub_0026B278` завершував чергу BootFlow передчасно. Після вилучення цього виклику `flowState=3` штатно лишався активним на заставці. [Журнал BootFlow](STATUS.md)

---

## Поточний стан BMP кадрів

| Кадр | Час | Вміст |
|------|-----|-------|
| `frame_1.bmp` - `frame_3.bmp` | 19:15:27 | Чорний (`nb=0`) |
| `frame_27.bmp` | 19:15:33 | 3132 пікселів (шрифт FEng) |
| `frame_60.bmp` | 19:15:36 | 3112 пікселів |
| `frame_120.bmp` | 19:16:24 | 3132 пікселів |
| `frame_180.bmp` | 19:16:25 | 3132 пікселів |
| `frame_latest.bmp` | 19:16:25 | 3132 пікселів |

**Висновок:** Всі кадри після frame_27 показують однакову картину — лише шрифт (~55x56 пікс CT32), без Splash-текстур.

---

## Довідкові адреси та регістри

| Символ | Адреса |
|--------|--------|
| `GS_TRXDIR` register index | `0x53` |
| `loading_boot.fng` screenObj | `0x00C77E70` |
| `MW_LS_Splash.fng` node | `0x022D1850` |
| BootFlow queue | `0x022D17B0` |
| FBP=0 CT32 render buffer | VRAM сторінка 0, `fbw=8`, `512x448` |
| FBP=14920 (CLUT шрифту) | Палітра FEng шрифту |
| FBP=14922 (Font atlas) | 128x128 PSMT8 шрифт |
| `flowState` guest адреса | `0x00573E50` |
| `FE::Update` override | `override_sub_00244608` |
| `BootFlow::PushScreen` override | `override_sub_00243368` |

---

## Команди для поглибленої діагностики

```powershell
# Перевірити GIF PATH3 TRXDIR=0 записи
Select-String -Path nfs-mw-pc/logs/ejecutar.log -Pattern "trxdir|TRXDIR|gif-path3|GIF.*path"

# Перевірити VIF DIRECT handler записи
Select-String -Path nfs-mw-pc/logs/ejecutar.log -Pattern "vif.*direct|DIRECT|vif=|VIF1"

# Перевірити copied>0 у upload-image
Select-String -Path nfs-mw-pc/logs/ejecutar.log -Pattern "upload-image.*copied=[1-9]"

# Аналіз BMP кадру після Splash відкриття
python nfs-mw-pc/tools/analyze_bmp.py nfs-mw-pc/logs/frame_latest.bmp
```
