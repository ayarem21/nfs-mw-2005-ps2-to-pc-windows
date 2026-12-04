# Need for Speed: Most Wanted — PS2 PAL → PC

> Рішення 2026-12-04: цільова архітектура GPU-only Vulkan/paraLLEl-GS. Видалення CPU GS, fallback, CPU-only patches/tests і дубльованих робочих директорій заплановано в R0a ROADMAP. Нижче опис поточного коду не означає збереження CPU-версії.


Порт `SLES-53857` European Black Edition через статичну рекомпіляцію EE у C++20 за допомогою [PS2Recomp](https://github.com/ran-j/PS2Recomp). Поточна ціль — правильний рендер і штатний темп PAL, а не збільшення FPS ціною ефектів чи швидкості симуляції.

Репозиторій містить вихідний код, конфігурації й патчі. ELF, ресурси гри, згенерований C++, build outputs і captures не поширюються; потрібна власна копія гри.

## Стан на 2026-12-04

Порт доходить до `MainMenu.fng`. Є CPU GS і локальний Vulkan paraLLEl-GS backend; VU1 працює на CPU через interpreter/manual/AOT. Vulkan scanout зараз читається назад на CPU та показується через OpenGL. Повна графічна правильність, оригінальний PAL cadence, gameplay, звук і save/load ще не підтверджені.

Новіші збережені GPU-прогони поточного EXE: приблизно 4,4–4,8 нових ID/с у меню. Це не завершений іграбельний порт. Поточний Vulkan/AOT ще потребує пакування у відтворювану збірку; стандартний launcher може вибрати інше дерево EXE.

## Почати тут

1. [ROADMAP](docs/ROADMAP.md) — детальний план R0–R9: функції, адреси, рядки, залежності, перевірки.
2. [STATUS](docs/STATUS.md) — актуальні SHA/прогони/тести й межі доказів.
3. [CURRENT_ISSUE](docs/CURRENT_ISSUE.md) — активні блокери.
4. [ARCHITECTURE](docs/ARCHITECTURE.md) і [architecture_map](docs/architecture_map.md) — runtime та гостьові підсистеми.
5. [HYPOTHESES](docs/HYPOTHESES.md), [INVESTIGATION_GUIDE](docs/INVESTIGATION_GUIDE.md), [RESEARCH_EXAMPLES](docs/RESEARCH_EXAMPLES.md) — припущення, протокол, зовнішні аналоги.
6. [known_stubs](docs/known_stubs.md), [patches](patches/README.md) — заміни та стан пакування.

Історія досліджень збережена в [архіві STATUS](docs/archive/STATUS_THROUGH_20261203.md). Щоденна робота починається з короткого актуального резюме, не з читання всього архіву.

## Структура й інструменти

`src/` — overrides; `config/` — funcmap/recompiler; `patches/` — runtime зміни; `scripts/` — build/run/report; `docs/` — план і докази. Робочі дерева та artifacts — у сусідній `nfsport/` в межах сесії. Game directory автоматично визначається скриптами.

Середовище: Windows x64, C++20/MSVC, CMake/Ninja, native Git, Python 3.11+ для helper CLI; для Vulkan — pinned paraLLEl-GS/Granite, shaders і сумісний драйвер. Усі shell-виклики — PowerShell, записи — тільки в дозволеній папці на E:.

Перш ніж запускати `scripts/compilar.ps1`/`ejecutar.ps1`, виконати R0: узгодити pin/patch order, прибрати cmd/vcvars шлях і зробити вибір EXE однозначним. Документація не видає цей незавершений pipeline за готовий quick start.

Приклад безпечного аналізу з кореня сесії:

```powershell
python -B tools/recomp_helper/query_func.py 0x002088A8 --code --max-code-lines 100
python -B tools/recomp_helper/find_memory_refs.py 0x0054B8EC --max 30
```

[Повний довідник helper CLI](../tools/recomp_helper/README.md). Generated `.cpp` аналізувати через helper, не прямим читанням.
