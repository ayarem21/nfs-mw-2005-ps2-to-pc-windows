# Реєстр гіпотез і меж доказів

Оновлено 2026-12-04. `supported` означає підтримку лише у вказаній області. Типи доказів: траса гри, аналіз коду, синтетичний тест, зовнішній звіт, гіпотеза. Нова інформація має перевагу над старим записом; спростовані пояснення не повторювати без зазначеної умови перегляду. Машинної інтеграції цього реєстру з query_func поки немає.

| ID / стан | Твердження | Доказ, межі й наступна перевірка |
|---|---|---|
| H-001 / refuted | MixMap SLES потребує big-endian byteswap/відключення | Історичний аналіз і прогони 26.11: Little-Endian, нативне виконання відновлено. Перегляд лише для іншого доведеного формату/нової помилки native parser. |
| H-002 / refuted | Сам `TRXDIR=3` після UploadImage доводить втрату текстур | Аналіз 30.11: нормальний post-transfer стан можливий. Перегляд тільки з ordered before/after registers і IMAGE bytes; не форсувати 3→0. |
| H-003 / refuted | Частота present / pixel changes дорівнює FPS гри | Історичний run `20261130T143331Z-4e32f778`, stdout 430–1374: покази без ID. Потрібна атрибуція завершення, ready resource й полів; R1/R2. |
| H-004 / supported, історично | FRONTB alignment викликав 16-byte shift | Дослідження allocator і гра 26.11; це не причина будь-якого нового material defect. Новий дефект вимагає власної адреси/flags/байтів. |
| H-005 / open | Фрагментація 24-bit IMAGE втрачає хвіст пікселя | Аналіз 30.11 і ризики adapter 04.12. Ще немає прив'язки до draw MW. R4: 48 bytes vs 3×16, transfer cursor і великий NLOOP. |
| H-006 / supported, історично; поточна причина open | Scanout може читати не ту VRAM generation | Run `20261130T145536Z-a5094964`, events 200/263/267; committed packet зменшив історичний ризик. Поточний GPU має іншу scanout policy; R2/R3, не переносити CPU fallback автоматично. |
| H-007 / supported у досліджених профілях | VU1 — великий CPU cost меню | Профіль 02.12: inclusive містив XGKICK; профіль 03.12 має AOT guard details. R5: один post-ready ID/time slice та exclusive totals. Не додавати nested GS двічі. |
| H-008 / supported, обмежено | Replay достатній для наявних 32 menu samples | Final logs 03.12, L532–535 та відповідний тест. Не доводить arbitrary pending-state capture, splash/race чи точність PS2. Розширювати сцени/стан/budgets; skipped не pass. |
| H-009 / supported для R0 | Уся поточна збірка відтворюється з pin+patches | Ізольована збірка `nfsport/temp/r0-verify` 04.12 з `e5636981` + 21 патч + `parallel-gs` зібрала `f7a56532…`, `ps2x_tests` 452/462, прогін `20261204T094340Z-c864c359` дійшов до `MainMenu.fng`. |
| H-010 / supported, обмежено | AOT після MAC fix збігається на перевірених menu inputs | Пізніші EFU final logs 03.12: AOT=0/1, 452/462, entry 0220 budget 60/61/65 hashes збігаються. 10 failures, включно JR, лишаються; це не загальна точність ISA. |
| H-011 / open | Vulkan спричинив падіння FPS | Старий same-EXE CPU→GPU→CPU показував GPU приріст; новіші GPU-only runs різних EXE дають перекривні 4,39–4,79 ID/с. Потрібен актуальний same-EXE renderer A/B, R5. |
| H-012 / supported як виправлення R1.1 | PERF раніше змінював шлях фіксації кадру | `nfs_overrides.cpp:3086`: умову `isPerfEnabled() &&` прибрано (07.12); публікація кадру тепер однакова при PERF=0/1. |
| H-013 / open | Forced scanout / CT16→CT32 підміна пояснює дефект Vulkan | `gs_parallel_backend.cpp:369–414`: політика існує, але немає matching PAL dump. R3: raw registers, fields, VRAM generation, differential replay. |
| H-014 / mitigated у R2.3; replay check open | GPU packed capture був неповний на fast branch | `gs_frontend.cpp`: `processNativePackedGIFPacketImpl` тепер записує у `s_gsReplayRecorder` (`evType=2u`) і оновлює `m_knownFramePsmByFbp` перед `gifTransfer`. Ще потрібна перевірка нового GPU capture / replay (R2.5). |
| H-015 / supported як факт коду; cost open | Presentation серіалізує GPU через device-wide wait | `gs_parallel_backend.cpp:460`. R5 виміряти ms/ID; R7 fence/ring із ownership. Не гарантує великий FPS виграш, якщо домінує VU. |
| H-016 / open | Ручні VBlank writers ламають PAL timing | `find_memory_refs.py 0x0054B8EC` показав wrappers і native writer `0x002085BC`. Спільна наявність не доводить дублювання в кожному кадрі. R8: writer/IRQ/thread timeline перед видаленням. |
| H-017 / mitigated в R1.3/R1.4; тест open | Async flip callback міг пережити locals і викликати guest ctx на іншому потоці | `gs_frontend.cpp`: `GS::submitDisplayFlip` тепер виконує `apply()` на EE-потоці та кладе в чергу лише value-captured snapshot (`request`, `csr`, `smode1`, `knownPsm`). Потрібен окремий delayed-worker тест R1.3. |
| H-018 / supported для перевіреного GPU-only кандидата | Порожній snapshot display спричинив чорний committed frame | Код `submitDisplayFlipImpl` заповнював request лише для CPU backend. У [capture до](../logs/runs/20261204T151743Z-b4a3fbac/stdout.log) L891/L1166 tick/SMODE2 нульові; після [виправлення](../patches/ps2recomp-gs-presentation-request.patch) [capture](../logs/runs/20261204T151930Z-bd0e85f9/stdout.log) L891/L1122 має реальні регістри й видиме меню. Точність решти рендеру відкрита. |
| H-019 / supported (перевірено на грі й BMP) | Рожеві текстури в `MainMenu.fng` та чорні квадрати на мигалках спричинені миттєвим зливанням 2.4 МБ `PATH3` замість покрокового `IMT=1 + MSKPATH3(0)` | `ExecuteRenderStageQueue` (`0x002080B0`) вмикає `GIF_MODE.IMT=1`, запускає `D2_CHCR` (`2.4 МБ`, `33` `EOP=1` групи), а `VIF1` дозує їх через `FLUSHA → MSKPATH3(0) → 160 NOP → MSKPATH3(1)`. Виправлення в патчі №28 (`ps2recomp-vif1-imt-path3-eop.patch`) повністю прибрало рожеві блоки та чорні мигалки (`r4-3dmenu-eop-b0.bmp`, `r4-3dmenu-eop2-b0.bmp`). |
| H-020 / supported (перевірено на грі й вікні) | Чорний екран у центрі вікна при чистому BMP-дампі спричинений `BLEND_ALPHA` на пікселях з `FB_ALPHA=0` | У `r4-3dmenu-eop2.bin` центр кадрового буфера мав `A=0`, лівий край `A=72`, меню `A=127`. `ps2_runtime.cpp` копіював сирий альфа-канал у Raylib-текстуру, а `DrawTexturePro` блендив її на чорний фон. Патч №29 (`ps2recomp-host-scanout-opaque-alpha.patch`) виставляє `A=0xFF`, як на апаратному PS2 CRTC; підтверджено в `20261207T080525Z-edd7e82d` і візуально у вікні. |

## Де шукати докази

- Свіжі SHA, шість runs, exact stdout windows, test logs: [STATUS](STATUS.md).
- Старі експерименти 23.11–03.12: [історичний STATUS](archive/STATUS_THROUGH_20261203.md); дата/заголовок зберігають контекст, старе твердження не переважає цей реєстр.
- H-006: [stdout](../logs/runs/20261130T145536Z-a5094964/stdout.log), L759/L1089/L1109; H-003: [stdout](../logs/runs/20261130T143331Z-4e32f778/stdout.log).
- Upstream candidates і межі застосовності: [RESEARCH_EXAMPLES](RESEARCH_EXAMPLES.md#відомі-проблеми-ps2recomp-та-pcsx2).

Логи й dumps поза Git; у свіжому клоні можуть бути відсутні. Посилання без доступного артефакту не означає повторної перевірки. Невідомі SHA/scene/input у давньому записі не домислювати.
