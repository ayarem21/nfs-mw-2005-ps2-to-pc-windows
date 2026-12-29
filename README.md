# Need for Speed: Most Wanted (2005) — PS2 to PC | Windows x64

🌐 **Мова:** **Українська** | [English](docs/README.en.md)

**Експериментальний порт NFS Most Wanted 2005 (NFSMW) для Windows x64** на основі версії Black Edition для PlayStation 2 (PAL, `SLES-53857`). [PS2Recomp](https://github.com/ran-j/PS2Recomp) статично перекомпілює код MIPS R5900 у C++20. За графіку відповідає [paraLLEl-GS](https://github.com/Themaister/parallel-gs) через Vulkan.

**Можна дослідити інтерактивне 3D-меню та запустити Quick Race (авто стартує і їде по трасі з чистим 3D-рендером, однак гонка ще не дограється через зависання після проїзду та відсутній HUD).** Для збірки потрібні файли з власної копії гри. [Інструкція зі збірки](#збірка-build) · [Журнал тестів](docs/STATUS.md) · [План робіт](docs/ROADMAP.md)

> **⚠️ Юридичне застереження (Legal Disclaimer):**
> Цей репозиторій містить **виключно вихідний код порту, конфігурації, скрипти та патчі**.
> У ньому **немає і не буде** жодних захищених авторським правом файлів гри (ISO, `SLES_538.57`, `.BIN`, `.BUN`, `.ZDIR`, `.IRX`, текстур, аудіо тощо).
> Щоб зібрати та запустити порт, ви **зобов'язані самостійно надати файли з власної легально придбаної копії гри** для PlayStation 2 (`SLES-53857`, European Black Edition). Проєкт не пов'язаний із Electronic Arts Inc. або Sony Interactive Entertainment.

---

## Поточний стан проєкту

- Клавіатура працює на екрані *Press Start*, у головному меню (`MainMenu.fng`), підменю та при керуванні авто в гонці.
- У [тесті меню](docs/STATUS.md) `20261215T131436Z-29260e77` лічильник зафіксував 445 нових ID за 13,005 с (**34,218 ID/с**).
- **Quick Race (`BootFE → InGame`):** гра успішно завантажує трасу і входить у заїзд без крашу `0xC00000FD` (виправлено `$ra` у `bList::Sort` та ще 3 оверрайдах) і без райдужних текстур (виправлено синхронізацію черги `Path3` у `ps2_memory.cpp`). Машина стартує й керується.
- **Відомі проблеми в гонці:** після короткого проїзду вперед виникає зависання на `0 FPS` у `0x002088A8` (`VRAMView` / VSync flip); відсутній внутрішньоігровий HUD (`Hud_Standard.fng` не відкривається); авто на старті гонки тимчасово зникають після вступної заставки й довантажуються пізніше. Звук та збереження Memory Card ще в роботі.
- **Рендер:** GPU-only бекенд `GSParallelBackend` (Vulkan / `paraLLEl-GS`) + вбудований x86-64/AVX2 **VU1 JIT**.
- **Діагностика:** у верхньому правому куті доступний лічильник FPS/часу кадру (`F2` — перемкнути, `NFSMW_FPS_HUD=0` — вимкнути).
- **Детальні звіти та плани:** див. [STATUS.md](docs/STATUS.md), [CURRENT_ISSUE.md](docs/CURRENT_ISSUE.md), [ROADMAP.md](docs/ROADMAP.md) та [ARCHITECTURE.md](docs/ARCHITECTURE.md).

---

## Системні вимоги та інструменти

- **ОС:** Windows 10 / 11 (x64), **PowerShell** (скрипти розраховані на `.ps1`).
- **GPU:** відеокарта з підтримкою **Vulkan** та актуальними драйверами.
- **Компілятор і збірка:**
  - Visual Studio 2022 (MSVC C++20, Desktop development with C++)
  - CMake та Ninja
  - Git
  - Python 3.11+ (для допоміжних утиліт аналізу та звітів прогонів)

---

## Підготовка файлів гри (обов'язково)

Розпакуйте образ вашої легальної копії `SLES-53857` у **одне з таких місць** (скрипти знаходять його автоматично):

1. Поряд із репозиторієм (у корені робочої області):
   ```text
   Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/
   ├── SLES_538.57
   └── NFS/
       ├── ZDIR.BIN
       ├── ZZDATA0.BIN ... ZZDATA3.BIN
       └── ...
   ```
2. Або в папку `nfs-mw-pc/game/`:
   ```text
   nfs-mw-pc/game/
   ├── SLES_538.57
   └── NFS/
   ```
3. Або задайте шлях вручну через змінні середовища PowerShell:
   ```powershell
   $env:NFSMW_ELF = "D:\Games\NFSMW_PS2\SLES_538.57"
   $env:NFSMW_GAME_DIR = "D:\Games\NFSMW_PS2"
   ```

> Усі перелічені директорії (`game/`, `SLES_*`, `*.BIN`, `*.BUN`, `*.ISO` тощо) вже додані в [`.gitignore`](.gitignore), тож вони не потраплять до Git-репозиторію.

---

## Збірка (Build)

Відкрийте **PowerShell** у каталозі `nfs-mw-pc` (або вкажіть шлях до скрипта) та запустіть:

```powershell
# Стандартна збірка: клонує зафіксований коміт PS2Recomp, застосовує патчі,
# рекомпілює SLES_538.57 у C++20 та збирає ps2EntryRunner.exe
.\scripts\compilar.ps1
```

Додаткові параметри:
- `.\scripts\compilar.ps1 -ForceRebuild` — примусова повна перезбірка з перегенерацією C++ коду.
- `.\scripts\compilar.ps1 -Trazas` — збірка з розширеним трасуванням.

Робоча директорія збірки за замовчуванням створюється поряд із репозиторієм у `../nfsport/` (можна перевизначити через `$env:NFSMW_WORK`).

---

## Запуск (Run)

```powershell
# Звичайний запуск гри
.\scripts\ejecutar.ps1
```

Корисні режими запуску:

```powershell
# Запуск із діагностичними логами ([nfsmw-diag])
.\scripts\ejecutar.ps1 -Diag

# Контрольний 20-секундний бенчмарк головного меню із записом звіту в logs/runs/
.\scripts\ejecutar.ps1 -Segundos 20 -MainMenuBenchmark -RecordRun

# Автоперехід у Quick Race для тестування заїзду
.\scripts\ejecutar.ps1 -QuickRace -Segundos 70 -RecordRun

# Запуск конкретного скомпільованого бінарника
.\scripts\ejecutar.ps1 -ExePath "..\nfsport\...\ps2EntryRunner.exe"
```

### Корисні змінні середовища під час запуску

| Змінна | Значення за замовчуванням | Опис |
|---|---|---|
| `NFSMW_FPS_HUD` | `1` | Показувати FPS/час кадру у верхньому правому куті (`0` — вимкнути, `F2` — перемкнути в грі) |
| `NFSMW_DIAG` | `0` | Детальні діагностичні логи перехоплень (`1` — увімкнути) |
| `NFSMW_PERF` | `0` | Періодична телеметрія підсистем `[perf:ee-frame]`, `[perf:vu1]`, `[perf:dma]` |
| `NFSMW_VU1_JIT` | `1` | Апаратний x86-64/AVX2 JIT для VU1 (`0` — примусово інтерпретатор) |

---

## Структура репозиторію

```text
nfs-mw-pc/
├── config/
│   ├── funcmap.csv              # Карта меж функцій SLES-53857
│   ├── funcmap_symbols.csv      # Довідкові символи
│   └── recomp.template.toml     # Шаблон конфігурації PS2Recomp
├── docs/                        # Дорожня карта, архітектура, журнал досліджень, відомі заглушки
├── patches/                     # Тематичні патчі до PS2Recomp runtime / GS / VU1
├── scripts/                     # PowerShell-скрипти збірки (compilar.ps1), запуску (ejecutar.ps1) та аналізу
├── src/
│   └── nfs_overrides.cpp        # Нативні перехоплення функцій гри (HLE / оптимізації)
├── .gitignore                   # Фільтр проти коміту ROM/ELF/ресурсів гри та build-артефактів
└── README.md
```

---

## Ліцензія (License)

Вихідний код порту, патчі та скрипти у цьому репозиторії поширюються за ліцензією **GNU General Public License v3.0 (GPL-3.0)** у відповідності до ліцензії базового проєкту [PS2Recomp](https://github.com/ran-j/PS2Recomp) (GPLv3).

- Повний текст ліцензії: [GNU GPL v3.0](https://www.gnu.org/licenses/gpl-3.0.html).
- Ігровий код, асети та бінарні дані *Need for Speed: Most Wanted* залишаються власністю їхніх правовласників і не є частиною цього репозиторію.
