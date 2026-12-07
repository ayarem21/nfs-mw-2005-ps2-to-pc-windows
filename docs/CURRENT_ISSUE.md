# Активні блокери Vulkan / PAL

> Рішення 2026-12-04: цільова архітектура GPU-only Vulkan/paraLLEl-GS. Видалення CPU GS, fallback, CPU-only patches/tests і дубльованих робочих директорій заплановано в R0a ROADMAP. Нижче опис поточного коду не означає збереження CPU-версії.


Оновлено 2026-12-04. Детальний порядок, функції, рядки і тести — [ROADMAP](ROADMAP.md); SHA, прогони та межі доказів — [STATUS](STATUS.md).

| Пріоритет | Блокер | Доказ і наступна дія |
|---|---|---|
| R0a | Незавершений перехід GPU-only і дубльовані дерева | `gs_frontend.cpp` очищено від `m_backend`, `SIGNAL`/`FINISH` виправлено, зависання `ps2x_tests.exe` усунуто (`81 Passed / 36 Failed`, контрольний прогін `20261207T065220Z-9fde5d57` доходить до меню). Залишилося: класифікація/порт 34 GS-тестів (переведення з CPU `vram.data()` на `ReadVram` або видалення CPU-only), вилучення `gs_backend.h`/`gs_cpu_backend.*` із `gs_frontend.h` та міграція єдиного дерева. |
| R1/R7 | Delayed async `applyDisplay [&]` (частково вирішено) | R1.1 та R1.3/R1.4 реалізовано (`override_sub_002088A8` незалежно від `PERF`; `GS::submitDisplayFlip` виконує `apply()` на EE-потоці й передає owned snapshot у чергу). Залишився synthetic delayed-worker тест R1.3, `R1.2`/`R1.5`/`R1.6` і `R7` (fence/ring без `wait_idle`). |
| R2–R4 | Візуальна регресія Vulkan, неправильні/відсутні матеріали й UI (вирішено для `MW_LS_Splash.fng` та `MainMenu.fng`) | R3 (`GsSetCrt` → `smode1=0x6100` PAL `512x512`) та R4 (`GIF_MODE.IMT=1` + `VIF_MSKPATH3(0)` по `EOP=1` + хост-презентація `A=0xFF`) усунули смуги scanout, рожеві текстури, чорні квадрати на мигалках і чорний екран у вікні (`20261207T080525Z-edd7e82d`). Залишилася звірка з незалежним PCSX2 PAL-еталоном (R2.1–R2.2) та перевірка заїзду (R9). |
| R2 | GPU capture / replay (вирішено для локального GPU) | Повний recorder + збереження `RegisterState` (`ps2recomp-gs-replay-register-state.patch`): `r4-replay-verify.bin` проходить `GS autonomous replay` 1:1 по 4 межах (`Passed`). Залишився незалежний PAL-еталон у PCSX2 (R2.1–R2.2). |
| R5–R7 | ~1,5–4,8 ID/с у меню далеко від цілі; зависання при навігації (`Left` у `MainMenu.fng`) | У контрольному прогоні `20261207T080525Z-edd7e82d` (`1.508 ID/с`, `VU1` 15.14 с за 17.03 с); при інтерактивній навігації користувача (`2026-12-07`, `Left` у `MainMenu.fng`) гра зависла (у `ejecutar.log` останні події `Cross`/`Start`, `Left` не дійшов/заблокував кадр). Потрібне профілювання R5 (VU1/GS/input loop) перед оптимізаціями R6–R7 та діагностика input/menu hang. |
| R8 | Штатний PAL cadence і waits не доведено | Три wrappers інкрементують VBlank; native handler теж існує. Спочатку bounded writer/IRQ trace, потім відновлення native waits. |
| R3/R4/R6 | 10 відмов у наявних final test logs | Серед них scanout, TEXFLUSH, VIF IMAGE continuation, VU JR. Порівнювати назви й assertion, а не вважати всі відмови нерелевантними. |

## Наступний практичний крок

Виконати **R0a → R1 → R2**. Потім одна заставка/один UI-елемент через однаковий потік CPU/GPU/PCSX2. Не починати зі зміни роздільності, вимкнення постобробки, повторної реалізації вже наявного ERLENG/MFP або «підняття VBlank до 60».

## Що вже не є блокером

Перехід Splash→MainMenu підтверджений; неправильні CRT overrides для `strcmp`/`fflush` виправлено історично. MixMap Little-Endian працює нативно. AOT MAC issue має пізніший фікс; не тримати його одночасно resolved і active. GPU live backend та локальний GS replay вже існують, але їхня повнота/відтворюваність ще не доведені.

## Наступний рівень після графіки

Перевірка menu navigation/pressure bytes, перший заїзд, streaming, audio/save-load. Глобальний funcmap/override аудит запускати за доказом missing-target або unsafe wrapper, за правилами AGENTS. Не оголошувати весь gameplay готовим за одним меню.
