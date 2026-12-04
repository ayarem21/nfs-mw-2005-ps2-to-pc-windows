# Карта гостьових підсистем SLES-53857

Оновлено 2026-12-04. Стисла навігація по адресах; runtime/presentation — [ARCHITECTURE](ARCHITECTURE.md), точні залежності рендера й місця змін — [ROADMAP](ROADMAP.md#3-карта-коду-для-виконання-плану).

Адреси/імена з кешу та перенесеної карти SLUS — навігаційні дані, не доказ виконання, типів чи ABI PAL. Для нового override спершу `query_func.py`, PAL інструкції й call sites; generated `.cpp` напряму не читати.

| Підсистема | Вхід / адреса | Як досліджувати далі |
|---|---|---|
| Main loop | `0x00313650`, внутрішній PC `0x00313740` | → `0x00313490` → `0x00313320` → `0x0020B2E8` |
| Час симуляції | `0x00322E28` PrepareRealTimestep, `0x00322F58` AdvanceRealTime, `0x003230C0` AdvanceWorldTime | Cadence разом із VBlank; не прискорювати фізику для FPS |
| Display | `0x0020B2E8` eDisplayFrame | cars/UI/postprocess/waits/swap; фінальний flip call PC `0x0020DAFC` |
| Буфери | `0x00201AB0` eSwapScreenBuffers, `0x00201B58` ePutDisplayEnvironment | Swap сам по собі не frame completion |
| Scanout | `0x002088A8` VRAMView → `0x002086D8` SetVRAMView | Callback wrapper, PCRTC, ID і field |
| Очікування | `0x002082E0`, `0x00208350` | Нині overrides, ручні writes VBlank/frame-ready |
| IRQ | `0x002085A0`, `0x00207F30` → `0x00207F08` | Writer `0x002085BC` і render-stage readiness; потрібна IRQ-траса |
| Postprocess | `0x0021A008` RenderMWVisualLook | → `001FDAD8`, `00208968`, `00218B28`, `00218D08`, `00219210`, `00219818` |
| Ефекти | `0x002128C8` Blur, `0x002132E0` Bloom4, `0x00213DA0` Smear2 | GIF, feedback, alpha/depth/CLUT до scanout |
| FrontEnd car | `0x003F1080` RenderFrontEndCars | Geometry/VIF/VU; окремо від UI |
| FrontEnd | `0x00243368` PushScreen, `0x00267A18` boot transition | `MainMenu.fng` ready підтверджено логами; UI correctness ще ні |
| PAL boot data | `0x0056E830` sBootFlowPAL, `0x0056F750` ScreenFactoryData | Data refs, не назви для override |
| MemoryPool | `0x00162258` / `0x00162300` Allocate, `0x00162A48` Free | Історичний alignment fix; не пояснює всі нові матеріали |
| Pad | `0x00494540` open, `0x00494840` read, `0x004947E0` DMA select | `updateNfsPadData`; буфер `0x005CD310` |
| Архіви | ZDIR + ZZDATA0..3, `.BUN`, `.LZC` | `FRONTB.LZC` pointer у `0x00317B48`, guest PC `0x00317BD8` |
| MixMap | `0x001E7A08` | Нативний Little-Endian шлях, H-001; не повертати byteswap |
| Streaming | `0x003D4C18`, `0x003D54D8` | TrackStreamer; перевірити у першому заїзді |
| Шасі | `0x0035D0C0` Chassis::OnTaskSimulate | PAL ABI/полям ще потрібна перевірка |
| Колеса | `0x00336720`, `0x00336938`, `0x0035CEB0` | Surface/position/tire heat; разом із темпом симуляції |
| Трафік | `0x001020F0`, `0x00101060` | Update/SpawnTraffic; не доведено gameplay |

## VU1: окремий адресний простір

`.vutext` і `.DVP.overlay` — джерела мікрокоду; micro PC не є EE адресою. `VU1Interpreter::run` використовує manual/AOT/interpreter, `progressXgkick` передає PATH1. `0x0220` ERLENG/MFP уже підтриманий поточним AOT; профіль 03.12 змістив увагу на guards `2180/0878/0A60/0440/2CD8/1DE0/27A8/2EA8`. Рейтинг є sampled estimate, не підстава вимикати guards.

## Джерела істини

- Межі функцій: `config/funcmap.csv`; довідкові назви: `funcmap_symbols.csv`, `symbols_database.json`.
- Кеш/маніфест/окремі Ghidra edges: `tools/recomp_helper/cache/`; [CLI](../../tools/recomp_helper/README.md).
- Реальні активні registrations: `src/nfs_overrides.cpp`, [реєстр](known_stubs.md).
- Реальні patches/order: `scripts/compilar.ps1`; [стан пакування](../patches/README.md). Старі назви `ram-64mb`/`tailcall-diagnostics` не вважати поточним списком.
