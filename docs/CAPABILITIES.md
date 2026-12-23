# CAPABILITIES — NFS Most Wanted (PS2 SLES-53857 → PC Windows)

> **Single Source of Truth** стану порту.
> Рівні зрілості: `NO` (немає) → `L0` (скелет/не падає) → `L1` (базова механіка працює) → `L2` (відполіровано, відповідає PAL).
> Статус перевірки: `OFFLINE` (лише автотести/статичний аналіз) | `LIVE` (перевірено у живій грі) | `PART` (частково).
> Синхронізація коду й документації перевіряється скриптом `python nfs-mw-pc/scripts/check_docs.py`.

---

## Матриця можливостей

| Домен / Топік | Зрілість | Перевірка | Поточний стан і докази | Активний пак / Наступне |
|---|---|---|---|---|
| **1. EE / Kernel / Scheduler** | `L1` | `LIVE` | Гостьові дедлайни в `EeScheduler` (`PS2RuntimeInterrupt` 10/10), `inline eeCheckpointDue()` (16x batching, чекпоїнти знижено 15x). Проблемне місце: `0x00209470` (`epRenderStripsLit`) ~135–217 мс/с. | — |
| **2. VU1 JIT & Pipeline** | `L1` | `LIVE` | 100% JIT без fallback (`FAST_F32=1`, `DIRECT_EXIT_COMMIT=1`, `EAGER_XGKICK=1`, `checkViStall` для `pendingVi`). Трикутні артефакти в `MainMenu.fng` усунуто. | — |
| **3. GS / GSParallelBackend / VSync** | `L1` | `LIVE` | Vulkan `paraLLEl-GS` + `FLAG_VSYNC_HINT` у вікні Raylib (без розривів кадрів), `gifWorker` (16 КБ / 1 мс, 8 Granite-індексів) стабільно проходить `Loading.fng`. | — |
| **4. Input / ActionQueue / Pad** | `L2` | `LIVE` | Фікс `head = 0` у `ActionQueue::Flush` (`0x003002F0`/`0x00300300`), 80 мс latch, `Enter` → `Cross` після Splash (`6df4be1`). `Splash` → `MainMenu` з першого натискання. | — |
| **5. Frontend (Splash / MainMenu.fng)** | `L1` | `LIVE` | `Splash` рівні `50.0 FPS PAL` (`skipped=0`, точний 20 мс пейсер у `0x002088A8`); `MainMenu.fng` чистий без артефактів (~27.1 ID/с у бенчмарку, до 48–49 FPS на старті). | — |
| **6. InGame / Quick Race (`BootFE → InGame`)** | `L0` | `LIVE` | Пройдено зависання `FEMinList`/`SNDAEMS`/`0x002690A0`, гра доходить до `LoadingControllerScreen` (`CONTROLS`). Наступне: глобальний аудит `funcmap.csv` (`0x003A5C20`) та фікс рендеру завантаження. | [pack-03](packs/pack-03-funcmap-audit-and-loading-render.md) |
| **7. Audio / SPU2 / IOP** | `L1` | `LIVE` | `Snd::Dma` (`reply[4]=2`), `EeScheduler` VBlank tick (`ps2recomp-snddrv-vblank-tick.patch`), динамічний R5900-інтерпретатор для AEMS-банків (`ps2recomp-r5900-dynamic-interp.patch`), нативний `0x005BEC60` і `SNDPLATFORM_restore` (`eeWaitVSyncTicks` у `0x00462E20`). Проходить до `QuickGame` `qgState=6 (audio=1)` (`20261223T071153Z-6bfc762d`). | [pack-04 (архів)](packs/archive/pack-04-audio-snddriver-iop.md) → `pack-03` |
| **8. Build / Tooling / Diagnostics** | `L2` | `LIVE` | `ejecutar.ps1 -RecordRun`, `run_report.py`, `recomp_helper` callgraph/memory-refs, `check_docs.py`. | — |

---

## Доменні якорі для `check_docs.py`

> Формат: `<!-- doc-anchor: domain=<name> commit=<short_sha> paths=<comma_separated_paths> -->`
> При зміні файлів у вказаному домені оновлюйте відповідний рядок матриці та `commit=<sha>` на актуальний `HEAD`.

- **EE / Kernel / Funcmap:** `<!-- doc-anchor: domain=ee_kernel commit=493158b paths=config/funcmap.csv,src/nfs_overrides.cpp,patches/ps2recomp-r8-ee-guest-deadlines.patch -->`
- **VU1 JIT & Core:** `<!-- doc-anchor: domain=vu1 commit=7903353 paths=patches/ps2recomp-vu1-jit.patch,patches/ps2recomp-vu1-aot-menu.patch -->`
- **GS / Vulkan / Display:** `<!-- doc-anchor: domain=gs_vulkan commit=7903353 paths=patches/ps2recomp-gs-readback-ring.patch,patches/ps2recomp-gs-replay-register-state.patch -->`
- **Input & FE Overrides:** `<!-- doc-anchor: domain=input_fe commit=493158b paths=src/nfs_overrides.cpp -->`
- **Audio / SPU2 / IOP:** `<!-- doc-anchor: domain=audio_iop commit=493158b paths=src/nfs_overrides.cpp,patches/ps2recomp-snddrv-vblank-tick.patch,patches/ps2recomp-r5900-dynamic-interp.patch -->`
- **Build & Scripts:** `<!-- doc-anchor: domain=tooling commit=493158b paths=scripts/compilar.ps1,scripts/ejecutar.ps1,scripts/run_report.py,scripts/common.ps1 -->`

---

## Посилання на довідники та архів

- Карта підсистем EA Black Box: [architecture_map.md](architecture_map.md)
- Реєстр перехоплень і стабів: [known_stubs.md](known_stubs.md)
- Короткий лог сесій: [STATUS.md](STATUS.md)
- Методологія досліджень і тестів: [INVESTIGATION_GUIDE.md](INVESTIGATION_GUIDE.md)
- Гіпотези (активні та спростовані): [HYPOTHESES.md](HYPOTHESES.md)
- Активні Change Packs: [packs/](packs/)
