# Architecture Map — EA Black Box Engine Subsystems
## NFS: Most Wanted (PS2, SLES-53857) Recompilation

> Оновлено: 2026-12-01 | Статус: Phase 4 (Graphics/GS) активний

Цей файл — швидкий довідник по підсистемах рушія EA Black Box
для AI-агентів. Позначки з карти символів описують знайдені точки входу. Поведінку підсистем підтверджують окремі траси та дослідження. Позначка done/working означає локальний етап, не повну точність емуляції чи завершений gameplay. Активні обмеження — у [CURRENT_ISSUE.md](CURRENT_ISSUE.md), спростування — у [HYPOTHESES.md](HYPOTHESES.md), правила PAL/NTSC та replay — у [INVESTIGATION_GUIDE.md](INVESTIGATION_GUIDE.md).

---

## Карта підсистем

```
EE Core (MIPS R5900 294MHz)
├── CRT0 / Entry                    0x00436270   [✅ done]
├── Global Ctors                    __do_global_ctors_aux  [✅ done]
├── Main Loop                       PC 0x00313740 у sub_00313650 [✅ active]
└── EE Thread Scheduler             8 active threads  [✅ done]

EA Black Box Engine Core
├── Memory
│   ├── MemoryPool::Allocate        0x00162258 / 0x00162300  [✅ override]
│   ├── MemoryPool::Free            0x00162A48               [✅ native]
│   └── Scratchpad RAM              0x70000000–0x70003FFF    [✅ routed]
│
├── Event System
│   ├── Observer RefCount Delete    0x0015A078 / 0x0015AB48  [✅ override]
│   ├── Event Manager               0x00153E48 / 0x00153F28  [✅ override]
│   └── Object Sort Comparator      0x00161890 / 0x001618B0  [✅ override]
│
├── Filesystem / Big Archive (ZDIR)
│   ├── bFile / RealFile            0x0048DDE8               [✅ override]
│   ├── ZDIR.BIN parser             tools/zdir_tool.py       [✅ done]
│   ├── DJB2 chunk hash             EA uppercase bStringHash [✅ verified]
│   └── LBA sector serving          ps2recomp-disc-layout    [✅ patch]
│
├── Attrib / Vault System
│   ├── FindVaultContaining         O(1) hash override       [✅ override]
│   ├── StoreRaceList               linear scan fix          [✅ done]
│   └── FE_ATTRIB.BIN               Attrib::Gen::*           [✅ loaded]
│
├── FrontEnd / FEng UI
│   ├── cFrontEndManager::PushScreen 0x00243368             [✅ override — auto-advance]
│   ├── BootFlow PAL table           0x0056E830 sBootFlowPAL [✅ mapped]
│   ├── ScreenFactoryData            0x0056F750              [✅ mapped]
│   ├── loading_boot.fng             [✅ rendered]
│   ├── MW_LS_Splash.fng             [✅ rendered, BMW M3 GTR backdrop]
│   └── MainMenu.fng                 [✅ open, 3D background active]
│
├── Input
│   ├── scePadPortOpen (libpad)      0x00494540              [✅ override]
│   ├── padGetState / padRead        HLE native emulation    [✅ done]
│   └── DualShock 2 analog synthesis 0x005CD310 buf          [✅ done]
│
└── Object Comparators / Sort
    ├── sub_0015C2E0 (sort 60+ calls) leaf comparators      [✅ native]
    └── sub_00161058 / 00161210      pool sentinel init      [✅ override]

GS — Graphics Synthesizer
├── GSCpuBackend                                            [🟡 partial]
│   ├── DrawTriangle / DrawSprite    CPU rasterizer          [✅ working]
│   ├── UploadImage                  PSMT8/PSMCT32/CT16S    [🟡 fragment hypothesis H-005]
│   ├── CLUT Upload (PSMCT32→P8)     WriteCT32/ReadP8       [🟡 tiling TBD]
│   └── Present / copyLatchedFrame   512×448 → host window  [✅ working]
├── DISPFB1/2 / DISPLAY1/2 regs      GS priv 0x12001000+   [✅ mapped]
├── VSync switcher                   sub_002088A8           [✅ known]
├── knownFramePsmByFbp[512]           fbp=0/128 CT32 fix    [✅ patch]
├── COLCLAMP                          state.colclamp&1      [✅ done]
└── Frame Buffer Pixel Formats
    ├── PSMCT32  (32-bit RGBA)                              [✅]
    ├── PSMCT16S (16-bit splash offscreen)                  [✅]
    ├── PSMT8    (8-bit palettized — FRONTB.LZC)            [🟡 tiling open]
    └── PSMZ24   (24-bit depth fragment hypothesis)          [🟡 open]

VU0 / VU1 (Vector Units)
├── VU0 (COP2)
│   ├── vf0 init fix                  R5900Context ctor     [✅ patch]
│   ├── PEXEW/PEXEH/PEXCW shuffle fix ps2recomp-mmi.patch  [✅ patch]
│   └── bVec4xMatrix (sub_0015DED0)                        [✅ clean]
├── VU1
│   ├── .vutext segment               0x004BE9C0 14 976 B   [✅ mapped]
│   ├── 9× .DVP.overlay blocks                             [✅ mapped]
│   ├── ISUB+JR vi2 pipeline hazard   ps2_vu1_lower.cpp fix [✅ patch]
│   ├── XGKICK / GIF packet submit                         [✅ working]
│   ├── MSCAL/kFr: 2.6k–3.5k/frame (41k–51k tris)        [✅ verified]
│   ├── Microcode entry PC=0x0000 (hot path in menu ~98%)  [🟡 recomp planned]
│   └── VU1 dominates profile → target for AOT recompile  [🟡 Phase 7]
│
└── VU1 ISA fixes (ps2recomp-isa-and-runtime-fixes.patch):
    COP1_S_SQRT, MMI_PSLLH/PSRLH/PSRAH, PADDUH/PSUBUH,
    PSLLVW/PSRLVW/PSRAVW, PABSW/PABSH, VRNEXT/VSQI/VSQD,
    31-bit rand(), FE_TONEAREST in VU1 XGKICK

IOP / RPC / Kernel
├── BIOS Syscall Table Probe          0x0049A380             [✅ override]
├── sceSifInitRpc                     HLE stub               [✅ done]
├── EE Timer 2 IRQ                    sub_0049AE78 (INTC 11) [✅ analyzed]
├── EE Thread Scheduler               preemption safety       [✅ verified]
└── IOP Module Loader (IRXLoader)     IRX281A/B.BUN          [✅ native]

Sound (SPU2)
├── Miniaudio / WASAPI backend                              [🟡 init done]
├── MAPOUTPUT.mxb (MixMap)            SOUND\MixMaps\         [✅ unblocked]
├── NFSMixMap::PreProcessMixMap      0x001E7A08              [✅ native]
└── SPU2 streaming                                          [⚪ pending]

Asset Streaming
├── TrackStreamer::Loader             0x003D4C18             [map]
├── TrackStreamer::LoadDiscBundle     0x003D54D8             [map]
├── CarStreamer                       addr TBD               [⚪ pending]
├── GAMEPLAY.LZC                                            [✅ mounted]
├── MAPOUTPUT.mxb                                           [✅ mounted]
└── GLOBALA.BUN / GlobalMemoryFile                         [✅ loaded]
```

