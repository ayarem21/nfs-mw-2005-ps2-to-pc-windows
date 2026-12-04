# PS2Recomp Patches for Need for Speed: Most Wanted

Оновлено 2026-12-04: каталог тематичних патчів PS2Recomp. Досліджений локальний runtime має HEAD `e5636981…`, але `common.ps1:14` декларує `c5a9d025…`. Поточна clean-відтворюваність **не підтверджена**; див. [R0](../docs/ROADMAP.md#r0-зберегти-робочий-стан-і-зробити-його-відтворюваним).

## Порядок і розбіжність із pipeline

1. `ps2recomp-fast-link.patch` — вимикає `/GL`, `/LTCG` та `/OPT:ICF` у `ReleaseMode.cmake` для швидкого лінкування.
2. `ps2recomp-incremental-codegen.patch` — інкрементальна генерація C++ у `ps2_recompiler.cpp` зі збереженням часових міток.
3. `ps2recomp-disc-layout.patch` — `.disc_layout` і LBA-обслуговування секторів для `sceCdRead`.
4. `ps2recomp-vfs-stdio.patch` — маршрутизація `stdout`/`stderr` у `ps2_vfs.cpp`.
5. `ps2recomp-vif1-image-stream.patch` — обробка розбитих `IMAGE`-потоків у `ps2_vif1_interpreter.cpp`.
6. `ps2recomp-mmi-shuffle.patch` — виправлення `PEXEW`/`PEXEH`/`PEXCW` у `mmi_translation_helpers.cpp` і `ps2_runtime_macros.h`.
7. `ps2recomp-isa-and-runtime-fixes.patch` — системні виправлення ISA й рантайму (`COP1_S_SQRT`, `MMI_PSLLH/PSRLH/PSRAH`, `PADDUH/PSUBUH`, `PSLLVW/PSRLVW/PSRAVW`, `PABSW/PABSH`, VU0 `VRNEXT/VSQI/VSQD`, 31-bit `rand()`, `FE_TONEAREST` у `finishXgkick`).
8. `ps2recomp-ram-128mb.patch` — розширення гостьової RDRAM до 128 МБ із перенесенням стека.
9. `ps2recomp-cop0-count.patch` — коректне просування `COP0 Count` у `ps2_runtime.cpp`.
10. `ps2recomp-sparse-function-table.patch` — розріджена таблиця оверрайдів поза щільним діапазоном у `ps2_runtime.cpp`.
11. `ps2recomp-video-standard-vblank.patch` — вибір періоду VBlank (PAL 20 000 мкс / NTSC 16 683 мкс) після `SetGsCrt` та батчинг таймерів в `EeScheduler`.
12. `ps2recomp-window-present-profile.patch` — діагностика `[perf:present]`, `[perf:frame-id]`, `[perf:vu1]`, `[perf:ee]`, `[guest-branch]` у `ps2_runtime.cpp`.
13. `ps2recomp-gs-cpu-opt.patch` — оптимізації `GSCpuBackend` та `GSMem` (`DecodedTexCache`, `BandPool`, `FastMode`, `COLCLAMP`, `PageTable*`, дробові UV спрайтів із `FST=1`).
14. `ps2recomp-gs-committed-frame-packet.patch` — `knownFramePsmByFbp`, `m_displayFlipId`, незмінний `PresentationFrame` на завершеній межі кадру (`submitDisplayFlip` / `latchHostPresentationFrame`), лічильники `[perf:gs-flip]` і тести `ps2_gs_tests.cpp`.
15. `ps2recomp-vu1-lower-jr-hazard.patch` — виправлення pipeline hazard `ISUB + JR/JALR` у `ps2_vu1_lower.cpp` (`m_state.vi[is]`).
16. `ps2recomp-vu1-interpreter-base.patch` — оптимізації петлі `VU1Interpreter` (`ps2_vu1_detail.h`, `ps2_vu1_upper.cpp`, `ps2_vu1_core.cpp`), маска готовності `VI`, `[verify:vu1]`, `NFSMW_VU1_PAIR_PROFILE`, `NFSMW_VU1_CAPTURE_DIR` та виправлення `normalizeFmacExactResult` / `applyFmacOp`.
17. `ps2recomp-vu1-hot-blocks-menu.patch` — нативні прискорювачі 7 гарячих ділянок `MainMenu.fng` (`0x22D0`, `0x1F50` включно з `XGKICK`, `0x1C58`, `0x1778`, `0x0F90`, `0x1348`, `0x14A0`), 1:1 тести у `ps2_vu1_tests.cpp` та маловитратне профілювання `NFSMW_VU1_PROFILE=1` / перемикач `NFSMW_VU1_HOT_BLOCKS`.
18. `ps2recomp-dma-perf-profile.patch` — маловитратні лічильники `[perf:dma]` у `ps2_memory.cpp` (`vif1_ms`, `gif_ms`, `drain_ms` під `NFSMW_PERF=1`).
**Поза ordered list (ще не підключений):** `ps2recomp-vu1-aot-menu.patch` — інтеграція статичного AOT (`#include "ps2_vu1_aot_menu.inc"` під `NFSMW_VU1_AOT=1`), `[aot-prof]` / `[prof-0F90]`, фікс `0x0F90` (`minReadOff = {1,2,3}` для `VF4/5/6`) і тести `xg_only` та `0x0F90 stall` у `ps2_vu1_tests.cpp`.

Патч №17 також містить автономний replay меню й уточнену діагностику: `processed` не означає успішну еквівалентність; MAC mismatch містить sample/mode/entry/got/expected. 01.12 reverse apply-check тестової частини пройшов.

Пункти 1–18 відповідають ordered list у `compilar.ps1:60–78`. Наявний додатковий AOT patch викликає extra-patch error на `:87–91`. Vulkan adapter взагалі лишається локальним untracked кодом RT; CMake містить абсолютні `.lib` paths. Після актуалізації патчів потрібна нова ізольована перевірка всього ланцюжка, не лише reverse-check одного файла.

## Experimental (not in default build)

- Статичний AOT-генератор: [`scripts/compile_vu1.py`](../scripts/compile_vu1.py) (копія також у `tools/vu1_compiler/compile_vu1.py`) → генерує `ps2_vu1_aot_menu.inc` поза Git. `NFSMW_VU1_AOT=1` — opt-in. Актуальні наявні EFU final logs: 452/462 із 10 відмовами; історичний патч не доводить тотожності поточному dirty runtime. [Докази](../docs/STATUS.md).
- `experimental/ps2_vu1_jit.h` — збережений прототип x86-64 JIT базових блоків VU1 (вилучений із базової збірки до завершення профілювання та A/B порівняння).

## Patch Guidelines:
1. **One patch per topic/subsystem** (e.g., `ps2recomp-nfs-vblank.patch`).
2. Every patch must apply cleanly via `git apply --ignore-whitespace` in the explicit order defined in `scripts/compilar.ps1`.
3. All code changes inside patches must be tagged with a comment: `// NFSMW-Port: <description>`.
