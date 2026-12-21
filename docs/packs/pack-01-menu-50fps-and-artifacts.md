# Pack 01: MainMenu.fng — усунення трикутних артефактів і вихід на 50 FPS PAL

- **Статус:** `Explore` → `Propose`
- **Цільові домени у `CAPABILITIES.md`:** `VU1 JIT & Pipeline`, `EE / Kernel / Scheduler`, `GS / GSParallelBackend / VSync`, `Frontend (MainMenu.fng)`
- **Мета (`Goal`):**
  1. Знайти й усунути джерело розтягнутих діагональних трикутників на 3D-фоні `MainMenu.fng` (без втрати точності пайплайну VU1).
  2. Довести стабільну швидкодію в `MainMenu.fng` до **45–50 FPS PAL (`<= 20.0–22.2 ms/frame`)** без мікостатерів, зависань на `Loading.fng` та з `0` пропущених ID.
- **Поза межами (`Out of Scope`):**
  - Перехід `BootFE → InGame` (зависання Quick Race — це `pack-02`).
  - Підсистема введення `ActionQueue` / `Pad` (уже `L2 LIVE`).
  - Зміна роздільності чи вимкнення ефектів/постобробки гри.

---

## 1. Explore (Факти та невідоме)

- `[VERIFIED]` `NFSMW_VU1_FAST_F32=1` + `NFSMW_VU1_LAZY_FLAGS=1` + `NFSMW_VU1_DIRECT_EXIT_COMMIT=1` дали `37.771 ID/с` (`p50=38.0`, HUD `38.7 FPS / 25.8 ms`, `0` skipped ID у `20261215T133409Z-6cfb3e9b`), тоді як без `directExitCommit` було `33.644 ID/с` (`20261215T133659Z-b115edc6`).
- `[VERIFIED]` Трикутні артефакти на 3D-фоні `MainMenu.fng` були присутні вже на скріншоті від 2026-12-14 (ще до `FAST_F32`, `LAZY_FLAGS` і `DIRECT_EXIT_COMMIT`), тобто вони не спричинені останніми 3 прапорцями.
- `[VERIFIED]` У прогоні `20261215T133409Z-6cfb3e9b` головні ботлнеки:
  - `EE` (`25.1–26.1 ms/f`): ~10.5 мс/ф очікування в `waitVif1Idle()` (`300–324 ms/s`), а на власному коді EE гарячий цикл `0x00209470` (`epRenderStripsLit`, `0x002092C0`) з'їдає `135–258 ms/s` у `eeCheckpointDue()`.
  - `VIF1` (`757–796 ms/s`): `VU1` ~`493–520 ms/s`, `gifTransfer` на тому ж потоці.
- `[VERIFIED]` Із `NFSMW_ASYNC_GS_GIF=2` (`gifWorker`) меню вже доходило до `p50=36.0, p99=37.0` (`20261215T133123Z-4fb42ff8`), але `gifWorker` періодично зависав на `Loading.fng` (`sub_001A84D0 #2`).
- `[UNKNOWN]` Чи зникають трикутні артефакти в `MainMenu.fng` при `NFSMW_VU1_JIT=0` (чистий інтерпретатор VU1), чи вони залишаються і походять із `ps2_vu1_core.cpp` / `GSParallelBackend`?
- `[INFERRED]` Безумовний `directExitCommit` у `ps2_vu1_jit.h:3114` на `!hasEbit` переходах потенційно небезпечний для міжблокових RAW-залежностей; для `hasEbit == true` він на 100% безпечний.

---

## 2. Propose (Підзадачі)

> Правило ескалації: 2 провали тестів або `UNKNOWN` без просування → стоп і ре-аналіз (не нашаровувати костилі!).

### Subtask 1: Локалізувати та усунути трикутні артефакти в `MainMenu.fng` + звузити `directExitCommit`
- **Allowed Files:**
  - `nfsport/temp/r0a-source-audit/ps2xRuntime/src/lib/vu/ps2_vu1_jit.h`
  - `nfsport/temp/r0a-source-audit/ps2xRuntime/src/lib/vu/ps2_vu1_core.cpp`
  - `nfsport/temp/r0a-source-audit/ps2xRuntime/src/lib/gs/gs_parallel_backend.cpp`
