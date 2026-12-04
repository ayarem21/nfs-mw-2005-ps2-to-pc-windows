# Архітектура порту: фактичний стан

> Рішення 2026-12-04: цільова архітектура GPU-only Vulkan/paraLLEl-GS. Видалення CPU GS, fallback, CPU-only patches/tests і дубльованих робочих директорій заплановано в R0a ROADMAP. Нижче опис поточного коду не означає збереження CPU-версії.


Оновлено 2026-12-04. Гостьова карта — [architecture_map](architecture_map.md), дії з рядками коду — [ROADMAP](ROADMAP.md). Цей файл описує реалізацію, а не цільову маркетингову архітектуру.

## Конвеєр

```text
SLES_538.57 + funcmap + PAL metadata
 → PS2Recomp → generado C++20 → MSVC runner
                  + nfs_overrides + patched runtime
EE guest → DMA/VIF1 → VU1 interpreter/manual/AOT → XGKICK PATH1
                   └ DIRECT/DIRECTHL → PATH2
GIF DMA → PATH3 → GIF arbiter → GS frontend
                               ├ CPU GS → RGBA
                               └ paraLLEl-GS Vulkan compute → scanout image
                                   → synchronous readback → RGBA
RGBA + rowPitch + frame ID → host texture / OpenGL window → EndDrawing
```

EE статично перекомпільований; апаратні GS/VU/IOP semantics усе одно реалізуються runtime. VU1 **не перенесено в GPU shaders**: він виконується на CPU через інтерпретатор, ручні блоки й opt-in AOT. Vulkan compute тут обслуговує GS. Прямого Vulkan swapchain presentation у дослідженому шляху немає.

## Володіння станом і межі

| Вузол | Відповідальність | Поточне обмеження |
|---|---|---|
| `PS2Memory::submitGifPacket` | PATH3 mask, arbiter, порядок команд | Не обходити під час async оптимізації |
| `GS::processGIFPacketImpl` / native packed/image | Dispatch до renderer | GPU packed early return обходить capture, відмінності shadow tracking |
| Opt-in GS async worker | Власні bytes команд, bounded queue (8192 / 16 MiB / 2 flips) | `flipApply` з reference captures та guest ctx треба замінити snapshot перед увімкненням |
| `GSParallelBackend` | Vulkan device, GSInterface, 4 MiB GS VRAM, scanout/readback | Один parser index, synchronous wait; умови фрагментації потребують тестів |
| `GS::submitDisplayFlipImpl` | Зафіксувати кадр і надати ID | PERF-gated виклик із wrapper; snapshot PCRTC ще не повний |
| `GSPresentationRequest` | PMODE/SMODE2/DISPLAY/DISPFB/tick/source | CSR/SMODE1 передаються пізнішим окремим читанням |
| `PresentationFrame` | Pixels/stride/size/source/ID/field | `hasGpuImage` не надає ownership image/fence |
| `UploadFrame` / `EndDrawing` | Host copy, upload і показ | Показ/повтор не тотожний новому кадру гри |
| `EeScheduler` | Guest events, threads, PAL/NTSC VBlank | Host-deadline ordering і ручні VBlank writers треба перевірити |

## Пам'ять та виконання

PS2 EE штатно має 32 MiB, але активний набір містить `ps2recomp-ram-128mb.patch`. Перед змінами перевіряти фактичні `PS2Memory` bounds конкретного EXE; маску `0x01FFFFFF` не вважати універсально безпечною. GS VRAM — окремий простір; scratchpad — `0x70000000–0x70003FFF`. EE/IOP Little-Endian.

`runtime.registerFunction(address, handler)` у `applyNfsOverrides` встановлює заміни. Кеш гостьових викликів описує оригінальні/generated edges; активний override може змінити шлях. Непрямі targets і callbacks не відновлюються повністю зі статичного callgraph. Символи, перенесені зі SLUS, не доводять PAL ABI.

Прямий C++ виклик гостьової функції може yield. Після нього не можна безумовно відновлювати локальний RA/SP, перезаписуючи scheduler state. Для кожного такого wrapper потрібен contract і guest-backed resume; leaf-випадок доводиться кодом.

## Збірка та версії

Версійований код — `nfs-mw-pc`; runtime зміни повинні зберігатися тематичними patches. Досліджене `nfsport/clean-recomp-check` має HEAD `e5636981…` плюс значний dirty diff; це не чиста база. `common.ps1` декларує `c5a9d025…`, ordered list не включає наявний AOT patch, а Vulkan link містить абсолютні paths. Розв'язання — R0, не мовчазний обхід apply errors.

paraLLEl-GS HEAD `cc6184af…`; Granite є окремою залежністю. Потрібні pinned revisions, shader assets, узгоджений MSVC runtime, Vulkan driver/device features і зафіксований device. Поточний локальний EXE — результат підготовленого дерева.

IOP/audio/input мають HLE і нативні шляхи; повний streaming/career не підтверджено. Реєстр overrides — [known_stubs](known_stubs.md). Конкретні поточні докази — [STATUS](STATUS.md).
