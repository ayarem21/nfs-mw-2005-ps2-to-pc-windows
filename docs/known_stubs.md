# Known Stubs, HLE Overrides & PS2 Syscall Wrappers
## NFS: Most Wanted (PS2, SLES-53857) Recompilation

> GS-описи звірено: 2026-12-04; інші записи — історичний реєстр 2026-11-30 | Джерело: `nfs-mw-pc/src/nfs_overrides.cpp`

Цей реєстр є навігаційним переліком зареєстрованих `runtime.registerFunction(addr, handler)`
у `applyNfsOverrides`. Агент **НЕ ПОВИНЕН** повторно реалізовувати стаби/оверрайди
що вже присутні тут. Перед додаванням нового — перевірити цей файл.

---

## Категорії заглушок

### 1. Null / Safety Stubs (poison pointers)

| Адреса | Обробник | Призначення |
|---|---|---|
| `0x00000000` | `stub_null_call` | NULL pointer guard |
| `0x00000001` | `stub_null_call` | Мінімальна адреса |
| `0xEEEEEEEE` | `stub_null_call` | MSVC heap poison |
| `0xEEEEEEF0` | `stub_null_call` | MSVC heap poison +2 |
| `0xEEEEEFF0` | `stub_null_call` | MSVC heap poison variant |
| `0xCDCDCDCD` | `stub_null_call` | MSVC uninit stack |
| `0xDDDDDDDD` | `stub_null_call` | MSVC freed heap |
| `0x01000000` | `override_stub_01000000` | Out-of-range IOP addr |
| `0x005488F0` | `override_stub_005488F0` | Unknown stub |

---

### 2. PS2 Kernel / IOP Syscalls (HLE)

| Адреса | Символ | Опис |
|---|---|---|
| `0x0049A380` | `override_sub_0049A380` | BIOS syscall table probe intercept |
| `0x00495580` | `override_SleepThread` | `SleepThread` HLE |
| `0x004956A0` | `override_WaitSema` | `WaitSema` HLE |
| `0x00495680` | `override_SignalSema` | `SignalSema` HLE |

---

### 3. SIF / RPC

| Адреса | Символ | Опис |
|---|---|---|
| `0x004979F8` | `override_sceSifBindRpc` | sceSifBindRpc HLE (non-blocking) |
| `0x00497BC8` | `override_sub_00497BC8` | SIF RPC call |
| `0x00497DC0` | `override_sub_00497DC0` | SIF RPC poll/wait |
| `0x004973B8` | `override_sub_004973B8` | RPC async worker |
| `0x004904A8` | `override_sub_004904A8` | RPC/event sync |
| `0x0048CFB0` | `override_sub_0048CFB0` | File/RPC worker |

---

### 4. DualShock 2 / Pad Input (HLE)

| Адреса | Символ | Опис |
|---|---|---|
| `0x00494540` | `override_sub_00494540` | `scePadPortOpen` — ініціалізація слота 0 |
| `0x00494840` | `override_sub_00494840` | `scePadRead` — зчитування стану |
| `0x004947E0` | `override_sub_004947E0` | `padGetDmaStr` — DMA стрім |
| `0x00494110` | `override_sub_00494110` | Pad init helper |

> **Буфери:** `0x005CD310` (слот 0), `0x00EECF30` / `0x00EED1F0` (вирівнювання)

---

### 5. Sound / SPU2 / Audio (HLE stubs)

| Адреса | Символ | Опис |
|---|---|---|
| `0x0048EF10` | `override_sub_0048EF10` | Sound init / SPU2 |
| `0x0048EEB8` | `override_sub_0048EEB8` | Sound init variant |
| `0x0048D130` | `override_sub_0048D130` | Audio stream open |
| `0x0048DDE8` | `override_sub_0048DDE8` | RealFile::GetInfoFastByName (підмінений bFile stub) |
| `0x0038D1A0` | `override_sub_0038D1A0` | Audio callback A |
| `0x0038D200` | `override_sub_0038D200` | Audio callback B |
| `0x0048E298` | `override_sub_0048E298` | Audio loader |
| `0x0048E138` | `override_sub_0048E138` | Audio buffer |
| `0x0048C570` | `override_sub_0048C570` | SPU2 init |

> ⚠️ `sub_001E7A08` (sound wait loop, `MAPOUTPUT.mxb`) — **видалено**, виконується нативно

---

### 6. Mutex / Threading (single-threaded PC host)

