# CAPABILITIES — NFS Most Wanted (PS2 SLES-53857 → PC Windows)

> **Single Source of Truth** стану порту.
> Рівні зрілості: `NO` (немає) → `L0` (скелет/не падає) → `L1` (базова механіка працює) → `L2` (відполіровано, відповідає PAL).
> Статус перевірки: `OFFLINE` (лише автотести/статичний аналіз) | `LIVE` (перевірено у живій грі) | `PART` (частково).
> Синхронізація коду й документації перевіряється скриптом `python nfs-mw-pc/scripts/check_docs.py`.

---

## Матриця можливостей

| Домен / Топік | Зрілість | Перевірка | Поточний стан і докази | Активний пак / Наступне |
|---|---|---|---|---|
| **1. EE / Kernel / Scheduler** | `L1` | `LIVE` | Гостьові дедлайни в `EeScheduler` (`PS2RuntimeInterrupt` 10/10), SLES-53857 завантажується до `MainMenu.fng`. Проблемне місце: `epRenderStripsLit` (`0x002092C0`) ~200–258 мс/с на EE (`eeCheckpointDue`). | [pack-01](packs/pack-01-menu-50fps-and-artifacts.md) |
| **2. VU1 JIT & Pipeline** | `L1` | `PART` | 100% JIT без fallback (`FAST_F32=1`, `LAZY_FLAGS=1`, `DIRECT_EXIT_COMMIT=1`), `PS2VU1` тести. Відомий блокер: розтягнуті трикутники на фоні `MainMenu.fng` + звузити `directExitCommit` до безпечних виходів (`hasEbit`). | [pack-01](packs/pack-01-menu-50fps-and-artifacts.md) |
| **3. GS / GSParallelBackend / VSync** | `L1` | `PART` | Vulkan `paraLLEl-GS` із 3-слотовим `ReadbackRing`, PAL `512x512`, відсутнє миготіння в `MainMenu.fng`. `NFSMW_ASYNC_GS_GIF=2` (`gifWorker`) дає ~+4 ID/с, але інколи зависає на `Loading.fng`. | [pack-01](packs/pack-01-menu-50fps-and-artifacts.md) |
| **4. Input / ActionQueue / Pad** | `L2` | `LIVE` | Фікс `head = 0` у `ActionQueue::Flush` (`0x003002F0`/`0x00300300`), 80 мс latch, `Enter` → `Cross` після Splash (`6df4be1`). `Splash` → `MainMenu` з першого натискання. | — |
| **5. Frontend (Splash / MainMenu.fng)** | `L1` | `LIVE` | `37.771 ID/с` (`p50=38.0`, HUD `38.7 FPS / 25.8 ms`, `0` skipped ID у `20261215T133409Z-6cfb3e9b`). Потрібно: прибрати трикутні артефакти й дотягнути до 50 FPS PAL (`<= 20.0 ms/f`). | [pack-01](packs/pack-01-menu-50fps-and-artifacts.md) |
| **6. InGame / Quick Race (`BootFE → InGame`)** | `L0` | `LIVE` | Зависає при переході з `MainMenu` у Quick Race (`sub_00317D10` після повернення `FEManager::StopFE`). | Черга (`pack-02`) |
| **7. Audio / SPU2 / IOP** | `L0` | `PART` | Базові IOP RPC та SPU2 не блокують `MainMenu`, але повноцінне тестування геймплейного звуку й стрімінгу ще попереду. | Черга (`pack-03`) |
| **8. Build / Tooling / Diagnostics** | `L2` | `LIVE` | `ejecutar.ps1 -RecordRun`, `run_report.py`, `recomp_helper` callgraph/memory-refs, `check_docs.py`. | — |

---

## Доменні якорі для `check_docs.py`

> Формат: `<!-- doc-anchor: domain=<name> commit=<short_sha> paths=<comma_separated_paths> -->`
> При зміні файлів у вказаному домені оновлюйте відповідний рядок матриці та `commit=<sha>` на актуальний `HEAD`.

- **EE / Kernel / Funcmap:** `<!-- doc-anchor: domain=ee_kernel commit=ddf8b7a paths=config/funcmap.csv,src/nfs_overrides.cpp,patches/ps2recomp-r8-ee-guest-deadlines.patch -->`
- **VU1 JIT & Core:** `<!-- doc-anchor: domain=vu1 commit=ddf8b7a paths=patches/ps2recomp-vu1-jit.patch,patches/ps2recomp-vu1-aot-menu.patch -->`
- **GS / Vulkan / Display:** `<!-- doc-anchor: domain=gs_vulkan commit=ddf8b7a paths=patches/ps2recomp-gs-readback-ring.patch,patches/ps2recomp-gs-replay-register-state.patch -->`
- **Input & FE Overrides:** `<!-- doc-anchor: domain=input_fe commit=ddf8b7a paths=src/nfs_overrides.cpp -->`
- **Build & Scripts:** `<!-- doc-anchor: domain=tooling commit=ddf8b7a paths=scripts/compilar.ps1,scripts/ejecutar.ps1,scripts/run_report.py,scripts/common.ps1 -->`

---

## Посилання на довідники та архів

- Карта підсистем EA Black Box: [architecture_map.md](architecture_map.md)
- Реєстр перехоплень і стабів: [known_stubs.md](known_stubs.md)
- Короткий лог сесій: [STATUS.md](STATUS.md)
- Методологія досліджень і тестів: [INVESTIGATION_GUIDE.md](INVESTIGATION_GUIDE.md)
- Гіпотези (активні та спростовані): [HYPOTHESES.md](HYPOTHESES.md)
- Активні Change Packs: [packs/](packs/)