---

## Відомі адреси ключових функцій

| Символ | Адреса | Статус |
|---|---|:---:|
| `main` / Engine Boot | `0x0016214C` | ✅ |
| `MainLoop` | `0x00313740`, внутрішній PC функції `0x00313650` | ✅ active |
| `cFrontEndManager::PushScreen` | `0x00243368` | ✅ override |
| `BootFlowManager::ChangeToNextBootFlowScreen` | `0x00267A18` | ✅ native |
| `sub_00267A18` (BootFlow change) | `0x00267A18` | ✅ |
| `sBootFlowPAL` table | `0x0056E830` | ✅ mapped |
| `ScreenFactoryData` | `0x0056F750` | ✅ mapped |
| `MemoryPool::Allocate` | `0x00162258` | ✅ override |
| `MemoryPool::Free` | `0x00162A48` | ✅ native |
| `FindVaultContaining` (hash O(1)) | `0x00???` | ✅ override |
| `scePadPortOpen` | `0x00494540` | ✅ override |
| `override_sub_0049A380` (BIOS probe) | `0x0049A380` | ✅ override |
| VU1 hot entry | `PC=0x0000` | 🟡 recomp target |
| Render dispatcher | `sub_0020B2E8` | ✅ mapped |
| VSync flipper | `sub_002088A8` | ✅ known |
| DualShock2 buffer | `0x005CD310` | ✅ |
| DualShock2 buffer2 | `0x00EECF30` / `0x00EED1F0` | ✅ |

