# PS2Recomp Patches for Need for Speed: Most Wanted

Оновлено 2026-12-04: `common.ps1` фіксує PS2Recomp `e5636981…`. Раніше перевірена збірка R0 використовувала 21 патч, включно з CPU GS. Поточний незавершений перехід R0a використовує 22 патчі: CPU patch вилучено, додано видалення CPU-діагностики та виправлення GPU snapshot; див. [STATUS](../docs/STATUS.md).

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
13. `ps2recomp-gs-committed-frame-packet.patch` — `knownFramePsmByFbp`, `m_displayFlipId`, незмінний `PresentationFrame` на завершеній межі кадру (`submitDisplayFlip` / `latchHostPresentationFrame`), лічильники `[perf:gs-flip]` і тести `ps2_gs_tests.cpp`.
14. `ps2recomp-vu1-lower-jr-hazard.patch` — виправлення pipeline hazard `ISUB + JR/JALR` у `ps2_vu1_lower.cpp` (`m_state.vi[is]`).
15. `ps2recomp-vu1-interpreter-base.patch` — оптимізації петлі `VU1Interpreter` (`ps2_vu1_detail.h`, `ps2_vu1_upper.cpp`, `ps2_vu1_core.cpp`), маска готовності `VI`, `[verify:vu1]`, `NFSMW_VU1_PAIR_PROFILE`, `NFSMW_VU1_CAPTURE_DIR` та виправлення `normalizeFmacExactResult` / `applyFmacOp`.
16. `ps2recomp-vu1-hot-blocks-menu.patch` — нативні прискорювачі 7 гарячих ділянок `MainMenu.fng` (`0x22D0`, `0x1F50` включно з `XGKICK`, `0x1C58`, `0x1778`, `0x0F90`, `0x1348`, `0x14A0`), 1:1 тести у `ps2_vu1_tests.cpp` та маловитратне профілювання `NFSMW_VU1_PROFILE=1` / перемикач `NFSMW_VU1_HOT_BLOCKS`.
17. `ps2recomp-dma-perf-profile.patch` — маловитратні лічильники `[perf:dma]` у `ps2_memory.cpp` (`vif1_ms`, `gif_ms`, `drain_ms` під `NFSMW_PERF=1`).
18. `ps2recomp-vu1-aot-menu.patch` — інтеграція статичного AOT (`#include "ps2_vu1_aot_menu.inc"` під `NFSMW_VU1_AOT=1`), `[aot-prof]`, `[prof-0F90]`, miss sampling, 1778, EFU та тести у `ps2_vu1_tests.cpp`.
19. `ps2recomp-vif1-direct-profile.patch` — профілювання `[profile:vif1-direct]` у `ps2_vif1_interpreter.cpp` під `NFSMW_VU1_PROFILE=1`.
20. `ps2recomp-gs-parallel-backend.patch` — Vulkan `paraLLEl-GS` адаптер (`gs_parallel_backend.*`), opt-in async-черга `gs_frontend.*`, конфігурований `NFSMW_PARALLEL_GS_ROOT`/`NFSMW_PARALLEL_GS_BUILD_DIR` у CMake та тести `ps2_gs_tests.cpp`.
21. `ps2recomp-gs-remove-cpu-hist.patch` — прибирає виклики гістограми CPU-растеризатора зі спільного GS frontend після вилучення CPU backend; GS capture/replay залишається.
22. `ps2recomp-gs-presentation-request.patch` — передає snapshot регістрів відображення GPU backend при фіксації кадру.
23. `ps2recomp-gs-gpu-only-cleanup.patch` — прибирає 76 залишкових гілок `m_backend` / CPU GS із `gs_frontend.cpp` та виправляє оновлення `CSR`/`SIGLBLID` (`SIGNAL`/`FINISH`/`LABEL`) у `GS::writeRegister` для `m_parallelBackend` (без зміни `gs_frontend.h`).
24. `ps2recomp-gs-test-shared-instance.patch` — переводить `ps2_gs_tests.cpp` на спільний екземпляр `getSharedTestGs` (усуває 56 окремих Vulkan-ініціалізацій і зависання тест-сьюту) та переводить `FBA`/`readReference*`/`GIF IMAGE`/`GIF FLG=3`/`GIF REGLIST`/`PSMT4 split upload` на `gs.ReadVram`/`gs.WriteVram`.
25. `ps2recomp-gs-pal-smode1.patch` — заповнює `gs.smode1` (`CMOD_PAL=3`, `LC_ANALOG=32`) у `GsSetCrt` (`System.cpp`), прибирає тихий `CMOD_NTSC` fallback у `gs_parallel_backend.cpp`, додає `[gpu-scanout-raw]` та `NFSMW_GS_RAW_SCANOUT=1`.
26. `ps2recomp-gs-upload-chunking.patch` — розбиває великі `uploadImageNative` (>32767 qwords) на чанки з `EOP=1` лише на останньому пакеті у `gs_parallel_backend.cpp`.
27. `ps2recomp-gs-replay-register-state.patch` — зберігає й відновлює `ParallelGS::RegisterState` у GPU replay dump (`snapshotRegisterState` / `restoreRegisterState`), забезпечуючи 1:1 відтворення без розбіжностей початкового контексту.

