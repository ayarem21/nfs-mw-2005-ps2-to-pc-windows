# PS2Recomp Patches for Need for Speed: Most Wanted

This directory contains modular patches for `PS2Recomp` (runtime, IOP emulation, GS, timings, DMA buffers, etc.) that are applied during the build process.

`ps2recomp-gs-sprite-fractional-uv.patch` зберігає чотири дробові біти координат UV (формат GS 10.4) під час малювання текстурованих спрайтів із `FST=1`. Регресійний тест `Textured sprites retain half-texel FST coordinates` задає координати (0,5; 0,5) і перевіряє колір центру першого текселя через кешований і прямий семплери.

`ps2recomp-video-standard-vblank.patch` uses the guest `SetGsCrt` mode to select the PAL or NTSC VBlank period. With `NFSMW_PERF=1`, `[perf:sched]` reports the configured period and cumulative VBlank count.

`ps2recomp-vu1-vi-mask.patch` reduces integer register scanning in the VU interpreter while preserving the readiness checks and existing register write order.

`ps2recomp-window-present-profile.patch` adds `[perf:present]` under `NFSMW_PERF=1`. It reports host presentations and pixel changes separately. Pixel-identical guest frames count as unchanged, and multiple guest frames can be coalesced before presentation.

`ps2recomp-window-present-frame-id.patch` передає ID завершеного flip і парність scanout до `EndDrawing`. Під `NFSMW_PERF=1` звіт розрізняє нові ID, повтори, пропуски та покази без прив’язки до кадру. Конвеєр застосовує цей патч після патчів GS і профілю показу.

`ps2recomp-vu1-pair-profile.patch` adds an opt-in sampled timing breakdown for VU1 instruction pairs under `NFSMW_VU1_PAIR_PROFILE=1`.

`ps2recomp-vu1-program-capture.patch` зберігає точні 16 КіБ завантаженої мікропрограми для вибіркових запусків VU1 із `PC=0x0000`, адреси виконаних пар та контекст TOP/ITOP. Увімкнення через `ejecutar.ps1 -RecordRun -Vu1Capture`. Дані залишаються в локальному архіві прогону.

`ps2recomp-vu1-hot-block-22d0.patch` додає нативний виконавець гарячого циклу VU1 `0x22D0–0x2620` (107 пар, 109 циклів на ітерацію з урахуванням 2-циклового stall на `0x2538`) із побайтною перевіркою мікрокоду та виправляє пропущене присвоєння `res[component] = static_cast<float>(exact);` в `applyFmacOp`. Містить 1:1 порівняльний тест у `ps2_vu1_tests.cpp`.

`ps2recomp-gs-committed-frame-packet.patch` фіксує незмінний `PresentationFrame` із `flipId` у `GS::submitDisplayFlip` на завершеній межі кадру й публікує його в `GS::latchHostPresentationFrame` зі збереженням `id` між парним і непарним PAL-полями.

`ps2recomp-vu1-hot-block-1f50.patch` додає нативний виконавець гарячого циклу VU1 `0x1F50–0x2178` (70 пар, 79 циклів на ітерацію з урахуванням 9 stall-циклів) із побайтною перевіркою мікрокоду, передачею відкладеного запису `vf11` на вході й черги прапорців на виході, та 1:1 тестом у `ps2_vu1_tests.cpp`.

`ps2recomp-vu1-hot-block-1c58.patch` додає аналогічний нативний виконавець для гарячого циклу VU1 `0x1C58–0x1DD8` (49 пар, 51 цикл на ітерацію) із 1:1 тестом у `ps2_vu1_tests.cpp`.

`ps2recomp-vu1-hot-block-1778.patch` додає нативний виконавець для гарячого циклу VU1 `0x1778–0x1910` (52 пари, 52 цикли на ітерацію) із прийомом відкладених `vf4/5/6` на вході та 1:1 тестом у `ps2_vu1_tests.cpp`.

## Patch Guidelines:
1. **One patch per topic/subsystem** (e.g., `ps2recomp-nfs-vblank.patch`, `ps2recomp-nfs-cdvd.patch`).
2. Patches are generated against the pinned PS2Recomp commit:
   ```powershell
   git -C PS2Recomp diff > patches\ps2recomp-xxx.patch
   ```
3. Patches are automatically applied in `scripts/compilar.ps1` via:
   ```powershell
   git -C PS2Recomp apply --ignore-whitespace patches\ps2recomp-xxx.patch
   ```
4. All code changes inside patches must be tagged with a comment: `// NFSMW-Port: <description>`.
