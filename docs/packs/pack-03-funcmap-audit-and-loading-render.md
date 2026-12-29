# Pack 03: Глобальний аудит `funcmap.csv`, регенерація, зачистка костилів і рендер завантаження

- **Статус:** `Apply` (`pack-04` завершено й перенесено в [archive/pack-04-audio-snddriver-iop.md](archive/pack-04-audio-snddriver-iop.md))
- **Цільовий домен у `CAPABILITIES.md`:** `EE / Kernel / Funcmap`, `GS / Frontend Loading`, `InGame / Quick Race`
- **Мета (`Goal`):** Замість точкових перехоплень у `nfs_overrides.cpp` провести глобальний аудит меж функцій `SLES_538.57` у `funcmap.csv`, перегенерувати C++ код (`generado/`) і `build_callgraph.py`, прибрати тимчасові діагностичні/обхідні оверрайди та розібратися з чорним фоном екрана завантаження гонки (`LoadingControllerScreen` / `CONTROLS`).
- **Поза межами (`Out of Scope`):**
  - Оптимізація 3D FPS у самому заїзді понад 50 FPS.
  - Повноцінна реалізація SPU2 / збережень Memory Card.

---

## 1. Explore (Факти та передумови)

- `[VERIFIED]` Попередній аудит `SLES_538.57` показав до 745 вказівників (vtable / колбеки + jump-таблиці), що потрапляють усередину функцій `funcmap.csv`.
- `[VERIFIED]` Черговий `[guest-branch:missing-target]` на `0x003A5C20` (`20261221T161707Z-af341ca8`) також виявився злитою функцією всередині `0x003A5C18..0x003A5C30`.
- `[VERIFIED]` На екрані завантаження `LoadingControllerScreen` (`CONTROLS`) фон рендериться чорним (не видно фонової графіки завантаження).
- `[VERIFIED]` У `nfsport/temp/r0a-source-audit/` накопичились локальні правки `ps2_vu1_jit.h`, `ps2_vu1_core.cpp`, `gs_parallel_backend.cpp`, `ps2_runtime.h`, `ps2_runtime.cpp`, які потрібно оформити як чисті патчі в `nfs-mw-pc/patches/`.

---

## 2. Propose (Підзадачі)

### Subtask 1: Глобальний аудит і розділення злитих функцій у `funcmap.csv` + регенерація
- **Allowed Files:** `nfs-mw-pc/config/funcmap.csv`, `tools/recomp_helper/` (перебудова кешу `build_callgraph.py`)
- **Опис:** Відділити в `audit_funcmap` справжні злиті функції (`jr $ra; nop` + вказівник із `.rodata`/коду) від jump-таблиць усередині функцій, оновити `funcmap.csv`, перегенерувати `generado/` і перебудувати `callgraph.json`.
- **DONE WHEN:** `audit_funcmap` показує 0 злитих функцій із vtable/колбеками, `ps2EntryRunner` збирається і проходить `MainMenu` + `LoadingControllerScreen` без `[guest-branch:missing-target]` на `0x003A5C20`.

### Subtask 2: Розбір чорного фону та рендеру `LoadingControllerScreen` (`CONTROLS`) + завершення входу в гонку
- **Allowed Files:** `nfs-mw-pc/src/nfs_overrides.cpp`, `nfs-mw-pc/patches/`
- **Опис:** Перевірити, чому не завантажуються/не малюються текстури фону екрана `CONTROLS` та завершити перехід `BootFE → InGame`.
- **DONE WHEN:** Екран завантаження рендериться коректно і заїзд Quick Race запускається.

### Subtask 3: Зачистка тимчасових оверрайдів та експорт патчів із `r0a-source-audit`
- **Allowed Files:** `nfs-mw-pc/src/nfs_overrides.cpp`, `nfs-mw-pc/patches/*.patch`, `nfs-mw-pc/scripts/compilar.ps1`
- **Опис:** Прибрати тимчасові `[nfsmw-bootfe]` / автопілот-логи та перенести локальні правки `r0a-source-audit` у тематичні патчі.
- **DONE WHEN:** Усі правки відтворюються через `compilar.ps1`.

---

## 3. Apply (Журнал виконання)

- [x] Subtask 1 — Глобальний аудит `funcmap.csv` (`audit_funcmap.py` `0/0`), регенерація `generado/` (`20579` функцій) і `callgraph.json` (`21291` вузлів), перевірено відсутність `[guest-branch:missing-target]` на `0x003A5C20` (`20261222T082816Z-f36d6a99`, `20261222T084126Z-f945d863`).
- [ ] Subtask 2 — Частково: виправлено колізію стеку колбеків `m_asyncCallbackStackTop`, `sub_00317D10` завершує `BootFE` (`flowState=6` `Quick Race`). Виправлено `0xC00000FD` Stack Overflow (`$ra` перед `dispatchGuestBranch` у `override_sub_0015C2E0` та ще 3 точках `nfs_overrides.cpp`, прогони `2fd546bb`, `497fdb13`) та райдужні текстури `InGame` (скидання застарілої черги `m_path3MaskedFifo` у `ps2_memory.cpp`, `b2e387f2`: `staleTbp=0`, `badCbpDpsm=0`, `missingCbp=0`). Залишилось: відсутній HUD у гонці (`scr=[0,0,0]` у `flowState=6`) та тимчасове зникнення авто після стартової заставки гонки.
- [x] Subtask 3 — Прибрано тимчасові `[nfsmw-bootfe]` обгортки з `nfs_overrides.cpp`, додано `sub_00162500_0x162500` у `$mutexRedirects` (`compilar.ps1`), експортовано `ps2recomp-pal-window-pacing.patch` та `ps2recomp-stack-safety.patch`.

---

## 4. Live Acceptance Checklist

- [ ] Гра проходить `MainMenu → Quick Race → LoadingControllerScreen → InGame` без `missing-target` і з коректним фоном завантаження.
