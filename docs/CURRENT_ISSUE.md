> **[АРХІВ / ЗАМІНЕНО 2026-12-21]:** Актуальні блокери й статуси доменів перенесено до [CAPABILITIES.md](CAPABILITIES.md) та активного Change Pack у [packs/](packs/). Цей файл збережено для історичних посилань.

# Активні блокери Vulkan / PAL

> Рішення 2026-12-04: цільова архітектура GPU-only Vulkan/paraLLEl-GS. Видалення CPU GS, fallback, CPU-only patches/tests і дубльованих робочих директорій заплановано в R0a ROADMAP. Нижче опис поточного коду не означає збереження CPU-версії.


Оновлено 2026-12-14. Детальний порядок, функції, рядки і тести — [ROADMAP](ROADMAP.md); SHA, прогони та межі доказів — [STATUS](STATUS.md).

| Пріоритет | Блокер | Доказ і наступна дія |
|---|---|---|
| R0a | Незавершений перехід GPU-only і дубльовані дерева | `gs_frontend.cpp` очищено від `m_backend`, `SIGNAL`/`FINISH` виправлено, зависання `ps2x_tests.exe` усунуто (`81 Passed / 36 Failed`, контрольний прогін `20261207T065220Z-9fde5d57` доходить до меню). Залишилося: класифікація/порт 34 GS-тестів (переведення з CPU `vram.data()` на `ReadVram` або видалення CPU-only), вилучення `gs_backend.h`/`gs_cpu_backend.*` із `gs_frontend.h` та міграція єдиного дерева. |
| R1/R7 | Readback `wait_idle()` усунуто (R7.1–R7.2 виконано); лишається оптимізація VU1/GIF та R8 | У R7 (`ps2recomp-gs-readback-ring.patch`) замінено `vkDev.wait_idle()` на 3-слотовий `ReadbackRing` + `Vulkan::Fence` (`readback_ms` у заставці знижено вдвічі, `MainMenu.fng` `6.773 ID/с` у `20261214T070638Z-683532b6`). Профіль `NFSMW_GS_GPU_PROF=1` довів, що `VU1` займає **~70–73%** часу (`6620 мс / 9020 мс`), `gifTransfer` (~95k викликів/с) **~18%**, а `readback` лише **<4%**. Далі: оптимізація VU1/GIF або R8 (PAL waits/IRQ). |
| R2–R4 | Візуальна регресія Vulkan, неправильні/відсутні матеріали й UI (вирішено для `MW_LS_Splash.fng` та `MainMenu.fng`) | R3 (`GsSetCrt` → `smode1=0x6100` PAL `512x512`) та R4 (`GIF_MODE.IMT=1` + `VIF_MSKPATH3(0)` по `EOP=1` + хост-презентація `A=0xFF`) усунули смуги scanout, рожеві текстури, чорні квадрати на мигалках і чорний екран у вікні (`20261207T080525Z-edd7e82d`). Залишилася звірка з незалежним PCSX2 PAL-еталоном (R2.1–R2.2) та перевірка заїзду (R9). |
| R2 | GPU capture / replay (вирішено для локального GPU) | Повний recorder + збереження `RegisterState` (`ps2recomp-gs-replay-register-state.patch`): `r4-replay-verify.bin` проходить `GS autonomous replay` 1:1 по 4 межах (`Passed`). Залишився незалежний PAL-еталон у PCSX2 (R2.1–R2.2). |
| R6 / R7 | R6 VU1 JIT вирішено (**7.898 ID/с**); залишаються R7 (`wait_idle`) та R8 (PAL cadence) | R6 (`ps2recomp-vu1-jit.patch`) усунув 3D-артефакти й підняв меню до **7.898 ID/с** (`20261208T132801Z-87ac7b0e`), `NFSMW_AUTO_LEFT=1` працює без зависань на **6.663 ID/с** (`20261208T132953Z-be966990`), `PS2VU1` **44/50**. Для виходу на штатний темп PAL далі потрібні R7 (асинхронний GS без `wait_idle`) та R8 (автентичні waits/IRQ). |
| R8 | Штатний PAL cadence і waits частково відновлено | R8.3 (`EeScheduler::waitForEvent` за гостьовими циклами, `ps2recomp-r8-ee-guest-deadlines.patch`, `PS2RuntimeInterrupt` 10/10) і видалення дублюючого інкременту `0x0054B8EC` з `override_sub_002088A8` перевірено (`20261214T074005Z-ecf3f638`, `7.421 ID/с`). Залишилося: реалізувати `INTC 0` при `GS_REG_FINISH` (`0x00208640` → `0x00207F30`) для відновлення нативного `0x00208350` та перевести `0x002082E0` на нативний wait після подальшого прискорення VU1. |
| R3/R4/R6 | 10 відмов у наявних final test logs | Серед них scanout, TEXFLUSH, VIF IMAGE continuation, VU JR. Порівнювати назви й assertion, а не вважати всі відмови нерелевантними. |

## Наступний практичний крок

Виконати **R0a → R1 → R2**. Потім одна заставка/один UI-елемент через однаковий потік CPU/GPU/PCSX2. Не починати зі зміни роздільності, вимкнення постобробки, повторної реалізації вже наявного ERLENG/MFP або «підняття VBlank до 60».

## Що вже не є блокером

Перехід Splash→MainMenu підтверджений; неправильні CRT overrides для `strcmp`/`fflush` виправлено історично. MixMap Little-Endian працює нативно. AOT MAC issue має пізніший фікс; не тримати його одночасно resolved і active. GPU live backend та локальний GS replay вже існують, але їхня повнота/відтворюваність ще не доведені.

## Наступний рівень після графіки

Перевірка menu navigation/pressure bytes, перший заїзд, streaming, audio/save-load. Глобальний funcmap/override аудит запускати за доказом missing-target або unsafe wrapper, за правилами AGENTS. Не оголошувати весь gameplay готовим за одним меню.