- **Опис:**
  1. Визначити, чи відтворюються трикутники при `NFSMW_VU1_JIT=0` (бісекція VU1 JIT vs Core/GS).
  2. Виправити першопричину артефактів (перевірити `CLIP`, `FTOI4`, `XGKICK`/`ADC`, або `XYZF2` в GS).
  3. Забезпечити безпечність `directExitCommit` (`hasEbit` або перевірені ребра).
- **DONE WHEN:**
  - `PS2VU1` / `PS2GS` автотести проходять без регресій.
  - На контрольному скріншоті `MainMenu.fng` відсутні розтягнуті діагональні трикутники.

### Subtask 2: Прискорити EE hotspot `epRenderStripsLit` (`0x002092C0`)
- **Allowed Files:**
  - `nfs-mw-pc/src/nfs_overrides.cpp`
- **Опис:** Проаналізувати `0x002092C0` (`0x209420..0x209708`) через `query_func.py` і перенести гарячий цикл сканування стріпів у нативний C++ оверрайд, прибравши `135–258 ms/s` накладних витрат на `eeCheckpointDue()`.
- **DONE WHEN:** `ejecutar.ps1 -Segundos 25 -MainMenuBenchmark -RecordRun` показує зниження `ee-loop` на `0x00209470` до ~0 мс і зменшення `r3d` на EE без візуальних відхилень.

### Subtask 3: Виправити та увімкнути асинхронний `gifWorker` без зависання на `Loading.fng`
- **Allowed Files:**
  - `nfsport/temp/r0a-source-audit/ps2xRuntime/src/lib/gs/gs_parallel_backend.cpp`
  - `nfsport/temp/r0a-source-audit/ps2xRuntime/src/lib/gs/gs_frontend.cpp`
- **Опис:** Усунути гонку володіння Granite / Vulkan контекстом або відкласти старт `gifWorker` після ініціалізації `Loading.fng` / першого `present()`, щоб `VU1` та `gif_transfer` працювали паралельно на різних ядрах CPU.
- **DONE WHEN:**
  - 3 послідовні прогони `ejecutar.ps1 -Segundos 25 -MainMenuBenchmark -RecordRun` проходять без зависання на `Loading.fng` (`error=0`, `0` skipped ID).
  - Медіанний темп у `MainMenu.fng` досягає **45–50 ID/с (`<= 22.2 ms/f`)**.

### Subtask 4: Експорт патчів і синхронізація документації
- **Allowed Files:**
  - `nfs-mw-pc/patches/*.patch`
  - `nfs-mw-pc/scripts/compilar.ps1`
  - `nfs-mw-pc/docs/CAPABILITIES.md`
  - `nfs-mw-pc/docs/STATUS.md`
- **Опис:** Оформити зміни `ps2xRuntime` чистими тематичними патчами, перевірити повну відтворюваність у `compilar.ps1`.
- **DONE WHEN:** `python nfs-mw-pc/scripts/check_docs.py` повертає `OK`.

---

## 3. Apply (Журнал виконання)

- [ ] Subtask 1 — Локалізація та фікс трикутних артефактів
- [ ] Subtask 2 — Оптимізація `epRenderStripsLit` (`0x002092C0`)
- [ ] Subtask 3 — Стабільний асинхронний `gifWorker`
- [ ] Subtask 4 — Патчі та синхронізація

---

## 4. Live Acceptance Checklist (Ручна перевірка користувачем)

- [ ] Запустити гру через `.\nfs-mw-pc\scripts\ejecutar.ps1`
- [ ] Перевірити 3D-фон `MainMenu.fng`: відсутні розтягнуті трикутники та миготіння
- [ ] Перевірити лічильник кадрів і плавність: ~50 FPS PAL без ривків
- [ ] Перевірити відгук клавіатури на Splash → MainMenu
- [ ] Після схвалення: оновити `CAPABILITIES.md`, прогнати `check_docs.py`, перенести цей файл у `docs/packs/archive/`.