| Адреса | Символ | Опис |
|---|---|---|
| `0x00490BE8` | `override_sub_00490BE8` | MutexInit (NOP на PC) |
| `0x00490C30` | `override_sub_00490C30` | MutexDelete (NOP) |
| `0x00490C50` | `override_sub_00490C50` | MutexLock (NOP) |
| `0x00490D38` | `override_sub_00490D38` | MutexUnlock (NOP) |

---

### 7. Memory Pool (MemoryPool / MemoryHeap)

| Адреса | Символ | Опис |
|---|---|---|
| `0x00162258` | `override_sub_00162258` | MemoryPool::Allocate (128-byte alignment fix) |
| `0x00162300` | `override_sub_00162300` | MemoryPool::Allocate variant |
| `0x00162A48` | `override_sub_00162A48` | MemoryPool::Free |
| `0x00162A50` | `override_sub_00162A50` | MemoryPool::Free variant |
| `0x00161058` | `override_sub_00161058` | Pool sentinel init |
| `0x0018CF30` | `override_sub_0018CF30` | AllocateWrapper |
| `0x0018CF58` | `override_sub_0018CF58` | FreeWrapper |
| `0x00162B68` | `override_sub_00162B68` | `bStringHash` (init `0xFFFFFFFF`, `h = h * 33 + c`) |
| `0x0015DF60` | `override_sub_0015DF60` | `bMemCpy` (`std::memmove` у межах RDRAM без `eeCheckpointDue()`) |
| `0x0015E070` | `override_sub_0015E070` | `bMemSet` (`std::memset` у межах RDRAM без `eeCheckpointDue()`) |
| `0x002A98B0` | `override_sub_002A98B0` | `bMemZero` (маршрутизує tail-jump у `override_sub_0015E070` із `val=0`) |
| `0x001FA728` | `override_sub_001FA728` | `GetTextureInfo` fast-path (256-слотовий кеш `0x005521D0`, промах -> `sub_001FA728`) |
| `0x001F35D8` | `override_sub_001F35D8` | `eModel::ApplyReplacementTextureTable` (нативний цикл + fast-path кешу `0x005521D0`) |
| `0x001F3570` | `override_sub_001F3570` | `eModel::RestoreReplacementTextureTable` (нативний цикл відновлення слотів) |
| `0x001F30B8` | `override_sub_001F30B8` | Реєстрація/refcount у 182-слотовій таблиці текстур (`0x00551B28`) |
| `0x001F3490` | `override_sub_001F3490` | `eModel::AttachReplacementTextureTable` (маршрутизує tail-jump у `override_sub_001F30B8`) |

---

### 8. Event Manager / Observer

| Адреса | Символ | Опис |
|---|---|---|
| `0x00153E48` | `override_sub_00153E48` | Event manager queue |
| `0x00153F28` | `override_sub_00153F28` | Event manager variant |
| `0x0015A078` | `override_sub_0015A078` | Observer RefCount Delete |
| `0x0015AB48` | `override_sub_0015AB48` | Observer null-check guard |
| `0x00153A58` | `override_sub_00153A58` | Event helper |
| `0x00154008` | `override_sub_00154008` | Registered lookup |

---

### 9. FrontEnd / UI / BootFlow

| Адреса | Символ | Опис |
|---|---|---|
| `0x00243368` | `override_sub_00243368` | `cFrontEndManager::PushScreen` (auto-advance BootFlow) |
| `0x002436D8` | `override_sub_002436D8` | FrontEnd sub |
| `0x00243730` | `override_sub_00243730` | FrontEnd sub |

---

### 10. Object Sort / Comparators

| Адреса | Символ | Опис |
|---|---|---|
| `0x00161890` | `override_sub_00161890` | Leaf comparator (native now) |
| `0x001618B0` | `override_sub_001618B0` | Leaf comparator 2 (native now) |
| `0x0015C1B8` | `override_sub_0015C1B8` | Sort helper |
| `0x0015BF18` | `override_sub_0015BF18` | Sort helper 2 |
| `0x002A3F80` | `override_sub_002A3F80` | qsort comparator (inputmap) |

---

### 11. GS / Rendering

