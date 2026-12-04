# Зовнішні аналоги: що перевірити в NFS MW

Перевірено онлайн 2026-12-04. Нижче **зовнішні звіти та реалізації**, а не локально доведені причини дефекту. Переносити метод і тест; код/налаштування — лише після звірки commit, API та власного шляху виконання. Локальний план — [ROADMAP](ROADMAP.md).

## 1. paraLLEl-GS — точність через модель VRAM і GS dumps

[Репозиторій Arntzen Software](https://github.com/Arntzen-Software/parallel-gs) описує незалежний Vulkan compute GS, weave/field blending і replay PCSX2 GS dumps v8. Автор прямо обмежує претензію на побітну точність інтерполяції щодо фізичного GS. RenderDoc — основний debugger. Потрібні, зокрема, timeline semaphores, descriptor indexing, 8/16-bit storage і subgroup features; перевіряти на фактичному device.

[Технічний опис Hans-Kristian Arntzen та Runar Heyer](https://themaister.net/blog/2024/07/03/playstation-2-gs-emulation-the-final-frontier-of-vulkan-compute-emulation/) пояснює відстеження VRAM hazards, GPU unswizzle й snapshots CLUT. Render-target→texture проходить через модель VRAM, що допомагає з aliasing і feedback.

**Для нас:** зберегти один правильний потік команд, справжні PCRTC й повний initial state. Спочатку довести відмінність adapter/scanout, а не переписувати GS shader. У нас pinned HEAD `cc6184af…`, і API треба звіряти саме з ним. `force_progressive` та `anti_blur` — політика показу, не обов'язкова умова Vulkan.

## 2. BT3_PC — інтеграція того самого renderer

[README c1b3r0s/BT3_PC](https://github.com/c1b3r0s/BT3_PC/blob/main/README.md), розділ experimental paraLLEl-GS: автор подає той самий GIF stream у exclusive backend і використовує fenced readback ring для Vulkan→CPU→OpenGL. Заявлені 0,06 мс readback та одна frame latency стосуються його обладнання/сцен; це не прогноз для MW. У документі також є окремі Windows/software-Vulkan обмеження — actual device слід фіксувати явно.

**Для нас:** практичний проміжний крок R7 — обмежена черга slots з fences/ID/field/stride, замість `wait_idle()` на кожному кадрі. Не переносити PS2X-прапорці BT3 у NFSMW: це інший CLI. Не приймати zero-readback benchmark за показ у вікні.

## 3. PCSX2 — еталонний workflow та особливості Most Wanted

[GS Dump Runner](https://pcsx2.net/docs/advanced/gsdumprunner/) програє дампи й формує зображення відмінностей. Це спосіб відокремити renderer від EE/VU, а не replay всієї гри. Наш NFSMW capture не є PCSX2 dump без адаптера. Native 1×, explicit renderer/gamefixes/deinterlacing і обидва PAL fields — обов'язкові дані порівняння.

У [GameIndex.yaml, SLES-53857](https://github.com/PCSX2/pcsx2/blob/master/bin/resources/GameIndex.yaml) (текст, прочитаний 04.12, L24965–24974) наведено:

| Налаштування PCSX2 | Для якої поведінки наведене | Наш тест |
|---|---|---|
| `bilinearUpscale: 2` | sun glare textures | Спершу native 1×, потім sampling/масштаб |
| `halfPixelOffset: 5` | розмиття | координати sprite/viewport; не додавати magic offset без trace |
| `nativeScaling: 2` | post effects | render-target dimensions/feedback |
| `cpuCLUTRender: 1` | final colour LUT | `RenderMWVisualLook`, CLUT generation і sampling |
| `gpuTargetCLUT: 1` | сонце під мостами | depth→palette/target dependencies, occlusion |
| `drawBuffering: 1` | менше draw calls | batching тільки після correctness, з hazard boundaries |

Це hardware-renderer policy PCSX2, **не значення для копіювання в paraLLEl-GS**. GameIndex у web індексі не є зафіксованим commit еталонного запуску: під час R2 зберегти точну версію реально використаної збірки.

[GSState.cpp](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/GS/GSState.cpp) та [GSClut.cpp](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/GS/GSClut.cpp) — наступні точки порівняння transfer/CLD semantics. Повний line-by-line аудит цих двох файлів у цій сесії не виконано.

## 4. God of War PS2 recomp — VU1 і вимір гри

[KIexster/god-of-war-recomp](https://github.com/KIexster/god-of-war-recomp) повідомляє про native VU1 для блоків сцени на кораблі, окремий облік `vid::Flip` і ще не досягнуту стабільну ціль 60 у важких сценах. Автор наводить близько 53–56 flip/s для нерухомої камери; це не гарантовані показані кадри MW.

**Для нас:** сценозалежне покриття VU, контрольований input і вимір критичного шляху. `0x002088A8` у MW — інша функція й інший ABI, потрібні власні readiness/ID докази. Локальні матеріали: [PCSX2 GS integration](../../examples/god-of-war-recomp/docs/PCSX2_GS.md), [probe](../../examples/god-of-war-recomp/tools/render/pcsx2_probe/README.md), [performance](../../examples/god-of-war-recomp/docs/RENDIMIENTO.md). Це орієнтири для наступного code comparison, не доказ, що їхні patches уже інтегровано.

## 5. microVU і апаратні ISA-тести

[PCSX2 microVU](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/x86/microVU.h) — орієнтир для програми/стану/бюджету VU; локальний AOT треба валідовувати з microcode generation, pipeline states і invalidation після MPG. Сам відсоток скомпільованих blocks не показує частку часу без interpreter.

[unknownbrackets/ps2autotests](https://github.com/unknownbrackets/ps2autotests) надає тести з результатами на PS2. Для нас це незалежний контроль ISA, на відміну від AOT-versus-interpreter, які можуть ділити одну помилку. Вибрати релевантні EE/VU ELF і expected outputs; IOP IRX потребують окремої інфраструктури. Адаптацію ще не виконано.

## Відомі проблеми PS2Recomp та PCSX2

Перед scheduler/core fix перевіряти історію й локальний affected path.

| Зовнішнє джерело | Що повідомлено | Застосовність / крок |
|---|---|---|
| [PS2Recomp PR #396](https://github.com/ran-j/PS2Recomp/pull/396), прочитано 04.12 | Набір FIFA Street 2 fixes: resume entries не мають перекривати entries функцій; unwinding після checkpoint; PAL/VIF/PATH ordering | Не брати весь PR механічно. Звірити translator/runtime і тести; особливо native waits та wrapper resume у R8. |
| [PS2Recomp #423](https://github.com/ran-j/PS2Recomp/issues/423), прочитано 04.12 | На `e563698` порядок timer/VBlank залежав від host wake time; у автора 37 запусків давали різні traces | Локальний HEAD той самий, `waitForEvent` містить host-deadline comparison. Потрібен synthetic guest-order test і game trace; причинність для MW не доведена. |
| [#370](https://github.com/ran-j/PS2Recomp/issues/370), історичний каталог | Втрата delay slot на межі функції | Перевіряти translated instruction, не лише funcmap. Цей issue повторно детально не перевірено 04.12. |
| [#258](https://github.com/ran-j/PS2Recomp/issues/258), історичний каталог | Перетин async stack і RA corruption | Аудит реальних base/top і nesting, RAM expansion не лікує доказово. |
| [#361](https://github.com/ran-j/PS2Recomp/issues/361), історичний каталог | Порядок матриць у HLE ICO PAL | Встановити досяжність HLE у MW; тест rotation×translation. |
| [#362](https://github.com/ran-j/PS2Recomp/issues/362), історичний каталог | Подвійне покриття спільних ребер | Synthetic quad/strip + alpha; не вважати новий renderer точним без тесту. |
| [#360](https://github.com/ran-j/PS2Recomp/issues/360), історичний каталог | CD status READ/PAUSE | Status/sync/callback мають відповідати завершенню; не hardcode PAUSE для async. |
| [PCSX2 #10756](https://github.com/PCSX2/pcsx2/issues/10756), історичний каталог | GT4 PAL/480p timing | Клас ризику фізика/відеорежим, не підтверджена помилка MW. |

Історичні рядки збережено як кандидати, а не видано за новий ресьорч/перевірені локальні причини.

## Інші локальні аналоги й межі використання

- [NFS MW decompilation](../../examples/nfs-mw-recopilations/README.md): `config/SLUS-21351/symbols.txt`, `symbols/PS2/PS2_functions.nothpp`, `PS2_globals.hpp`, `PS2_types.nothpp` — назви й структури. PAL piecewise mapping не дозволяє сліпо переносити адреси/ABI.
- [NFSU1](../../examples/nfsu1-recompiled/README.md) і [NFSU2 D3D9 usage](../../examples/nfsu2-recompiled/docs/D3D9_USAGE.md): x86/D3D9, споріднені ресурси/engine і pacing. Не є еталоном PS2 GIF/CLUT/VU або ціною GS кадру.
- Найближчий архітектурний аналог для **наступної конкретної зміни** — BT3 fenced readback; для **точності** — PCSX2/paraLLEl-GS dump workflow; для **CPU bottleneck** — VU state-aware compilation. Кожен напрям залежить від R0/R1 provenance та вимірів.