---

## Відомі рядкові маркери (для find_memory_refs.py --string)

`FRONTEND\FRONTB.LZC` лежить у `.rodata` за `0x004EE900`. Згенерований код `sub_00317B48` формує цей покажчик на інструкції `0x00317BD8`.

```
GLOBALA.BUN          GAMEPLAY.LZC          MAPOUTPUT.mxb
FRONTB.LZC           LANGUAGETEXTURES.BIN  FE_ATTRIB.BIN
GlobalMemoryFile.bin ZDIR.BIN              ZZDATA0.BIN
IRX281A.BUN          IRX281B.BUN           SLES_538.57
AITrafficManager     TrackStreamer          CarStreamer
Attrib::             bFile                 LookupFile
```

---

## Формат даних архівів EA

| Формат | Хеш | Опис |
|---|---|---|
| `.BUN` bundle | DJB2 uppercase EA | Chunk-based asset container |
| `.LZC` | JDLZ decompress | Compressed texture/data bundle |
| `ZDIR.BIN` | — | Archive directory (1,497 descriptors) |

## Фізика авто, коліс і трафік

Ці адреси входів звірено між поточною картою функцій і картою символів, зіставленою з `SLUS-21351`. Поля структур і поведінка під час заїзду ще потребують перевірки на `SLES-53857`. [Карта функцій](../config/funcmap.csv) · [Символьна карта](../config/funcmap_symbols.csv)

| Підсистема | Вхід | Де продовжити аналіз |
|---|---|---|
| Шасі | `0x0035D0C0` `Chassis::OnTaskSimulate` | Задача симуляції шасі та її перехід у реалізацію |
| Шини | `0x0035CEB0` `Chassis::DoTireHeat` | Оновлення температури шин |
| Колеса | `0x00336720` `Wheel::UpdateSurface`, `0x00336938` `Wheel::UpdatePosition` | Дані поверхні `SimSurface` й обчислення положення колеса |
| Трафік | `0x001020F0` `AITrafficManager::Update`, `0x00101060` `AITrafficManager::SpawnTraffic` | Оновлення менеджера та створення машин трафіку |
| `.mxb` | — | Sound MixMap (Little-Endian) |
| `funcmap.csv` | — | Function boundary map (20,474 entries) |
| `funcmap_symbols.csv` | — | Enriched symbols (12,355 / 72.8%) |
| `symbols_database.json` | — | Symbol DB for tooling |

---

## Patches застосовані до PS2Recomp runtime

| Патч | Що виправляє |
|---|---|
| `ps2recomp-ram-64mb.patch` | Розширення RDRAM до 64MB |
| `ps2recomp-disc-layout.patch` | LBA сектори з host файлів |
| `ps2recomp-sparse-function-table.patch` | NULL/0xEEEE dispatch safety |
| `ps2recomp-incremental-codegen.patch` | Незмінений timestamp → no rebuild |
| `ps2recomp-fast-link.patch` | Вимкнено /GL /LTCG /OPT:ICF |
| `ps2recomp-vfs-stdio.patch` | stdout/stderr → host |
| `ps2recomp-tailcall-diagnostics.patch` | Tail-call continuation |
| `ps2recomp-gs-framebuffer-fallback.patch` | FBP pixel format tracking |
| `ps2recomp-isa-and-runtime-fixes.patch` | ISA translator bugs (COP1, MMI, VU) |
| `ps2recomp-vu0-vf0-init.patch` | VF0=(0,0,0,1) у всіх потоках |
| `ps2recomp-mmi-shuffle.patch` | PEXEW/PEXEH/PEXCW shuffle masks |
| `ps2recomp-vu1-*.patch` | VU1 SIMD/idle/XGKICK оптимізації |