| Адреса | Символ | Опис |
|---|---|---|
| `0x002088A8` | `override_sub_002088A8` | VSync flipper. Під `NFSMW_PERF=1` повідомляє GS про flip із `eDisplayFrame` після запису регістрів показу. |
| `0x002082E0` | `override_sub_002082E0` | WaitUntilVSync замінено ручним інкрементом VBlank; R8 вимагає IRQ-траси перед відновленням native wait. |
| `0x00208350` | `override_sub_00208350` | eWaitUntilRenderingDone: ручні frame-ready/statistics/VBlank updates; R8, не підтвердження завершення GPU. |
| `0x001CA600` | `override_sub_001CA600` | Frame timing |
| `0x0043FE6C–90` | `override_sub_0043FE*` | Frame pacing timers |
| `0x001FE000` | ~~`override_sub_001FE000`~~ | Видалено, nativе |
| `0x001F5CD0` | `override_sub_001F5CD0` | Render sub |
| `0x001F1AF0` | `override_sub_001F1AF0` | Lighting init A |
| `0x001F1B88` | `override_sub_001F1B88` | Lighting init B |
| `0x0020E3E0` | `override_sub_0020E3E0` | Env/Lighting init |
| `0x0020E980` | `override_sub_0020E980` | Env/Lighting init 2 |

---

### 12. Filesystem / Asset

| Адреса | Символ | Опис |
|---|---|---|
| `0x0017C738` | `override_sub_0017C738` | Asset load |
| `0x004A8558` | `override_sub_004A8558` | FS helper |

---

### 13. JoyLog / Debug Subsystem

| Адреса | Символ | Опис |
|---|---|---|
| `0x00319970` | `override_sub_00319970` | JoyLog disable |
| `0x00318A70` | `override_sub_00318A70` | JoyLog flush |

---

### 14. String / CRT (Sony newlib)

| Адреса | Символ | Опис |
|---|---|---|
| `0x004A6AD8` | `override_strcmp` | strcmp (виправлено — раніше помилково був override_strncpy) |
| `0x004A73C8` | — | **Видалено!** (раніше помилково override_strlen замість fflush) |

> ⚠️ `0x004A73C8` — Sony newlib `fflush`. НЕ перехоплювати.

---

### 15. Scheduler / Threading Primitives

| Адреса | Символ | Опис |
|---|---|---|
| `0x00314950` | `override_sub_00314950` | Thread wait |
| `0x00314838` | `override_sub_00314838` | Thread signal |
| `0x003145D8` | `override_sub_003145D8` | Thread sync |
| `0x00314468` | `override_sub_00314468` | Thread util |
| `0x003140D8` | `override_sub_003140D8` | Thread util 2 |

---

### 16. Funcmap-Split Bridges (видалені — виконуються нативно)

Нижче — адреси, що **були** оверрайдами, але видалені після того, як функції
правильно розбито у `funcmap.csv` і вони виконуються нативно:

```
0x00386A58  0x00322F58  0x004907B8  0x003256D0  0x00325C28
0x00163D30  0x00314218  0x00146CD0  0x00146CD8  0x0019E188
0x0019E1E8  0x001A2668  0x0019E110  0x001F0E00  0x00223700
0x00223704  0x00242F98  0x001F5A70  0x0031BDA0  0x0031BDA4
0x0031BDA8  0x0031BFB8  0x0031BDD8  0x0031C000  0x00315178
0x002DC658  0x0031A570  0x00314978  0x003194C0
```

---

## Правила для AI-агента щодо стабів

1. **Перед реєстрацією нового override** — перевірити цей список (щоб не дублювати).
2. **Перед видаленням override** — перевірити, чи функція дійсно виконується нативно (запустити з діагностикою).
3. **При виявленні проблеми у stub** — не нашаровувати новий обхід. Аналізувати першопричину.
4. **stub_null_call** — ніколи не прибирати poison-pointer stubs (вони захищають від MSVC heap corruption при `free()`).
5. **override_strcmp / Sony newlib** — не чіпати `0x004A73C8`, `0x004A6AD8` без аудиту InputMapping.

## Аудит 2026-12-14

Додано нативний string-override `0x00162C20` (`override_sub_00162C20`, `bStrCpy`), оверрайди вводу `0x002FFBC0` (`ActionQueue::FetchCurrentValues`) і `0x002FFDE8` (`ActionQueue::IO_UpdateFromDevice`), а також рендер-хелпери `0x001FC5E8` (`eDmaDataList::Init`), `0x001FC6A8` (`SetLocalWorldMatrix`), `0x001FC738` (`SetLightMaterial`), `0x001FC7C8` (`SetLightContext`), `0x001FC890` (`SetBoneMatrixPack`) і `0x00215E78` (`eStripData::GetAABB`).

## Аудит 2026-12-04

Overrides не додано й не видалено. GS wrappers перевірено за рядками 3073–3190 і registrations 10582–10594. PERF-залежний flip та ручні VBlank writers лишаються завданнями [R1/R8](ROADMAP.md). Решта цього історичного реєстру не є повним повторним аудитом усіх registrations.
