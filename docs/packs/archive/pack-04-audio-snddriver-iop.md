# Pack 04: Системна підтримка Audio / `SndDriver` / IOP RPC

- **Статус:** `Accepted` (перенесено в `archive/`)
- **Цільовий домен у `CAPABILITIES.md`:** `Audio / SPU2 / IOP`
- **Мета (`Goal`):** Замість точкових обходів у `SNDAEMS` / `SNDI_gettag` / `Csis` системно реалізувати HLE-обробку протоколу `SNDDRV.IRX` (`SID = 0x00534E44`, SIF Cmd `0` / `1`), щоб `Snd::Dma` та `sub_0045A6A8` коректно завершували завантаження аудіобанків і самі знімали прапорець `0x005BEC60`, розблоковуючи вхід у гонку (`pack-03`).
- **Поза межами (`Out of Scope`):**
  - Апаратна емуляція SPU2 ефектів / reverb / TimeStretch DSP.
  - Виведення реального PCM-звуку в Windows WASAPI/SDL (фокус паку — коректна робота EE↔IOP протоколу `SNDDRV` без зависань і пошкодження пам'яті).

---

## 1. Explore (Факти та висновки)

- `[VERIFIED]` В `IRX281B.BUN` містяться IOP-модулі `LGDEV.IRX`, `LIBSD.IRX`, `SDRDRV.IRX`, `SNDDRV.IRX`, `USBD.IRX`.
- `[VERIFIED]` `SNDPLATFORM_init` (`0x0046A110`):
  - реєструє обробник SIF Cmd `1` → `0x00469AD8` (`SNDDRV_iopinterrupt`, arg `0x005C1380`);
  - біндить SIF RPC `0x00534E44` (`"SND"`) на клієнт `0x005C0380`;
  - викликає `SNDDRV_rpc(0, 0x005BF6C8, 0x14)` (`0x00469088` → `sceSifCallRpc`);
  - запускає `SNDDRV_thread` (`0x00469F58`, Thread 4) та `Snd::Dma::DmaThread` (`0x0046BEA8`, Thread 5, через `0x0046B850`).
- `[VERIFIED]` `SNDDRV_iopinterrupt` (`0x00469AD8`) обробляє `type = *(pkt + 0x10)`:
  - `type == 0, 3, 5`: викликає `Snd::Dma::CompletionHandler(*(pkt + 0x0C))` (`0x0046BDD0`), де старший байт (`a0 >> 24`) — індекс DMA-слоту в `0x005CA290`.
  - `type == 2`: записує `*(pkt + 0x0C)` у `0x005C1204` і викликає `iSignalSema(*(0x005C11A4))`, пробуджуючи `SNDDRV_thread`.
- `[VERIFIED]` `sub_0045A9E0` (`SndDriver_IsIdle`) у нативному коді просто повертає `*(0x005BEC60) == 0`. Прапорець `0x005BEC60` встановлюється в `1` у `sub_00467B58` перед `SNDDRV_rpc(2, ...)` і має зніматися в `0` у `sub_0045A6A8` (`0x45a884`) **після** завершення `Snd::Dma` і виклику `SNDAEMS_addmodulebank`.
- `[VERIFIED]` Старий костиль `override_sub_0045A9E0` обнуляв `0x005BEC60` передчасно (поки `Snd::Dma` і `sub_0045A6A8` ще не завершилися), що спричиняло повторне додавання того самого банку в `SNDAEMS_addmodulebank`, закільцьовування `0x005BEC54` та `Csis`, читання сміття в `SNDI_gettag` (`0xF4CF0015`) і краш стеку в `sub_0045CC08` (`pc=0x75380578`).
- `[VERIFIED]` `ps2xRuntime` (`SIF.cpp:229`) вже має готовий механізм `ps2_stubs::dispatchSifCommand(rdram, runtime, commandId, packet, packetSize)`, який безпечно планує виклик зареєстрованого EE SIF Cmd Handler через `eeScheduler().queueInvocation`.

---

## 2. Propose (Підзадачі)

### Subtask 1: Аудит протоколу `SNDDRV` (`SifCallRpc` + `SifSendCmd` + `Snd::Dma`) та чистка звукових костилів
- **Allowed Files:** `nfs-mw-pc/src/nfs_overrides.cpp`, `nfsport/temp/r0a-source-audit/ps2xRuntime/src/lib/Kernel/Stubs/SIF.cpp`, `nfsport/temp/r0a-source-audit/ps2xRuntime/src/lib/Kernel/Syscalls/RPC.cpp`
- **Опис:**
  - Додати HLE-обробку SIF RPC `0x00534E44` (`"SND"`) у `RPC.cpp` (`cmd = 0` init, `cmd = 2` tagbuf/exec).
  - Додати перехоплення/обробку `sceSifSendCmd(cid=0, pkt, 0x30)` від `Snd::Dma::DmaThread` (`0x0046BEA8`), яке після DMA-передачі планує відповідь IOP через `ps2_stubs::dispatchSifCommand(rdram, runtime, 1, replyPkt, 0x20)` (`type = 3`, `0xC = dmaSlot << 24`), щоб `SNDDRV_iopinterrupt` → `Snd::Dma::CompletionHandler` → `sub_0045A6A8` виконувалися нативно.
  - Вимкнути передчасне обнулення `0x005BEC60` у `override_sub_0045A9E0` (відновити нативну `sub_0045A9E0`) і прибрати тимчасові обходи/діагностику `SNDAEMS`/`SNDI_gettag`/`CreateInstance`.
- **DONE WHEN:** `ps2EntryRunner` збирається без помилок, у прогоні `ejecutar.ps1 -Segundos 45 -MainMenuBenchmark` (`NFSMW_TEST_QUICK_RACE=1`) `sub_0045A6A8` сам знімає `0x005BEC60 = 0`, відсутні `SNDI_gettag RUNAWAY`, цикли `SNDAEMS`/`Csis` і краш `0x75380578`.

### Subtask 2: Експорт патчу `ps2recomp-snddrv-hle.patch` та інтеграція в `compilar.ps1`
- **Allowed Files:** `nfs-mw-pc/patches/ps2recomp-snddrv-hle.patch`, `nfs-mw-pc/scripts/compilar.ps1`
- **Опис:** Оформити зміни `SIF.cpp` / `RPC.cpp` чистим тематичним патчем і додати в `compilar.ps1`.
- **DONE WHEN:** `git -C nfsport\PS2Recomp apply --check --ignore-whitespace` проходить з кодом 0.

---

## 3. Apply (Журнал виконання)

- [x] `Explore` — Протокол `SNDDRV.IRX` (`SID 0x00534E44`, SIF Cmd `0`/`1`, `SNDDRV_iopinterrupt`, `Snd::Dma::CompletionHandler`, `sub_0045A6A8`) повністю досліджено.
- [x] Subtask 1 — Реалізація HLE `SNDDRV` RPC/SIF (`override_sub_00497140` `reply[4]=2`), VBlank-тік `EeScheduler` (`ps2recomp-snddrv-vblank-tick.patch`), динамічний R5900-інтерпретатор для AEMS-модулів (`ps2recomp-r5900-dynamic-interp.patch`), нативний `0x0045A9E0`/`0x005BEC60` та `eeWaitVSyncTicks` у `SNDPLATFORM_restore` (`override_sub_00462E20`, `ra=0x0046A8C8`).
- [x] Subtask 2 — Експорт патчів (`ps2recomp-snddrv-vblank-tick.patch`, `ps2recomp-r5900-dynamic-interp.patch`, `ps2recomp-r5900-fpu-cvt-ws.patch`) і реєстрація в `compilar.ps1`.

---

## 4. Live Acceptance Checklist

- [x] Запустити `.\nfs-mw-pc\scripts\ejecutar.ps1 -Segundos 45 -MainMenuBenchmark -RecordRun` із `NFSMW_TEST_QUICK_RACE=1` (верифіковано у `20261223T070742Z-a089c4c4` та `20261223T071153Z-6bfc762d`).
- [x] Переконатися, що аудіобанки завантажуються чисто, `QuickGame` проходить `SNDPLATFORM_restore`, `SndDriver_IsIdle` нативно скидає `0x005BEC60=0`, `QuickGame::IsStateDone` доходить до `qgState=6 (audio=1)` без зависань у `SNDAEMS`/`SNDI_gettag`/`Csis` і без крашу `0x75380578`.
- [x] Після схвалення: оновити [CAPABILITIES.md](../../CAPABILITIES.md), прогнати `python nfs-mw-pc/scripts/check_docs.py`, перенести пак у `docs/packs/archive/` і повернутися до `pack-03`.