34. `ps2recomp-vif1-imt-path3-eop.patch` — у режимі `GIF_MODE.IMT=1` (`0x4`) при розмаскуванні `VIF_MSKPATH3(0)` (`ps2_vif1_interpreter.cpp` -> `flushMaskedPath3Packets(true)` у `ps2_memory.cpp`) пропускає рівно один `EOP=1` GIF-пакет із `m_path3MaskedFifo` замість зливання усього 2.4 МБ `PATH3` DMA chain за раз (O(1) offset) + юніт-тест у `ps2_memory_tests.cpp`.
35. `ps2recomp-host-scanout-opaque-alpha.patch` — примусово виставляє `A=0xFF` у `s_uploadBuffer` (`ps2_runtime.cpp`) під час копіювання кадру для Raylib `DrawTexturePro`, бо відеовихід PS2 CRTC ігнорує альфа-канал кадрового буфера, а області `MainMenu.fng` з `FB_ALPHA=0` перекривалися чорним.
36. `ps2recomp-vu1-jit.patch` — x86-64 VU1 JIT компілятор (`ps2_vu1_jit.h`, `ps2_vu1.h`, інтеграція в `ps2_vu1_core.cpp`, під `NFSMW_VU1_JIT=1`) із покомпонентним відстеженням залежностей `vfReadyT[32][4]`, виправленими таймінгами `Q`/`P`/`CLIP`/`ILW`, чергою `pendingClip`/`pendingVi`, безпечним дренажем перекритих `XGKICK` у `cb.startXgkick` без 64 КБ `memset`, branchless sticky-прапорцями в `R15D`, write-through `VF`-кешем у `XMM8..XMM15`, багатоблоковим Superblock JIT (до 12 вузлів / 256 пар з прямим edge-commit `pending*`), підтримкою входу в JIT при активному `m_fdiv.valid` (`firstQRead`) та zero-alloc 32 КБ `Path1` буфером (`s_path1Batch`).
37. `ps2recomp-gs-readback-ring.patch` — R7 усунення `vkDev.wait_idle()` у `GSParallelBackend::present` (`gs_parallel_backend.cpp`): 3-слотовий `ReadbackRing` із per-slot `Vulkan::Fence`, безпечним `drainReadbackRing` у `reset()` / деструкторі та опціональним перекриттям читання `NFSMW_GS_PIPELINED_READBACK=1`.
38. `ps2recomp-r8-ee-guest-deadlines.patch` — R8.3 виправлення `EeScheduler::waitForEvent` (`EeScheduler.cpp`): порівняння дедлайнів таймера та планувальника за гостьовими циклами (`m_eeCycle + timerCycles < deadlineCycle`) замість host-часу, щоб host-затримки не змінювали порядок `Timer` vs `VBlankStart`.
39. `ps2recomp-gs-async-flip-refresh.patch` — повторно викликає `refreshAsyncMode()` на старті `GS::submitDisplayFlip` (`gs_frontend.cpp`), коли `!m_asyncEnabled`, щоб `NFSMW_GS_ASYNC=1`, виставлений у `applyNfsOverrides()` після `GS::init()`, коректно активувався автоматично.
40. `ps2recomp-gs-async-buffer-pool.patch` — zero-alloc перевикористання буферів у `GifArbiter` (`m_activeCount` + пропуск `stable_sort` для 1 пакета) та пул буферів `m_asyncFreeBuffers` з умовним `notify_one()` лише при вільному воркері в `GS::enqueueAsyncBytes` (`gs_frontend.*`).

Перелік відповідає поточному ordered list у `compilar.ps1`; Результат `f7a56532…` і 452/462 стосується попереднього набору з 21 патчем, а не поточного GPU-only кандидата. Його видалення CPU-тестів і спільну функціональність ще потрібно перевірити.

## Experimental (not in default build)

- Статичний AOT-генератор: [`scripts/compile_vu1.py`](../scripts/compile_vu1.py) (копія також у `tools/vu1_compiler/compile_vu1.py`) → генерує `ps2_vu1_aot_menu.inc` поза Git. `NFSMW_VU1_AOT=1` — opt-in. Актуальні наявні EFU final logs: 452/462 із 10 відмовами; історичний патч не доводить тотожності поточному dirty runtime. [Докази](../docs/STATUS.md).
- `experimental/ps2_vu1_jit.h` — збережений прототип x86-64 JIT базових блоків VU1 (вилучений із базової збірки до завершення профілювання та A/B порівняння).

## Patch Guidelines:
1. **One patch per topic/subsystem** (e.g., `ps2recomp-nfs-vblank.patch`).
2. Every patch must apply cleanly via `git apply --ignore-whitespace` in the explicit order defined in `scripts/compilar.ps1`.
3. All code changes inside patches must be tagged with a comment: `// NFSMW-Port: <description>`.
