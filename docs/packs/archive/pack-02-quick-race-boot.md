# Pack 02: Quick Race (`BootFE → InGame`) — усунення зависання при старті гонки

- **Статус:** `Archived (Closed — handed off to pack-03)`
- **Цільовий домен у `CAPABILITIES.md`:** `InGame / Quick Race (BootFE → InGame)`
- **Мета (`Goal`):** Знайти та усунути причину зависання гри при переході з `MainMenu.fng` у Quick Race (виклик/цикл у `sub_00317D10` після повернення `FEManager::StopFE`), щоб гра завантажила трасу й автомобіль.
- **Поза межами (`Out of Scope`):**
  - Оптимізація 3D FPS понад 30–50 у самому заїзді (окремий етап після першого входу в гонку).
  - Звук / SPU2 / збереження картки пам'яті.

---

## 1. Explore (Факти та невідоме)

- `[VERIFIED]` У прогоні `20261221T133537Z-b239f300` і `20261221T135601Z-096c4ef7` виявлено перше зависання в `sub_002A10F0` (`FEMinList::RemHead`), спричинене викликом нативного `sub_00162500_0x162500` (`MemoryPool::Free`) через неперехоплені `builtin_vec_delete` (`0x003217A0` / `0x003217A8`). Глобально перенаправлено `sub_00162500_0x162500` на `override_sub_00162500`.
- `[VERIFIED]` Виправлено зникнення меню після `MC_Main.fng` (`MemoryCard::EndBootSequence` `0x002471E8` при відкритті `MainMenu.fng` + обмеження `skip-list` лише стадією до `MainMenu.fng`).
- `[VERIFIED]` У `20261221T161057Z-e7e89243` зафіксовано зависання в `SNDAEMS_removemodulebank` (`0x004597E0`, цикл `0xFFFFFFB0` при порожньому списку/відсутньому банку). Додано перевірку списку в `override_sub_004597E0` / `override_sub_001A7BB8`.
- `[VERIFIED]` У `20261221T161419Z-e5be9e07` зафіксовано `[guest-branch:missing-target]` на `0x002690A0` (злита функція всередині `0x00269058..0x002690B8`). Розділено в `funcmap.csv` + `override_sub_002690A0`.
- `[VERIFIED]` У `20261221T161707Z-af341ca8` гра дійшла до екрана завантаження гонки (`LoadingControllerScreen` / `CONTROLS` на `50.0 FPS | Pres: 50`), де в іншому потоці виявлено черговий `[guest-branch:missing-target]` на `0x003A5C20` (всередині `0x003A5C18..0x003A5C30`).
- `[VERIFIED]` Попередній аудит `SLES_538.57` показав до 745 вказівників (vtable/колбеки + jump-tables), що потрапляють усередину функцій `funcmap.csv`, і потребують системного розділення `funcmap.csv` та регенерації замість точкових оверрайдів.
- `[UNKNOWN]` Чому `LoadingControllerScreen` (`CONTROLS`) рендерить чорний фон замість фонових текстур завантаження.

---

## 2. Propose (Підзадачі)

### Subtask 1: Відтворити й залогувати точку зависання `BootFE → InGame`
- **Allowed Files:** `nfs-mw-pc/src/nfs_overrides.cpp` (тільки діагностика за потреби)
- **Опис:** Проаналізувати `0x00317D10` через `query_func.py` та прогнати короткий керований тест запуску Quick Race з трасуванням останніх `PC`/потоків.
- **DONE WHEN:** Відома точна адреса `PC` / подія, де зупиняється перехід у Quick Race.

---

## 3. Apply (Журнал виконання)

- [ ] Subtask 1 — Трасування та локалізація зависання `BootFE → InGame`

---

## 4. Live Acceptance Checklist (Ручна перевірка користувачем)

- [ ] Запустити гру, вибрати Quick Race і дочекатися завантаження заїзду (без зависання на `Loading.fng` чи чорному екрані).
