// ==============================================================================
// Need for Speed: Most Wanted (PS2 Static Recompilation - PC Port)
// Game Overrides and Diagnostics
// ==============================================================================

#include "nfs_overrides.h"
#include "container_overrides.h"
#include "game_overrides.h"
#include "nfs_config.h"
#include "ps2_stubs.h"
#include "runtime/ee_scheduler.h"
#include "runtime/ps2_memory.h"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unordered_map>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace ps2_stubs {
bool dispatchSifCommand(uint8_t *rdram, PS2Runtime *runtime, uint32_t commandId,
                        const void *packet, size_t packetSize) noexcept;
void sceSifAddCmdHandler(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);
}

// Forward declarations in global namespace:
void sub_00203118_0x203118(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00205E90_0x205e90(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002031F0_0x2031f0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002032F0_0x2032f0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00204368_0x204368(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0020E3E0_0x20e3e0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0020E980_0x20e980(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00162500_0x162500(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002A3BA8_0x2a3ba8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002A3C70_0x2a3c70(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00494110_0x494110(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00494840_0x494840(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_004947E0_0x4947e0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002086D8_0x2086d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0043693C_0x43693c(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00436978_0x436978(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0043E128_0x43e128(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00243B90_0x243b90(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0046EBE8_0x46ebe8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00462E20_0x462e20(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00293288_0x293288(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001FA728_0x1fa728(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001F35D8_0x1f35d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0015DF60_0x15df60(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0015E070_0x15e070(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_004A8558_0x4a8558(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002DC658_0x2dc658(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00313650_0x313650(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00312D78_0x312d78(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0017C738_0x17c738(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00317560_0x317560(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031A540_0x31a540(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031A518_0x31a518(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00317598_0x317598(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00317420_0x317420(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00154008_0x154008(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00317160_0x317160(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00315178_0x315178(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00314978_0x314978(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00314838_0x314838(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_003145D8_0x3145d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00314468_0x314468(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_003140D8_0x3140d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00314950_0x314950(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00156470_0x156470(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001564F0_0x1564f0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002B3AA8_0x2b3aa8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002BB200_0x2bb200(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00385FF0_0x385ff0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00497BC8_0x497bc8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031A908_0x31a908(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031BC20_0x31bc20(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031B6D8_0x31b6d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031C000_0x31c000(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00296480_0x296480(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002436D8_0x2436d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00243730_0x243730(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00155FF0_0x155ff0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048DDE8_0x48dde8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00153A58_0x153a58(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_003D3020_0x3d3020(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_003D2FC0_0x3d2fc0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001F5CD0_0x1f5cd0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001F5A70_0x1f5a70(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0015C1B8_0x15c1b8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0015BF18_0x15bf18(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001F1AF0_0x1f1af0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001F1B88_0x1f1b88(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001504F8_0x1504f8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0027B7C0_0x27b7c0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002935D0_0x2935d0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0027B3D8_0x27b3d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0027B470_0x27b470(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00294B58_0x294b58(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001FA578_0x1fa578(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00319AA0_0x319aa0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031BEF0_0x31bef0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00317CA0_0x317ca0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00317A08_0x317a08(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_003179B8_0x3179b8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00317978_0x317978(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001A84D0_0x1a84d0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001A8CA0_0x1a8ca0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001A8B40_0x1a8b40(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002675D0_0x2675d0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0027A408_0x27a408(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0024A2F8_0x24a2f8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0027A370_0x27a370(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00244B70_0x244b70(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0027A3A8_0x27a3a8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00268380_0x268380(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0026B058_0x26b058(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0026B278_0x26b278(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_003174F0_0x3174f0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00317D10_0x317d10(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002444D8_0x2444d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00267948_0x267948(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00267A18_0x267a18(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00243368_0x243368(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00243560_0x243560(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00244608_0x244608(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_003138D8_0x3138d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0027BC38_0x27bc38(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0027BAE8_0x27bae8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0027B838_0x27b838(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002961D8_0x2961d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00395E18_0x395e18(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0025B498_0x25b498(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00396590_0x396590(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0025C0D0_0x25c0d0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0025D428_0x25d428(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002978C8_0x2978c8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00279DE8_0x279de8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00244530_0x244530(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0020DD08_0x20dd08(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00267EA0_0x267ea0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001E7800_0x1e7800(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001E7960_0x1e7960(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001E7A08_0x1e7a08(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001EBA40_0x1eba40(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);

// Forward declarations of recompiled functions called by global constructors
// and VFS:
void sub_0014F320_0x14f320(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00158600_0x158600(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00164BB8_0x164bb8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0017F828_0x17f828(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001C2080_0x1c2080(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001ED8B8_0x1ed8b8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00223700_0x223700(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0024E0E0_0x24e0e0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0028B3F8_0x28b3f8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002A0E50_0x2a0e50(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00309C20_0x309c20(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00327348_0x327348(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0037CEF0_0x37cef0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0038F818_0x38f818(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_003CF0E8_0x3cf0e8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_003E0FB0_0x3e0fb0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_004907B8_0x4907b8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);

void sub_004BE940_0x4be940(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_004953E0_0x4953e0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00492398_0x492398(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00490750_0x490750(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00510C98_0x510c98(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001F42D8_0x1f42d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002099D8_0x2099d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0020A9C8_0x20a9c8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048FF98_0x48ff98(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048F990_0x48f990(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048EFB0_0x48efb0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048EE78_0x48ee78(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048BE98_0x48be98(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00488B48_0x488b48(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0046C0B0_0x46c0b0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0045F5F0_0x45f5f0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0045A048_0x45a048(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0044FC68_0x44fc68(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0044DF88_0x44df88(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0044B7D0_0x44b7d0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00532720_0x532720(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00510680_0x510680(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00434160_0x434160(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0040D3F0_0x40d3f0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_003A5070_0x3a5070(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00345C58_0x345c58(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002CDF38_0x2cdf38(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002A91B8_0x2a91b8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001A03F0_0x1a03f0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0013BE90_0x13be90(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);

void sub_001629B0_0x1629b0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048C898_0x48c898(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);

void sub_0015FE88_0x15fe88(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);

void sub_00161210_0x161210(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_004902D0_0x4902d0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00490C30_0x490c30(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00490C50_0x490c50(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00490D38_0x490d38(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00316298_0x316298(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00316770_0x316770(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031ACD0_0x31acd0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031ADE0_0x31ade0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031B088_0x31b088(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031B220_0x31b220(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048FBF8_0x48fbf8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048D130_0x48d130(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0015E200_0x15e200(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031A0E0_0x31a0e0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0031A2B0_0x31a2b0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048C818_0x48c818(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048D638_0x48d638(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048D720_0x48d720(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048D7F8_0x48d7f8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048D820_0x48d820(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048D9B8_0x48d9b8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048CDD8_0x48cdd8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048C570_0x48c570(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048CFB0_0x48cfb0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_004904A8_0x4904a8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048C490_0x48c490(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048E8C8_0x48e8c8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);

namespace nfsmw {
static uint32_t s_currentRenderSp = 0;
static uint32_t s_currentRenderRa = 0;

#ifdef _WIN32
static R5900Context *s_lastContext = nullptr;
#endif

inline bool isPerfEnabled() {
  static const bool enabled = []() {
    const char *env = std::getenv("NFSMW_PERF");
    return env && env[0] == '1';
  }();
  return enabled;
}

struct EePerfCounters {
  uint64_t frameUs = 0;
  uint64_t outFrameUs = 0;
  uint64_t feRenderUs = 0;
  uint64_t render3dUs = 0;
  uint64_t loadProcUs = 0;
  uint64_t decompUs = 0;
  uint64_t fngChunkUs = 0;
  uint32_t frames = 0;
  std::chrono::steady_clock::time_point lastFrameExit{};
  std::chrono::steady_clock::time_point winStart{};
  bool inited = false;
};
static EePerfCounters s_eePerf;

struct EeScopedTimer {
  uint64_t &acc;
  bool active;
  std::chrono::steady_clock::time_point t0;
  explicit EeScopedTimer(uint64_t &target, bool en) noexcept
      : acc(target), active(en) {
    if (active)
      t0 = std::chrono::steady_clock::now();
  }
  ~EeScopedTimer() {
    if (active) {
      acc += static_cast<uint64_t>(
          std::chrono::duration_cast<std::chrono::microseconds>(
              std::chrono::steady_clock::now() - t0)
              .count());
    }
  }
};

inline void tailCallGuest(uint8_t *rdram, R5900Context *ctx,
                          PS2Runtime *runtime, uint32_t targetAddr) {
  ctx->pc = targetAddr;
  if (runtime && runtime->hasFunction(targetAddr)) {
    PS2Runtime::RecompiledFunction fn = runtime->lookupFunction(targetAddr);
    if (fn) {
      fn(rdram, ctx, runtime);
    }
  }
}

inline const uint8_t *getGuestPtr(const uint8_t *rdram, uint32_t addr) {
  if (ps2IsScratchpadAddress(addr)) {
    uint8_t *sp = ps2GetScratchpadHostPtr();
    if (sp) {
      return sp + ps2ScratchpadOffset(addr);
    }
  }
  return rdram + (addr & 0x07FFFFFFu);
}

inline uint8_t *getGuestPtr(uint8_t *rdram, uint32_t addr) {
  if (ps2IsScratchpadAddress(addr)) {
    uint8_t *sp = ps2GetScratchpadHostPtr();
    if (sp) {
      return sp + ps2ScratchpadOffset(addr);
    }
  }
  return rdram + (addr & 0x07FFFFFFu);
}

uint32_t readGuest32(const uint8_t *rdram, uint32_t addr) {
  uint32_t val;
  std::memcpy(&val, getGuestPtr(rdram, addr), sizeof(val));
  return val;
}

uint16_t readGuest16(const uint8_t *rdram, uint32_t addr) {
  uint16_t val;
  std::memcpy(&val, getGuestPtr(rdram, addr), sizeof(val));
  return val;
}

void writeGuest32(uint8_t *rdram, uint32_t addr, uint32_t value) {
  std::memcpy(getGuestPtr(rdram, addr), &value, sizeof(value));
}

void writeGuest64(uint8_t *rdram, uint32_t addr, uint64_t value) {
  std::memcpy(getGuestPtr(rdram, addr), &value, sizeof(value));
}

void writeGuest16(uint8_t *rdram, uint32_t addr, uint16_t value) {
  std::memcpy(getGuestPtr(rdram, addr), &value, sizeof(value));
}

void writeGuest8(uint8_t *rdram, uint32_t addr, uint8_t value) {
  *getGuestPtr(rdram, addr) = value;
}

uint8_t readGuest8(const uint8_t *rdram, uint32_t addr) {
  return *getGuestPtr(rdram, addr);
}

inline size_t getGuestMaxRemainingBytes(uint32_t addr) {
  if (ps2IsScratchpadAddress(addr)) {
    const uint32_t spOff = ps2ScratchpadOffset(addr);
    return (spOff < PS2_SCRATCHPAD_SIZE)
               ? static_cast<size_t>(PS2_SCRATCHPAD_SIZE - spOff)
               : 0u;
  }
  const uint32_t phys = addr & 0x07FFFFFFu;
  return (phys < PS2_RAM_SIZE) ? static_cast<size_t>(PS2_RAM_SIZE - phys) : 0u;
}

inline uint8_t *resolveGuestRange(uint8_t *rdram, uint32_t addr, uint32_t size,
                                  bool forWrite, bool *outProtected = nullptr,
                                  bool *outOob = nullptr) {
  if (outProtected) {
    *outProtected = false;
  }
  if (outOob) {
    *outOob = false;
  }
  if (addr == 0u || size == 0u) {
    return nullptr;
  }
  if (ps2IsScratchpadAddress(addr)) {
    const uint32_t spOff = ps2ScratchpadOffset(addr);
    if (size > PS2_SCRATCHPAD_SIZE || spOff + size > PS2_SCRATCHPAD_SIZE) {
      if (outOob) {
        *outOob = true;
      }
      return nullptr;
    }
    uint8_t *sp = ps2GetScratchpadHostPtr();
    if (!sp) {
      if (outOob) {
        *outOob = true;
      }
      return nullptr;
    }
    return sp + spOff;
  }
  const uint32_t seg = addr & 0xF8000000u;
  if (seg != 0x00000000u && seg != 0x20000000u && seg != 0x30000000u &&
      seg != 0x80000000u && seg != 0xA0000000u) {
    if (outOob) {
      *outOob = true;
    }
    return nullptr;
  }
  const uint32_t phys = addr & 0x07FFFFFFu;
  if (size > PS2_RAM_SIZE || phys + size > PS2_RAM_SIZE) {
    if (outOob) {
      *outOob = true;
    }
    return nullptr;
  }
  if (forWrite) {
    // Protect ELF .text (0x00100000..0x004C2480) and .rodata (0x004C2480..0x00510680)
    if (phys < 0x00510680u && (phys + size) > 0x00100000u) {
      if (outProtected) {
        *outProtected = true;
      }
      return nullptr;
    }
  }
  return rdram + phys;
}

inline const uint8_t *resolveConstGuestRange(const uint8_t *rdram,
                                             uint32_t addr, uint32_t size,
                                             bool *outOob = nullptr) {
  return resolveGuestRange(const_cast<uint8_t *>(rdram), addr, size, false,
                           nullptr, outOob);
}

inline bool isValidGuestPtr(uint32_t addr) {
  if (addr == 0u || addr == 0xEEEEEEEEu || addr == 0xCDCDCDCDu ||
      addr == 0xDDDDDDDDu) {
    return false;
  }
  if (ps2IsScratchpadAddress(addr)) {
    return true;
  }
  const uint32_t seg = addr & 0xF8000000u;
  if (seg != 0x00000000u && seg != 0x20000000u && seg != 0x30000000u &&
      seg != 0x80000000u && seg != 0xA0000000u) {
    return false;
  }
  const uint32_t phys = addr & 0x07FFFFFFu;
  return phys >= 0x00010000u;
}

inline bool isValidGuestCodePtr(uint32_t addr) {
  return addr >= 0x00100000u && addr <= 0x00550000u;
}

// Guest RDRAM heap allocator with free list (0x00600000 .. 0x07E00000 = ~120 MB
// free guest RAM)
struct GuestFreeChunk {
  uint32_t addr;
  uint32_t size;
};
static uint32_t s_guestHeapCur = 0x00600000u;
static const uint32_t s_guestHeapEnd = 0x07E00000u;
static std::unordered_map<uint32_t, uint32_t> s_guestAllocSizes;
static std::vector<GuestFreeChunk> s_guestFreeChunks;

inline void setRegU32(R5900Context *ctx, int reg, uint32_t value) {
  SET_GPR_U32(ctx, reg, value);
}

inline void setRegS32(R5900Context *ctx, int reg, int32_t value) {
  SET_GPR_S32(ctx, reg, value);
}

inline void setRegU64(R5900Context *ctx, int reg, uint64_t value) {
  SET_GPR_U64(ctx, reg, value);
}

inline uint64_t readGuest64(const uint8_t *rdram, uint32_t addr) {
  uint64_t val = 0;
  std::memcpy(&val, getGuestPtr(rdram, addr), sizeof(val));
  return val;
}

inline void repairJumpTables(uint8_t *rdram) {
  // Table 1 at 0x004D5520 (6 entries, sub_0020E3E0)
  writeGuest32(rdram, 0x004D5520u, 0x0020E444u);
  writeGuest32(rdram, 0x004D5524u, 0x0020E44Cu);
  writeGuest32(rdram, 0x004D5528u, 0x0020E454u);
  writeGuest32(rdram, 0x004D552Cu, 0x0020E45Cu);
  writeGuest32(rdram, 0x004D5530u, 0x0020E464u);
  writeGuest32(rdram, 0x004D5534u, 0x0020E46Cu);

  // Table 2 at 0x004D5540 (6 entries, sub_0020E980)
  writeGuest32(rdram, 0x004D5540u, 0x0020EA3Cu);
  writeGuest32(rdram, 0x004D5544u, 0x0020EA58u);
  writeGuest32(rdram, 0x004D5548u, 0x0020EA74u);
  writeGuest32(rdram, 0x004D554Cu, 0x0020EA94u);
  writeGuest32(rdram, 0x004D5550u, 0x0020EAA8u);
  writeGuest32(rdram, 0x004D5554u, 0x0020EAC0u);

  // Table 3 at 0x004D5560 (6 entries, sub_00210398 / sub_002104A4)
  writeGuest32(rdram, 0x004D5560u, 0x002104A4u);
  writeGuest32(rdram, 0x004D5564u, 0x002105A8u);
  writeGuest32(rdram, 0x004D5568u, 0x00210630u);
  writeGuest32(rdram, 0x004D556Cu, 0x00210670u);
  writeGuest32(rdram, 0x004D5570u, 0x002106C4u);
  writeGuest32(rdram, 0x004D5574u, 0x00210754u);

  // Float constant at 0x004D5578 (-1.0f)
  writeGuest32(rdram, 0x004D5578u, 0xFF7FFFFFu);

  // Global memory allocator wrappers in .data
  writeGuest32(rdram, 0x0053DA18u, 0x0018CF30u); // AllocateWrapper pointer
  writeGuest32(rdram, 0x0053DA1Cu, 0x0018CF58u); // FreeWrapper pointer
  writeGuest32(rdram, 0x0053DA10u, 0x00146CB8u); // AllocateCallback
  writeGuest32(rdram, 0x0053DA14u, 0x00146CD0u); // FreeCallback

  // Core class vtables in .rodata (0x004CD2A0..0x004CD3FC)
  static const uint32_t s_coreVtables[] = {
      0x00000000, 0x001A23E8,
      0x00000000, 0x00189590, // 0x004CD2A0
      0x00000000, 0x0018F300,
      0x00000000, 0x0018F308, // 0x004CD2B0
      0x00000000, 0x00000000,
      0x00000000, 0x001A2668, // 0x004CD2C0
      0x00000000, 0x0019E188,
      0x00000000, 0x0019E1E8, // 0x004CD2D0
      0x00000000, 0x0019DFB0,
      0x00000000, 0x0019DFC8, // 0x004CD2E0
      0x00000000, 0x0019E0B0,
      0x00000000, 0x0019E6E0, // 0x004CD2F0
      0x00000000, 0x0019E058,
      0x00000000, 0x0019E6B8, // 0x004CD300
      0x00000000, 0x0019E220,
      0x00000000, 0x0019E538, // 0x004CD310
      0x00000000, 0x0019E708,
      0x00000000, 0x0019E608, // 0x004CD320
      0x00000000, 0x0019E110,
      0x00000000, 0x00000000, // 0x004CD330 (0x004CD334 = sub_0019E110)
      0x00000000, 0x0018F2E0,
      0x00000000, 0x0018F310, // 0x004CD340
      0x00000000, 0x001A2748,
      0x00000000, 0x001A2740, // 0x004CD350
      0x00000000, 0x001A2738,
      0x00000000, 0x001A2730, // 0x004CD360
      0x00000000, 0x001A2728,
      0x00000000, 0x001A2720, // 0x004CD370
      0x00000000, 0x001A2718,
      0x00000000, 0x001A2710, // 0x004CD380
      0x00000000, 0x001A2708,
      0x00000000, 0x001A2700, // 0x004CD390
      0x00000000, 0x001A26F8,
      0x00000000, 0x001A26F0, // 0x004CD3A0
      0x00000000, 0x001A26E8,
      0x00000000, 0x0018F2B8, // 0x004CD3B0
      0x00000000, 0x0018F2F8,
      0x00000000, 0x0018F300, // 0x004CD3C0
      0x00000000, 0x0018F308,
      0x00000000, 0x00000000, // 0x004CD3D0
      0x00000000, 0x001A2758,
      0x00000000, 0x001A2750, // 0x004CD3E0
      0x00000000, 0x001A2748,
      0x00000000, 0x001A2740 // 0x004CD3F0
  };
  for (size_t i = 0; i < sizeof(s_coreVtables) / sizeof(s_coreVtables[0]);
       ++i) {
    writeGuest32(rdram, 0x004CD2A0u + static_cast<uint32_t>(i * 4),
                 s_coreVtables[i]);
  }

  // Global String/Symbol table descriptor at 0x0053DA40 (from ELF .data)
  std::memset(rdram + (0x0053DA40u & 0x07FFFFFFu), 0, 0x58);
  writeGuest32(rdram, 0x0053DA98u, 2u);
  writeGuest32(rdram, 0x0053DA9Cu, 256u);
  writeGuest32(rdram, 0x0053DAA0u, 1u);

  // Jump tables at 0x0050C4F0 and 0x0050C510 (sub_00494000 and sub_00494110)
  static const uint32_t s_jumpTable50C4F0[] = {
      0x00494078u, 0x0049407Cu, 0x0049407Cu, 0x00494078u, 0x0049406Cu};
  for (size_t i = 0;
       i < sizeof(s_jumpTable50C4F0) / sizeof(s_jumpTable50C4F0[0]); ++i) {
    writeGuest32(rdram, 0x0050C4F0u + static_cast<uint32_t>(i * 4),
                 s_jumpTable50C4F0[i]);
  }

  static const uint32_t s_jumpTable50C510[] = {
      0x00494158u, 0x0049415Cu, 0x0049415Cu, 0x00494158u, 0x0049414Cu};
  for (size_t i = 0;
       i < sizeof(s_jumpTable50C510) / sizeof(s_jumpTable50C510[0]); ++i) {
    writeGuest32(rdram, 0x0050C510u + static_cast<uint32_t>(i * 4),
                 s_jumpTable50C510[i]);
  }

  static const uint32_t s_jumpTable50CAC0[] = {
      0x0049CDD8u, 0x0049CDECu, 0x0049CE1Cu, 0x0049CE40u, 0x0049CE40u};
  for (size_t i = 0;
       i < sizeof(s_jumpTable50CAC0) / sizeof(s_jumpTable50CAC0[0]); ++i) {
    writeGuest32(rdram, 0x0050CAC0u + static_cast<uint32_t>(i * 4),
                 s_jumpTable50CAC0[i]);
  }
}

// sub_0049A380: EA PS2 BIOS syscall table probe & hookup.
// The original game code registers syscalls 0x83 and 0x5A, then scans
// 0x80000000..0x80080000 to discover the base address of the kernel syscall
// table, storing it at 0x5A7588.
void override_sub_0049A380(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  repairJumpTables(rdram);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-override] sub_0049A380 (SyscallTableSetup) intercepted!\n");
    std::printf(
        "[check-irx] rdram[0x004FA548] = '%.16s' (hex: %02X %02X %02X %02X)\n",
        reinterpret_cast<const char *>(rdram + (0x004FA548u & 0x07FFFFFFu)),
        rdram[(0x004FA548u + 0) & 0x07FFFFFFu],
        rdram[(0x004FA548u + 1) & 0x07FFFFFFu],
        rdram[(0x004FA548u + 2) & 0x07FFFFFFu],
        rdram[(0x004FA548u + 3) & 0x07FFFFFFu]);
    std::fflush(stdout);
  }

  // Register syscall overrides:
  runtime->setEeSyscallOverride(rdram, 0x83u, 0x0049A328u);
  runtime->setEeSyscallOverride(rdram, 0x5Au, 0x0049A2F0u);

  // Write kernel syscall table base to 0x5A7588 (kTableGuestBase = 0x80011F80):
  writeGuest32(rdram, 0x5A7588u, 0x80011F80u);

  // Pre-initialize device driver config (index 1 is DeviceDriver pointer at
  // 0x005396E0)
  static const uint32_t s_defaultDriverConfig[20] = {
      0x00000050, 0x005396E0, 0x00000008, 0x00000080, 0x00000002,
      0x00000400, 0x00000004, 0x00002000, 0x00000000, 0x00000000,
      0x00008000, 0x00000080, 0x00000000, 0x00000000, 0x0050B860,
      0x00000400, 0x00001505, 0x00000000, 0x00000000, 0x00000003};
  for (int i = 0; i < 20; ++i) {
    writeGuest32(rdram, 0x005A6E88u + (i * 4), s_defaultDriverConfig[i]);
  }
  writeGuest32(rdram, 0x0053BF54u, 0x005396E0u);
  writeGuest32(rdram, 0x005396E0u, 0x004C9978u); // DeviceDriver vtable
  writeGuest32(rdram, 0x0053F8E0u, 0x004CFDE0u); // CSIS Memory Allocator vtable

  // Pre-initialize Timer 2 and SIF callback heads and counts to clean zero
  writeGuest32(rdram, 0x005A8530u, 0u);
  writeGuest32(rdram, 0x005A8534u, 0u);
  writeGuest32(rdram, 0x005A8538u, 0u);
  writeGuest32(rdram, 0x005A853Cu, 0u);

  // Pre-initialize VBLANK counters and GS flip flags
  writeGuest32(rdram, 0x0054B8E8u, 0u);
  writeGuest32(rdram, 0x0054B8ECu, 0u);
  writeGuest32(rdram, 0x0054ED90u, 0u);
  writeGuest32(rdram, 0x0054ED94u, 0u);
  writeGuest32(rdram, 0x00552B38u, 0u);

  // Pre-initialize function pointer table at 0x00538710..0x00538740 to zero
  for (uint32_t a = 0x00538710u; a <= 0x00538740u; a += 4u) {
    writeGuest32(rdram, a, 0u);
  }

  // Pre-initialize pool allocation scaling factors (from ELF)
  writeGuest32(rdram, 0x0053FFF4u, 2u);
  writeGuest32(rdram, 0x0053FFF8u, 2u);

  // Pre-initialize SIF RPC channels as bound and ready to avoid polling
  // spin-locks
  writeGuest32(rdram, 0x005CE0C0u, 1u);
  writeGuest32(rdram, 0x005CE0C4u, 1u);
  writeGuest32(rdram, 0x005CE0C8u, 1u);
  writeGuest32(rdram, 0x005CE0CCu, 1u);
  writeGuest32(rdram, 0x005A74DCu, 1u);
  writeGuest32(rdram, 0x00573BE4u, 0u); // Engine quit flag = 0 (keep running)

  // Pre-initialize RegisteredObject and engine linked list heads (from
  // sub_00327350)
  writeGuest32(rdram, 0x00574228u, 0x00574228u);
  writeGuest32(rdram, 0x0057422Cu, 0x00574228u);
  writeGuest32(rdram, 0x00574238u, 0x00574238u);
  writeGuest32(rdram, 0x0057423Cu, 0x00574238u);
  writeGuest32(rdram, 0x00574248u, 0x00574248u);
  writeGuest32(rdram, 0x0057424Cu, 0x00574248u);
  writeGuest32(rdram, 0x00574260u, 0x00574260u);
  writeGuest32(rdram, 0x00574264u, 0x00574260u);
  writeGuest32(rdram, 0x00574270u, 0x00574270u);
  writeGuest32(rdram, 0x00574274u, 0x00574270u);
  writeGuest32(rdram, 0x00574278u, 0x00574278u);
  writeGuest32(rdram, 0x0057427Cu, 0x00574278u);
  writeGuest32(rdram, 0x0058B4F8u, 0x0058B4F8u);
  writeGuest32(rdram, 0x0058B4FCu, 0x0058B4F8u);

  // Timer/Queue manager circular list sentinels (from sub_00223704)
  writeGuest32(rdram, 0x00544D08u, 0x00544D08u);
  writeGuest32(rdram, 0x00544D0Cu, 0x00544D08u);
  writeGuest32(rdram, 0x00544D10u, 0x00544D10u);
  writeGuest32(rdram, 0x00544D14u, 0x00544D10u);
  writeGuest32(rdram, 0x00544D38u, 0x00544D38u);
  writeGuest32(rdram, 0x00544D3Cu, 0x00544D38u);
  writeGuest32(rdram, 0x00544D40u, 0x00544D40u);
  writeGuest32(rdram, 0x00544D44u, 0x00544D40u);
  writeGuest32(rdram, 0x00544D48u, 0x00544D48u);
  writeGuest32(rdram, 0x00544D4Cu, 0x00544D48u);

  // Global task/callback circular list sentinels (from sub_0015C1B8 /
  // sub_0015BF18)
  writeGuest32(rdram, 0x00538728u, 0x00538728u);
  writeGuest32(rdram, 0x0053872Cu, 0x00538728u);

  // Global event / task dispatcher circular list sentinels (from sub_003DF668 /
  // sub_003E0FB4)
  writeGuest32(rdram, 0x0058B470u, 0x0058B470u);
  writeGuest32(rdram, 0x0058B474u, 0x0058B470u);
  writeGuest32(rdram, 0x0058B488u, 0x0058B488u);
  writeGuest32(rdram, 0x0058B48Cu, 0x0058B488u);

  writeGuest32(rdram, 0x00594300u, 0x00594300u);
  writeGuest32(rdram, 0x00594304u, 0x00594300u);
  writeGuest32(rdram, 0x00594308u, 0x00594308u);
  writeGuest32(rdram, 0x0059430Cu, 0x00594308u);
  writeGuest32(rdram, 0x00594310u, 0x00594310u);
  writeGuest32(rdram, 0x00594314u, 0x00594310u);
  writeGuest32(rdram, 0x00594318u, 0x00594318u);
  writeGuest32(rdram, 0x0059431Cu, 0x00594318u);
  writeGuest32(rdram, 0x00594320u, 0x00594318u);

  // Circular list sentinels initialized in sub_00223700 (prevents infinite loop
  // in sub_00510C98)
  writeGuest32(rdram, 0x00544D10u, 0x00544D10u);
  writeGuest32(rdram, 0x00544D14u, 0x00544D10u);
  writeGuest32(rdram, 0x00544D38u, 0x00544D38u);
  writeGuest32(rdram, 0x00544D3Cu, 0x00544D38u);
  writeGuest32(rdram, 0x00544D40u, 0x00544D40u);
  writeGuest32(rdram, 0x00544D44u, 0x00544D40u);
  writeGuest32(rdram, 0x00544D48u, 0x00544D48u);
  writeGuest32(rdram, 0x00544D4Cu, 0x00544D48u);

  std::memset(rdram + (0x005D3A48u & 0x07FFFFFFu), 0, 0x200);

  // Pre-initialize JoyLog flags to disabled and clean channel statuses
  writeGuest32(rdram, 0x005740C0u, 0u);
  writeGuest32(rdram, 0x005740C8u, 0u);
  writeGuest32(rdram, 0x0057416Cu, 0u); // playing = false
  writeGuest32(rdram, 0x00574170u, 0u); // recording = false
  writeGuest32(rdram, 0x00574174u, 0u);
  writeGuest32(rdram, 0x00574178u, 0u);
  writeGuest32(rdram, 0x0057417Cu, 0u);
  writeGuest32(rdram, 0x005747BCu, 0u);
  for (uint32_t ch = 0; ch < 16; ++ch) {
    writeGuest8(rdram, 0x005740D0u + (ch * 12u) + 9u, 0u);
  }

  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[diag-mem-early] 0x4C9160=0x%08X 0x4C917C=0x%08X 0x505BC0=0x%08X "
        "0x505E4C=0x%08X\n",
        readGuest32(rdram, 0x004C9160u), readGuest32(rdram, 0x004C917Cu),
        readGuest32(rdram, 0x00505BC0u), readGuest32(rdram, 0x00505E4Cu));
    std::printf(
        "[diag-jump-table] 0x004D5540: 0x%08X 0x%08X 0x%08X 0x%08X\n",
        readGuest32(rdram, 0x004D5540u), readGuest32(rdram, 0x004D5544u),
        readGuest32(rdram, 0x004D5548u), readGuest32(rdram, 0x004D554Cu));
    std::fflush(stdout);
  }

  // Return to caller (jr $ra)
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0049B8E0: SIF DMA callback dispatcher (sif_intr_handler)
void override_sub_0049B8E0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t mode = getRegU32(ctx, 4); // $a0
  const uint32_t arg = getRegU32(ctx, 5);  // $a1
  const uint32_t ra = getRegU32(ctx, 31);

  uint32_t ptr = 0;
  uint32_t count = 0;
  if (mode != 0u) {
    ptr = 0x005D3A48u;
    count = 32u;
  } else {
    ptr = readGuest32(rdram, 0x005A8538u);
    count = readGuest32(rdram, 0x005A853Cu);
  }

  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_0049B8E0 (SIF dispatcher, mode=%u, "
                "arg=0x%08X, ptr=0x%08X, count=%u, ra=0x%08X)\n",
                mode, arg, ptr, count, ra);
    std::fflush(stdout);
  }

  if (isValidGuestPtr(ptr) && count > 0u && count <= 64u) {
    for (uint32_t i = 0; i < count; ++i) {
      const uint32_t entry = ptr + i * 16u;
      const uint32_t func = readGuest32(rdram, entry);
      if (func != 0u && isValidGuestPtr(func)) {
        const uint32_t funcArg = readGuest32(rdram, entry + 4u);
        const uint32_t funcGp = readGuest32(rdram, entry + 8u);
        if (funcGp != 0u && isValidGuestPtr(funcGp)) {
          SET_GPR_U32(ctx, 28, funcGp);
        }
        SET_GPR_U32(ctx, 4, mode);
        SET_GPR_U32(ctx, 5, funcArg);
        SET_GPR_U32(ctx, 6, func);
        SET_GPR_U32(ctx, 31, 0x0049B958u);
        ctx->pc = func;
        runtime->dispatchGuestBranch(rdram, ctx, func, 0x0049B950u, 0x0049B958u,
                                     PS2Runtime::GuestBranchKind::IndirectCall,
                                     "JALR");
      }
    }
  }

  setRegU32(ctx, 31, ra);
  ctx->pc = ra;
}

// 0x004BE960: Global constructor helper - registers module at 0x5ABED4 with
// node 0x5D6450
void override_sub_004BE960(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_004BE960 (GlobalCtorHelper) called\n");
  }

  const uint32_t a0 = 0x005ABED4u;
  const uint32_t a1 = 0x005D6450u;
  const uint32_t v0 = readGuest32(rdram, 0x005D5F48u);

  writeGuest32(rdram, a1 + 12u, a0);
  writeGuest32(rdram, a1 + 20u, v0);
  writeGuest32(rdram, 0x005D5F48u, a1);
  writeGuest32(rdram, a1 + 8u, a0);
  writeGuest32(rdram, a1 + 4u, 0u);
  writeGuest32(rdram, a1 + 0u, 0u);
  writeGuest32(rdram, a1 + 16u, 0u);

  // Return to caller via $ra
  ctx->pc = getRegU32(ctx, 31);
}

// 0x004BE978: Global destructor counterpart
void override_sub_004BE978(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_004BE978 (GlobalDtorHelper) called\n");
  }

  ctx->r[4].m128i_i32[0] = static_cast<int32_t>(0x005ABED4u);
  ctx->r[2].m128i_i32[0] = static_cast<int32_t>(0x005D0000u);
  tailCallGuest(rdram, ctx, runtime, 0x004BE044u);
}

// 0x003CF0E8: Entry prelude for sub_003CF0FC (global ctor [0], missing prelude
// instructions in funcmap)
void override_sub_003CF0E8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-override] sub_003CF0E8 (GlobalCtor[0] prelude) called\n");
  }
  // 0x3CF0E8: lui $at, 0x0080; mtc1 $at, $f0
  const uint32_t f0_bits = 0x00800000u;
  std::memcpy(&ctx->f[0], &f0_bits, sizeof(float));

  // 0x3CF0F0: lui $v0, 0x005B
  SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)0x5B << 16));

  // 0x3CF0F4: lui $at, 0x7E80; mtc1 $at, $f1
  const uint32_t f1_bits = 0x7E800000u;
  std::memcpy(&ctx->f[1], &f1_bits, sizeof(float));

  tailCallGuest(rdram, ctx, runtime, 0x003CF0FCu);
}

// 0x003E0FB0: Entry prelude for sub_003E0FB4 (global ctor [1], missing prelude
// instruction `lui $t2, 0x59` in funcmap)
void override_sub_003E0FB0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-override] sub_003E0FB0 (GlobalCtor[1] prelude) called\n");
  }
  // 0x3E0FB0: lui $t2, 0x59
  SET_GPR_S32(ctx, 10, (int32_t)((uint32_t)0x59 << 16));

  tailCallGuest(rdram, ctx, runtime, 0x003E0FB4u);
}

// Global constructor helper overrides for translation units whose entry points
// precede addiu $sp or are small leaf static initializers:
void override_ctor_0x0038FF38(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  (void)runtime;
  writeGuest32(rdram, 0x005B3008u, 0x00800000u);
  writeGuest32(rdram, 0x005B3004u, 0x7E800000u);
  ctx->pc = getRegU32(ctx, 31);
}

void override_ctor_0x0038F818(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  SET_GPR_S32(ctx, 6, (int32_t)((uint32_t)0x58 << 16));
  tailCallGuest(rdram, ctx, runtime, 0x0038F81Cu);
}

void override_ctor_0x0037CEF0(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  const uint32_t f1 = 0x00800000u;
  std::memcpy(&ctx->f[1], &f1, sizeof(float));
  tailCallGuest(rdram, ctx, runtime, 0x0037CEF8u);
}

void override_ctor_0x00328738(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  (void)runtime;
  writeGuest32(rdram, 0x005B0D54u, 0x00800000u);
  writeGuest32(rdram, 0x005B0D50u, 0x7E800000u);
  ctx->pc = getRegU32(ctx, 31);
}

void override_ctor_0x00328708(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  (void)runtime;
  writeGuest32(rdram, 0x005B0D4Cu, 0x00800000u);
  writeGuest32(rdram, 0x005B0D48u, 0x7E800000u);
  ctx->pc = getRegU32(ctx, 31);
}

void override_ctor_0x00327348(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  const uint32_t f0 = 0x00800000u;
  std::memcpy(&ctx->f[0], &f0, sizeof(float));
  tailCallGuest(rdram, ctx, runtime, 0x00327350u);
}

void override_ctor_0x00309C20(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  const uint32_t f1 = 0x00800000u;
  std::memcpy(&ctx->f[1], &f1, sizeof(float));
  tailCallGuest(rdram, ctx, runtime, 0x00309C28u);
}

void override_ctor_0x002E7550(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  (void)runtime;
  writeGuest32(rdram, 0x005BE010u, 0x00800000u);
  writeGuest32(rdram, 0x005BE00Cu, 0x7E800000u);
  ctx->pc = getRegU32(ctx, 31);
}

void override_ctor_0x002A9D68(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  (void)runtime;
  writeGuest32(rdram, 0x005BDD84u, 0x00800000u);
  writeGuest32(rdram, 0x005BDD80u, 0x7E800000u);
  ctx->pc = getRegU32(ctx, 31);
}

void override_ctor_0x002A0E50(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)0x5B << 16));
  tailCallGuest(rdram, ctx, runtime, 0x002A0E54u);
}

void override_ctor_0x0028B3F8(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  const uint32_t f0 = 0x00800000u;
  std::memcpy(&ctx->f[0], &f0, sizeof(float));
  tailCallGuest(rdram, ctx, runtime, 0x0028B400u);
}

void override_ctor_0x0024E0E0(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  const uint32_t f0 = 0x00800000u;
  const uint32_t f1 = 0x7E800000u;
  std::memcpy(&ctx->f[0], &f0, sizeof(float));
  std::memcpy(&ctx->f[1], &f1, sizeof(float));
  SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)0x5B << 16));
  SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)0x5B << 16));
  tailCallGuest(rdram, ctx, runtime, 0x0024E0F8u);
}

void override_ctor_0x00223700(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  SET_GPR_S32(ctx, 6, (int32_t)((uint32_t)0x54 << 16));
  tailCallGuest(rdram, ctx, runtime, 0x00223704u);
}

void override_ctor_0x001ED8B8(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)0x54 << 16));
  tailCallGuest(rdram, ctx, runtime, 0x001ED8BCu);
}

void override_ctor_0x001C2080(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  const uint32_t f1 = 0x00800000u;
  std::memcpy(&ctx->f[1], &f1, sizeof(float));
  writeGuest32(rdram, 0x0053F8E0u, 0x004CFDE0u);
  tailCallGuest(rdram, ctx, runtime, 0x001C2088u);
}

void override_ctor_0x00188E98(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  (void)runtime;
  writeGuest32(rdram, 0x005BC6E8u, 0x005AC6E8u);
  writeGuest32(rdram, 0x005BC6F4u, 0x00800000u);
  writeGuest32(rdram, 0x005BC6F0u, 0x7E800000u);
  writeGuest32(rdram, 0x005AC6ECu, 0x005AC6E8u);
  ctx->pc = getRegU32(ctx, 31);
}

void override_ctor_0x00182D48(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  (void)runtime;
  writeGuest32(rdram, 0x005BC6E0u, 0x00800000u);
  writeGuest32(rdram, 0x005BC6DCu, 0x7E800000u);
  ctx->pc = getRegU32(ctx, 31);
}

void override_ctor_0x0017F828(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  const uint32_t f0 = 0x7E800000u;
  const uint32_t f1 = 0x00800000u;
  std::memcpy(&ctx->f[0], &f0, sizeof(float));
  std::memcpy(&ctx->f[1], &f1, sizeof(float));
  SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)0x5B << 16));
  tailCallGuest(rdram, ctx, runtime, 0x0017F83Cu);
}

void override_ctor_0x00164BB8(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  const uint32_t f1 = 0x7E800000u;
  std::memcpy(&ctx->f[1], &f1, sizeof(float));
  SET_GPR_S32(ctx, 8, (int32_t)((uint32_t)0x54 << 16));
  tailCallGuest(rdram, ctx, runtime, 0x00164BC4u);
}

void override_ctor_0x00158600(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  const uint32_t f1 = 0x00800000u;
  std::memcpy(&ctx->f[1], &f1, sizeof(float));
  tailCallGuest(rdram, ctx, runtime, 0x00158608u);
}

void override_ctor_0x0014F320(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  SET_GPR_S32(ctx, 6, (int32_t)((uint32_t)0x53 << 16));
  tailCallGuest(rdram, ctx, runtime, 0x0014F324u);
}

// 0x0013E8A0: Leaf helper (returns 10)
void override_sub_0013E8A0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  setReturnU32(ctx, 10u);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0013E8A8: Leaf helper (returns 0)
void override_sub_0013E8A8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  setReturnU32(ctx, 0u);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0013E8B0: Inline virtual method: return (void*)((uintptr_t)this + 0x10)
void override_sub_0013E8B0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t a0 = getRegU32(ctx, 4);
  setReturnU32(ctx, a0 + 0x10u);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0013E8B8: Leaf helper (returns 0x7FFFFFFF)
void override_sub_0013E8B8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  setReturnU32(ctx, 0x7FFFFFFFu);
  ctx->pc = getRegU32(ctx, 31);
}

// Container inline growth & noop helper overrides (instantiations in
// 0x0034A1A0..0x0034A230)
void override_container_noop(uint8_t *rdram, R5900Context *ctx,
                             PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  ctx->pc = getRegU32(ctx, 31);
}

void override_container_grow(uint8_t *rdram, R5900Context *ctx,
                             PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  uint32_t oldCap = 0;
  if (isValidGuestPtr(a0 + 4u)) {
    oldCap = readGuest32(rdram, a0 + 4u);
  }
  uint32_t newCap = oldCap + (oldCap + 1u) / 2u;
  if (newCap < a1)
    newCap = a1;
  setReturnU32(ctx, newCap);
  ctx->pc = getRegU32(ctx, 31);
}

// Hardware CDVD overrides (prevents hang in sceCdInit / sceSifBindRpc retry
// loop)
void override_sceCdInit(uint8_t *rdram, R5900Context *ctx,
                        PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t mode = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sceCdInit(mode=%u) intercepted -> returning "
                "1 (success)\n",
                mode);
    std::fflush(stdout);
  }
  setReturnS32(ctx, 1);
  ctx->pc = ra;
}

void override_sceCdGetDiskType(uint8_t *rdram, R5900Context *ctx,
                               PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sceCdGetDiskType() intercepted -> returning "
                "SCECdPS2DVD (0x14)\n");
    std::fflush(stdout);
  }
  setReturnS32(ctx, 0x14); // 0x14 = SCECdPS2DVD (PS2 DVD-ROM)
  ctx->pc = ra;
}

void override_sceCdDiskReady(uint8_t *rdram, R5900Context *ctx,
                             PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t mode = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sceCdDiskReady(mode=%u) intercepted -> "
                "returning SCECdComplete (2)\n",
                mode);
    std::fflush(stdout);
  }
  setReturnS32(ctx, 2); // 2 = SCECdComplete
  ctx->pc = ra;
}

void override_sceCdStatus(uint8_t *rdram, R5900Context *ctx,
                          PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  setReturnS32(ctx, 2); // 2 = normal status (spin/pause)
  ctx->pc = getRegU32(ctx, 31);
}

void override_sceCdGetError(uint8_t *rdram, R5900Context *ctx,
                            PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  setReturnS32(ctx, 0); // 0 = SCECdErNO (no error)
  ctx->pc = getRegU32(ctx, 31);
}

void override_sceCdSync(uint8_t *rdram, R5900Context *ctx,
                        PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  setReturnS32(ctx, 0); // 0 = SCECdComplete
  ctx->pc = getRegU32(ctx, 31);
}

void override_sceCdSuccess(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  setReturnS32(ctx, 1);
  ctx->pc = getRegU32(ctx, 31);
}

void override_sceCdRead(uint8_t *rdram, R5900Context *ctx,
                        PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t lbn = getRegU32(ctx, 4);
  const uint32_t sectors = getRegU32(ctx, 5);
  const uint32_t buf = getRegU32(ctx, 6);
  ps2_stubs::sceCdRead(rdram, ctx, runtime);
  if (std::getenv("NFSMW_DIAG")) {
    static uint32_t s_logCount = 0;
    if (s_logCount < 64u) {
      ++s_logCount;
      std::printf(
          "[nfsmw-vfs] sceCdRead(lbn=%u, sectors=%u, buf=0x%08X) -> %d\n", lbn,
          sectors, buf, static_cast<int32_t>(getRegU32(ctx, 2)));
      std::fflush(stdout);
    }
  }
  ctx->pc = ra;
}

// Sony SLES_538.57 uses 12-byte sceCdRChain entries {u32 lbn, u32 sectors, u32
// buf}, terminated by lbn == 0xFFFFFFFF or sectors == 0 (PS2Recomp's default
// stub steps by 16 bytes).
void override_sceCdReadChain(uint8_t *rdram, R5900Context *ctx,
                             PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t chainAddr = getRegU32(ctx, 4);
  const uint32_t modeAddr = getRegU32(ctx, 5);
  if (!chainAddr || !isValidGuestPtr(chainAddr)) {
    setReturnS32(ctx, 0);
    ctx->pc = ra;
    return;
  }
  const uint32_t savedA0 = getRegU32(ctx, 4);
  const uint32_t savedA1 = getRegU32(ctx, 5);
  const uint32_t savedA2 = getRegU32(ctx, 6);
  const uint32_t savedA3 = getRegU32(ctx, 7);
  const bool diag = std::getenv("NFSMW_DIAG") != nullptr;
  static uint32_t s_chainLogCount = 0;

  int32_t ok = 1;
  for (uint32_t i = 0; i < 65u; ++i) {
    const uint32_t entryAddr = chainAddr + i * 12u;
    const uint32_t lbn = readGuest32(rdram, entryAddr);
    const uint32_t sectors = readGuest32(rdram, entryAddr + 4u);
    const uint32_t buf = readGuest32(rdram, entryAddr + 8u);
    if (lbn == 0xFFFFFFFFu || sectors == 0u) {
      break;
    }
    SET_GPR_U32(ctx, 4, lbn);
    SET_GPR_U32(ctx, 5, sectors);
    SET_GPR_U32(ctx, 6, buf);
    SET_GPR_U32(ctx, 7, modeAddr);
    ps2_stubs::sceCdRead(rdram, ctx, runtime);
    const int32_t res = static_cast<int32_t>(getRegU32(ctx, 2));
    if (diag && s_chainLogCount < 64u) {
      ++s_chainLogCount;
      std::printf("[nfsmw-vfs] sceCdReadChain[%u](lbn=%u, sectors=%u, "
                  "buf=0x%08X) -> %d\n",
                  i, lbn, sectors, buf, res);
      std::fflush(stdout);
    }
    if (res == 0) {
      ok = 0;
      break;
    }
  }
  SET_GPR_U32(ctx, 4, savedA0);
  SET_GPR_U32(ctx, 5, savedA1);
  SET_GPR_U32(ctx, 6, savedA2);
  SET_GPR_U32(ctx, 7, savedA3);
  setReturnS32(ctx, ok);
  ctx->pc = ra;
}

void override_sceCdSearchFile(uint8_t *rdram, R5900Context *ctx,
                              PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t pathPtr = getRegU32(ctx, 5);
  ps2_stubs::sceCdSearchFile(rdram, ctx, runtime);
  if (std::getenv("NFSMW_DIAG")) {
    char nameBuf[128] = {};
    if (isValidGuestPtr(pathPtr)) {
      for (size_t i = 0; i < sizeof(nameBuf) - 1; ++i) {
        const char ch = static_cast<char>(
            rdram[(pathPtr + static_cast<uint32_t>(i)) & PS2_RAM_MASK]);
        nameBuf[i] = ch;
        if (!ch)
          break;
      }
    }
    std::printf("[nfsmw-vfs] sceCdSearchFile(\"%s\") -> %d\n", nameBuf,
                static_cast<int32_t>(getRegU32(ctx, 2)));
    std::fflush(stdout);
  }
  ctx->pc = ra;
}

void override_sceOpen(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t pathPtr = getRegU32(ctx, 4);
  const int32_t flags = static_cast<int32_t>(getRegU32(ctx, 5));
  ps2_stubs::sceOpen(rdram, ctx, runtime);
  if (std::getenv("NFSMW_DIAG")) {
    static uint32_t s_openLogCount = 0;
    if (s_openLogCount < 128u) {
      ++s_openLogCount;
      char nameBuf[160] = {};
      if (isValidGuestPtr(pathPtr)) {
        for (size_t i = 0; i < sizeof(nameBuf) - 1; ++i) {
          const char ch = static_cast<char>(
              rdram[(pathPtr + static_cast<uint32_t>(i)) & PS2_RAM_MASK]);
          nameBuf[i] = ch;
          if (!ch)
            break;
        }
      }
      std::printf("[nfsmw-vfs] sceOpen(\"%s\", 0x%X) -> fd=%d\n", nameBuf,
                  static_cast<uint32_t>(flags),
                  static_cast<int32_t>(getRegU32(ctx, 2)));
      std::fflush(stdout);
    }
  }
  ctx->pc = ra;
}

void override_sceClose(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  ps2_stubs::sceClose(rdram, ctx, runtime);
  ctx->pc = ra;
}

void override_sceLseek(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  ps2_stubs::sceLseek(rdram, ctx, runtime);
  ctx->pc = ra;
}

void override_sceRead(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  const int32_t fd = static_cast<int32_t>(getRegU32(ctx, 4));
  const uint32_t buf = getRegU32(ctx, 5);
  const int32_t size = static_cast<int32_t>(getRegU32(ctx, 6));
  ps2_stubs::sceRead(rdram, ctx, runtime);
  if (std::getenv("NFSMW_DIAG")) {
    static uint32_t s_readLogCount = 0;
    if (s_readLogCount < 64u) {
      ++s_readLogCount;
      std::printf("[nfsmw-vfs] sceRead(fd=%d, buf=0x%08X, size=%d) -> %d\n", fd,
                  buf, size, static_cast<int32_t>(getRegU32(ctx, 2)));
      std::fflush(stdout);
    }
  }
  ctx->pc = ra;
}

void override_sceWrite(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  ps2_stubs::sceWrite(rdram, ctx, runtime);
  ctx->pc = ra;
}

// 0x004A5720: padGetInfo(int port, int slot)
void override_padGetInfo(uint8_t *rdram, R5900Context *ctx,
                         PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t port = GPR_U32(ctx, 4);    // a0
  const uint32_t infoBuf = GPR_U32(ctx, 5); // a1
  const uint32_t ra = getRegU32(ctx, 31);
  if (port >= 2) {
    // Sony libpad PAD_ERR_INVALID_PORT (-2147483644 / 0x80000004)
    // Critical: terminates port scanning loop in sub_00388B50
    setReturnS32(ctx, (int32_t)0x80000004u);
    ctx->pc = ra;
    return;
  }
  if (isValidGuestPtr(infoBuf)) {
    writeGuest32(rdram, infoBuf + 0, 0x4u); // digital pad type
    writeGuest32(rdram, infoBuf + 4, 0u);
  }
  setReturnS32(ctx, 0);
  ctx->pc = ra;
}

// 0x004A5808: padGetState(int port, int slot)
void override_padGetState(uint8_t *rdram, R5900Context *ctx,
                          PS2Runtime *runtime) {
  (void)runtime;
  (void)rdram;
  const uint32_t port = GPR_U32(ctx, 4); // a0
  const uint32_t slot = GPR_U32(ctx, 5); // a1
  const uint32_t ra = getRegU32(ctx, 31);
  (void)slot;
  if (port >= 2) {
    setReturnS32(ctx, (int32_t)0x80000004u);
    ctx->pc = ra;
    return;
  }
  // PAD_STATE_DISCONN = 0
  setReturnS32(ctx, 0);
  ctx->pc = ra;
}

// 0x004A5A20: padRead(int port, int slot, unsigned char *rdata)
void override_padRead(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)runtime;
  (void)rdram;
  const uint32_t ra = getRegU32(ctx, 31);
  setReturnS32(ctx, 0);
  ctx->pc = ra;
}

// 0x00491600 / 0x00491604: Fast native memset implementation
void override_memset(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)runtime;
#ifdef _WIN32
  s_lastContext = ctx;
#endif
  const uint32_t ptr = getRegU32(ctx, 4);
  const uint32_t val = getRegU32(ctx, 5);
  const uint32_t size = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  if ((val & 0xFFu) == 0xEEu) {
    std::printf(
        "[MEMSET-0xEE] memset(ptr=0x%08X, val=0xEE, size=0x%08X, ra=0x%08X)\n",
        ptr, size, ra);
    std::fflush(stdout);
  }
  if (ptr != 0u && size > 0u && size <= 0x08000000u) {
    bool isProtected = false;
    bool isOob = false;
    uint8_t *dstHost =
        resolveGuestRange(rdram, ptr, size, true, &isProtected, &isOob);
    if (dstHost) {
      std::memset(dstHost, static_cast<int>(val & 0xFFu), size);
    } else if (isProtected) {
      std::printf("[CRITICAL-MEMSET-RODATA] Overwrite attempt on protected code/rodata! "
                  "ptr=0x%08X size=0x%08X val=0x%02X ra=0x%08X\n",
                  ptr, size, val & 0xFFu, ra);
      std::fflush(stdout);
    } else if (isOob) {
      std::printf("[CRITICAL-MEMSET-OOB] OOB memset prevented! ptr=0x%08X "
                  "size=0x%08X ra=0x%08X\n",
                  ptr, size, ra);
      std::fflush(stdout);
    }
  }
  setReturnU32(ctx, ptr);
  ctx->pc = ra;
}

// 0x004915E0: Fast native bzero implementation
void override_bzero(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)runtime;
#ifdef _WIN32
  s_lastContext = ctx;
#endif
  const uint32_t ptr = getRegU32(ctx, 4);
  const uint32_t size = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  if (ptr != 0u && size > 0u && size <= 0x08000000u) {
    bool isProtected = false;
    bool isOob = false;
    uint8_t *dstHost =
        resolveGuestRange(rdram, ptr, size, true, &isProtected, &isOob);
    if (dstHost) {
      std::memset(dstHost, 0, size);
    } else if (isProtected) {
      std::printf("[CRITICAL-BZERO-RODATA] Overwrite attempt on protected code/rodata! "
                  "ptr=0x%08X size=0x%08X ra=0x%08X\n",
                  ptr, size, ra);
      std::fflush(stdout);
    } else if (isOob) {
      std::printf("[CRITICAL-BZERO-OOB] OOB bzero prevented! ptr=0x%08X "
                  "size=0x%08X ra=0x%08X\n",
                  ptr, size, ra);
      std::fflush(stdout);
    }
  }
  setReturnU32(ctx, ptr);
  ctx->pc = ra;
}

// 0x004912B0: Fast native memcpy implementation
void override_memcpy(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)runtime;
#ifdef _WIN32
  s_lastContext = ctx;
#endif
  const uint32_t dst = getRegU32(ctx, 4);
  const uint32_t src = getRegU32(ctx, 5);
  const uint32_t size = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);

  if (std::getenv("NFSMW_DIAG")) {
    if (size > 10000000u || dst == 0u || src == 0u || ra == 0x0048EF50u) {
      std::printf(
          "[memcpy-diag] dst=0x%08X src=0x%08X size=0x%08X (%u) ra=0x%08X\n",
          dst, src, size, size, ra);
      std::fflush(stdout);
    }
  }

  if (dst != 0u && src != 0u && size > 0u && size <= 0x08000000u) {
    bool dstProtected = false;
    bool dstOob = false;
    bool srcOob = false;
    uint8_t *dstHost =
        resolveGuestRange(rdram, dst, size, true, &dstProtected, &dstOob);
    const uint8_t *srcHost = resolveConstGuestRange(rdram, src, size, &srcOob);
    if (dstHost && srcHost) {
      std::memmove(dstHost, srcHost, size);
    } else if (dstProtected) {
      std::printf("[CRITICAL-MEMCPY-RODATA] Overwrite attempt on protected code/rodata! "
                  "dst=0x%08X src=0x%08X size=0x%08X ra=0x%08X\n",
                  dst, src, size, ra);
      std::fflush(stdout);
    } else if (dstOob || srcOob) {
      std::printf("[CRITICAL-MEMCPY-OOB] OOB copy prevented! dst=0x%08X "
                  "src=0x%08X size=0x%08X ra=0x%08X\n",
                  dst, src, size, ra);
      std::fflush(stdout);
    }
  }
  setReturnU32(ctx, dst);
  ctx->pc = ra;
}

// 0x004A6C24: Fast native strcpy(char *dst, const char *src)
void override_strcpy(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t dst = getRegU32(ctx, 4);
  const uint32_t src = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  if (isValidGuestPtr(dst) && isValidGuestPtr(src)) {
    const char *s = reinterpret_cast<const char *>(getGuestPtr(rdram, src));
    char *d = reinterpret_cast<char *>(getGuestPtr(rdram, dst));
    const size_t maxSrc = getGuestMaxRemainingBytes(src);
    const size_t maxDst = getGuestMaxRemainingBytes(dst);
    const size_t limit = std::min<size_t>(4096u, std::min(maxSrc, maxDst));
    size_t i = 0;
    while (i + 1u < limit && s[i] != '\0') {
      d[i] = s[i];
      i++;
    }
    if (limit > 0u) {
      d[i] = '\0';
    }
  }
  setReturnU32(ctx, dst);
  ctx->pc = ra;
}

// 0x004A6808: Fast native strcat(char *dst, const char *src)
void override_strcat(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t dst = getRegU32(ctx, 4);
  const uint32_t src = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  if (isValidGuestPtr(dst) && isValidGuestPtr(src)) {
    char *d = reinterpret_cast<char *>(getGuestPtr(rdram, dst));
    const char *s = reinterpret_cast<const char *>(getGuestPtr(rdram, src));
    const size_t maxDst = getGuestMaxRemainingBytes(dst);
    const size_t maxSrc = getGuestMaxRemainingBytes(src);
    size_t dlen = 0;
    while (dlen < std::min<size_t>(4096u, maxDst) && d[dlen] != '\0') {
      dlen++;
    }
    size_t i = 0;
    while ((dlen + i + 1u) < std::min<size_t>(4096u, maxDst) && i < maxSrc &&
           s[i] != '\0') {
      d[dlen + i] = s[i];
      i++;
    }
    if (dlen + i < maxDst) {
      d[dlen + i] = '\0';
    }
  }
  setReturnU32(ctx, dst);
  ctx->pc = ra;
}

// 0x004A6AD8: Fast native strcmp(const char *s1, const char *s2)
void override_strcmp(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t s1Addr = getRegU32(ctx, 4);
  const uint32_t s2Addr = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  int32_t res = 0;
  if (isValidGuestPtr(s1Addr) && isValidGuestPtr(s2Addr)) {
    const unsigned char *s1 =
        reinterpret_cast<const unsigned char *>(getGuestPtr(rdram, s1Addr));
    const unsigned char *s2 =
        reinterpret_cast<const unsigned char *>(getGuestPtr(rdram, s2Addr));
    const size_t limit = std::min<size_t>(
        65536u, std::min(getGuestMaxRemainingBytes(s1Addr),
                         getGuestMaxRemainingBytes(s2Addr)));
    size_t i = 0;
    while (i + 1u < limit && s1[i] == s2[i]) {
      if (s1[i] == '\0')
        break;
      i++;
    }
    if (limit > 0u) {
      res = static_cast<int32_t>(s1[i]) - static_cast<int32_t>(s2[i]);
    }
  }
  setReturnS32(ctx, res);
  ctx->pc = ra;
}

// 0x004A73C8: Fast native strlen(const char *src)
void override_strlen(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t src = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  uint32_t len = 0;
  if (isValidGuestPtr(src)) {
    const char *s = reinterpret_cast<const char *>(getGuestPtr(rdram, src));
    const size_t maxLen = std::min<size_t>(0x01000000u, getGuestMaxRemainingBytes(src));
    while (len < maxLen && s[len] != '\0') {
      len++;
    }
  }
  setReturnU32(ctx, len);
  ctx->pc = ra;
}

// 0x004A6938: Fast native strchr(const char *s, int c)
void override_strchr(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t sAddr = getRegU32(ctx, 4);
  const uint32_t c = getRegU32(ctx, 5) & 0xFFu;
  const uint32_t ra = getRegU32(ctx, 31);
  uint32_t ret = 0u;
  if (isValidGuestPtr(sAddr)) {
    const char *s = reinterpret_cast<const char *>(getGuestPtr(rdram, sAddr));
    const size_t maxLen = getGuestMaxRemainingBytes(sAddr);
    for (size_t i = 0; i < maxLen; ++i) {
      const unsigned char ch = static_cast<unsigned char>(s[i]);
      if (ch == static_cast<unsigned char>(c)) {
        ret = static_cast<uint32_t>(sAddr + static_cast<uint32_t>(i));
        break;
      }
      if (ch == '\0') {
        break;
      }
    }
  }
  setReturnU32(ctx, ret);
  ctx->pc = ra;
}

// 0x00161890: Leaf comparator callback used by EA engine sort routines
// (sub_0015C2E0)
void override_sub_00161890(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  if (a0 == 0u || a1 == 0u) {
    setReturnU32(ctx, 0u);
    ctx->pc = getRegU32(ctx, 31);
    return;
  }
  const uint16_t v1 = readGuest16(rdram, a1 + 10u);
  const uint16_t a2 = readGuest16(rdram, a0 + 10u);
  const uint32_t diff1 = a1 - v1;
  const uint32_t diff0 = a0 - a2;
  uint32_t res = (diff1 < diff0) ? 1u : 0u;
  res ^= 1u;

  static uint32_t callCount = 0;
  if (callCount < 20 || (callCount % 500 == 0)) {
    std::printf("[sort-cmp] #%u a0=0x%08X (a2=0x%04X, diff0=0x%08X) a1=0x%08X "
                "(v1=0x%04X, diff1=0x%08X) -> res=%u\n",
                callCount, a0, a2, diff0, a1, v1, diff1, res);
    std::fflush(stdout);
  }
  callCount++;

  setReturnU32(ctx, res);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x001618B0: Leaf stub returning 1
void override_sub_001618B0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  setReturnU32(ctx, 1u);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0015C2E0: Robust native doubly-linked list sort (handles
// empty/NULL-terminated lists safely)
void override_sub_0015C2E0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t head = getRegU32(ctx, 4);    // $a0
  const uint32_t cmpFunc = getRegU32(ctx, 5); // $a1
  const uint32_t ra = getRegU32(ctx, 31);     // $ra

  if (!isValidGuestPtr(head)) {
    if (std::getenv("NFSMW_DIAG")) {
      std::printf("[nfsmw-override] sub_0015C2E0: invalid head ptr 0x%08X "
                  "(bypassing sort)\n",
                  head);
      std::fflush(stdout);
    }
    ctx->pc = ra;
    return;
  }

  const uint32_t first = readGuest32(rdram, head);

  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_0015C2E0 (ListSort) called: head=0x%08X, "
                "first=0x%08X, cmp=0x%08X\n",
                head, first, cmpFunc);
    std::fflush(stdout);
  }

  // Empty list or invalid node: nothing to sort
  if (!isValidGuestPtr(first) || first == head) {
    ctx->pc = ra;
    return;
  }

  // Single element list or invalid second node: already sorted
  const uint32_t second = readGuest32(rdram, first);
  if (!isValidGuestPtr(second) || second == head) {
    ctx->pc = ra;
    return;
  }

  // Sort elements safely
  uint32_t s3 = 0;
  uint32_t s1 = first;
  uint32_t s0 = second;
  uint32_t iterations = 0;

  while (isValidGuestPtr(s1) && s1 != head && isValidGuestPtr(s0) &&
         s0 != head && iterations < 1000u) {
    iterations++;
    setRegU32(ctx, 4, s1);
    setRegU32(ctx, 5, s0);
    setRegU32(ctx, 31, 0x15C32Cu);
    ctx->pc = cmpFunc;
    runtime->dispatchGuestBranch(rdram, ctx, cmpFunc, 0x15C324u, 0x15C32Cu,
                                 PS2Runtime::GuestBranchKind::IndirectCall,
                                 "JALR");
    const uint32_t res = getRegU32(ctx, 2);

    if (res != 0u) {
      s1 = s0;
      s0 = readGuest32(rdram, s0);
    } else {
      uint32_t v0 = readGuest32(rdram, s0);
      uint32_t v1 = readGuest32(rdram, s0 + 4u);
      if (v1 != 0u)
        writeGuest32(rdram, v1, v0);
      if (v0 != 0u)
        writeGuest32(rdram, v0 + 4u, v1);

      uint32_t a0 = readGuest32(rdram, s1 + 4u);
      if (a0 != 0u)
        writeGuest32(rdram, a0, s0);
      writeGuest32(rdram, s1 + 4u, s0);
      writeGuest32(rdram, s0 + 4u, a0);
      writeGuest32(rdram, s0, s1);

      s3++;
      s0 = readGuest32(rdram, s1);
    }
  }

  if (s3 != 0u) {
    setRegU32(ctx, 4, head);
    setRegU32(ctx, 5, cmpFunc);
    setRegU32(ctx, 31, 0x15C378u);
    ctx->pc = 0x15C398u;
    runtime->dispatchGuestBranch(rdram, ctx, 0x15C398u, 0x15C370u, 0x15C378u,
                                 PS2Runtime::GuestBranchKind::DirectCall,
                                 "JAL");
  }

  setRegU32(ctx, 31, ra);
  ctx->pc = ra;
}

// 0x002A3F80: int compare_u32(const uint32_t* a, const uint32_t* b)
// Leaf comparator (*a - *b) used by qsort.
void override_sub_002A3F80(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t v1 = readGuest32(rdram, a0);
  const uint32_t v0 = readGuest32(rdram, a1);
  const int32_t diff = static_cast<int32_t>(v1) - static_cast<int32_t>(v0);
  setReturnS32(ctx, diff);
  ctx->pc = ra;
}

// 0x0049A120: sceSifSendCmd wrapper — sends IOPRP280.IMG or IRX module load
// command to IOP via SIF DMA. On real PS2, IOP processes the command
// asynchronously. In PS2Recomp, IOP is not running; we simply acknowledge
// success and set the SIF in-flight flag so sub_0049A0D0 will signal
// completion. Returns 1 = command submitted successfully (nonzero required by
// caller loop at 0x003867B8).
void override_sub_0049A120(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_0049A120 (sceSifSendCmd wrapper): "
                "simulating IOP cmd submission, returning 1 (ra=0x%08X)\n",
                ra);
    std::fflush(stdout);
  }
  // Set the SIF in-flight flag at 0x005A8540 so sub_0049A0D0 immediately
  // signals completion. Real hardware: IOP sets bit 18 in SIF_CREG[4] when
  // done; we pre-signal here.
  writeGuest32(rdram, 0x005A8540u, 0x00040000u); // bit 18 = IOP command done
  setReturnU32(ctx, 1u);
  ctx->pc = ra;
}

// 0x00490960: sceSifSetCmdBuffer — registers a SIF command buffer slot.
// Requires IOP RPC to work; return a dummy guest-RAM pointer so callers don't
// crash.
void override_sub_00490960(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  // Return a stable dummy pointer inside guest .bss as a fake cmd buffer token.
  static const uint32_t kDummyCmdBuf = 0x005A6F00u;
  writeGuest32(rdram, kDummyCmdBuf, 1u); // mark as initialized
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_00490960 (sceSifSetCmdBuffer) -> "
                "returning 0x%08X (ra=0x%08X)\n",
                kDummyCmdBuf, ra);
    std::fflush(stdout);
  }
  setReturnU32(ctx, kDummyCmdBuf);
  ctx->pc = ra;
}

// 0x00490890: sceSifSetCmdBuffer variant (lower half of dispatch)
void override_sub_00490890(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_00490890 (sceSifSetCmdBuffer variant) -> "
                "nop (ra=0x%08X)\n",
                ra);
    std::fflush(stdout);
  }
  setReturnU32(ctx, 1u);
  ctx->pc = ra;
}

// 0x00490510: sceSifRegisterCmd — registers a SIF EE-side command handler.
// Without IOP, this is a no-op; return 1 (success).
void override_sub_00490510(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
#ifdef _WIN32
  s_lastContext = ctx;
#endif
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    const uint32_t cmd_id = getRegU32(ctx, 4);
    const uint32_t handler = getRegU32(ctx, 5);
    std::printf("[nfsmw-override] sub_00490510 (sceSifRegisterCmd, "
                "cmd_id=0x%08X, handler=0x%08X) -> nop (ra=0x%08X)\n",
                cmd_id, handler, ra);
    std::fflush(stdout);
  }
  setReturnU32(ctx, 1u);
  ctx->pc = ra;
}

// 0x0049B988: SIF in-flight flag clear helper (lui $v0, 0x5B; sw $zero,
// 0x8540($v0); jr $ra) Stores 0 to guest address 0x005A8540 (SIF command
// in-flight flag) in the branch delay slot.
void override_sub_0049B988(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  // Clear the SIF in-flight flag at 0x005A8540
  writeGuest32(rdram, 0x005A8540u, 0u);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_0049B988: cleared SIF in-flight flag at "
                "0x005A8540 (ra=0x%08X)\n",
                ra);
    std::fflush(stdout);
  }
  ctx->pc = ra;
}

// 0x0049A0D0: SIF command completion poll (sceSifCheckStatCB)
// Real logic: call sceSifGetReg(4), test bit 0x40000. If set -> clear flag,
// dispatch callbacks, return 1. On PS2Recomp all SIF DMA is synchronous; we
// pre-signal the flag in sub_0049A120. This override always reports completion
// so the poll loop in sub_00386728 exits immediately.
void override_sub_0049A0D0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  // Clear the in-flight flag (mirroring what real hardware does via
  // sub_0049B988)
  writeGuest32(rdram, 0x005A8540u, 0u);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_0049A0D0 (SIF poll) -> signalling "
                "completion, cleared 0x005A8540 (ra=0x%08X)\n",
                ra);
    std::fflush(stdout);
  }
  // Return 1 = command complete (caller loop at 0x003867D0: beq v0,zero exits)
  setReturnU32(ctx, 1u);
  ctx->pc = ra;
}

// 0x0049A990: Kernel-mode uncached MMIO write helper (sw $a1, 0($a0) via COP0
// Status.ERL and ERET) On PC, this directly writes the 32-bit register and
// returns to $ra without unwinding.
void override_sub_0049A990(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t addr = getRegU32(ctx, 4);
  const uint32_t val = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  runtime->Store32(rdram, ctx, addr, val);
  ctx->pc = ra;
}

// 0x0049AA00: EE Timer 2 Count register write (T2_COUNT at 0x10001000)
void override_sub_0049AA00(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t val = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  runtime->Store32(rdram, ctx, 0x10001000u, val);
  ctx->pc = ra;
}

// 0x0049AA10: EE Timer 2 Mode register write (T2_MODE at 0x10001010)
void override_sub_0049AA10(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t val = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  runtime->Store32(rdram, ctx, 0x10001010u, val);
  ctx->pc = ra;
}

// 0x0049AA20: EE Timer 2 Compare register write (T2_COMP at 0x10001020)
void override_sub_0049AA20(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t val = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  runtime->Store32(rdram, ctx, 0x10001020u, val);
  ctx->pc = ra;
}

// 0x00495930: sceSifStopDma(int id) - Syscall 0x6B
void override_sceSifStopDma(uint8_t *rdram, R5900Context *ctx,
                            PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sceSifStopDma(id=0x%X) intercepted -> "
                "returning 0 (ra=0x%08X)\n",
                getRegU32(ctx, 4), ra);
    std::fflush(stdout);
  }
  setReturnS32(ctx, 0); // success
  ctx->pc = ra;
}

// 0x004904A8: sceSifWaitRpc(sceSifClientData *cd)
// Synchronous RPC wait. Since IOP is handled on host, return immediately so
// threads don't block forever.
void override_sceSifWaitRpc(uint8_t *rdram, R5900Context *ctx,
                            PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t cd = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sceSifWaitRpc(cd=0x%08X) intercepted -> "
                "returning 0 (success, ra=0x%08X)\n",
                cd, ra);
    std::fflush(stdout);
  }
  setReturnS32(ctx, 0); // 0 = complete
  ctx->pc = ra;
}

// 0x00490400: sceSifCheckStatRpc(sceSifClientData *cd)
void override_sceSifCheckStatRpc(uint8_t *rdram, R5900Context *ctx,
                                 PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t cd = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sceSifCheckStatRpc(cd=0x%08X) intercepted -> "
                "returning 0 (idle, ra=0x%08X)\n",
                cd, ra);
    std::fflush(stdout);
  }
  setReturnS32(ctx, 0); // 0 = not busy (complete)
  ctx->pc = ra;
}

// 0x004979F8: sceSifBindRpc(sceSifClientData *client, int rpc_id, int mode)
void override_sceSifBindRpc(uint8_t *rdram, R5900Context *ctx,
                            PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t client = getRegU32(ctx, 4); // $a0
  const uint32_t rpc_id = getRegU32(ctx, 5); // $a1
  const uint32_t mode = getRegU32(ctx, 6);   // $a2
  const uint32_t ra = getRegU32(ctx, 31);

  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sceSifBindRpc(client=0x%08X, rpc_id=0x%08X, "
                "mode=%u) -> returning 0 (success, ra=0x%08X)\n",
                client, rpc_id, mode, ra);
    std::fflush(stdout);
  }

  if (isValidGuestPtr(client)) {
    // Setup sceSifClientData so subsequent checks treat client as bound:
    writeGuest32(rdram, client + 0x00u,
                 client + 0x20u); // client->rpcd -> valid
    writeGuest32(rdram, client + 0x04u, rpc_id);
    writeGuest32(rdram, client + 0x20u, 1u); // server != NULL
    writeGuest32(rdram, client + 0x24u, rpc_id);
  }

  setReturnS32(ctx, 0); // 0 = success
  ctx->pc = ra;
}

// 0x004956A0: WaitSema(int id) - Syscall 0x44 wrapper
void override_WaitSema(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  const int id = static_cast<int>(getRegU32(ctx, 4));
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  NFSMW_LOG("[sync-diag] WaitSema(id=%d) called from ra=0x%08X (sp=0x%08X)\n",
            id, ra, sp);
  ctx->pc = ra;
  if (ra == 0x00490CE0u) {
    // Called from MutexLock (sub_00490C50).
    // In sub_00490C50: $s0 is the mutex pointer, saved at 0x30($sp).
    uint32_t mutexPtr = getRegU32(ctx, 16);
    if (!isValidGuestPtr(mutexPtr)) {
      mutexPtr = readGuest32(rdram, sp + 0x30u);
    }
    const uint32_t callerRa = readGuest32(rdram, sp + 0x0u);
    NFSMW_LOG(
        "[sync-diag] MutexLock unblocking: mutex=0x%08X (callerRa=0x%08X)\n",
        mutexPtr, callerRa);
    if (isValidGuestPtr(mutexPtr)) {
      writeGuest32(rdram, mutexPtr + 0u, 1u); // semaId
      writeGuest32(rdram, mutexPtr + 4u, 0u); // owner
      writeGuest32(rdram, mutexPtr + 8u,
                   0u); // lockCount = 0 so next test succeeds
      writeGuest32(rdram, mutexPtr + 12u, 0u); // waiters = 0
    }
    setReturnS32(ctx, 0);
    return;
  }
  if (id <= 0 || static_cast<uint32_t>(id) == 0xEEEEEEEEu) {
    setReturnS32(ctx, 0);
    return;
  }
  setRegU32(ctx, 3, 0x44u);
  runtime->handleSyscall(rdram, ctx, 0x0u);
}

// Global Mutex Overrides (with external linkage for generated code redirection)
void override_sub_00490BE8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t m = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (isValidGuestPtr(m)) {
    writeGuest32(rdram, m + 0u, 1u);  // dummy semaId = 1
    writeGuest32(rdram, m + 4u, 0u);  // owner = 0
    writeGuest32(rdram, m + 8u, 0u);  // lockCount = 0
    writeGuest32(rdram, m + 12u, 0u); // waiters = 0
  }
  NFSMW_LOG("[nfsmw-mutex] MutexInit(0x%08X) (ra=0x%08X)\n", m, ra);
  setReturnU32(ctx, 0u);
  ctx->pc = ra;
}

void override_sub_00490C30(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t m = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (isValidGuestPtr(m)) {
    writeGuest32(rdram, m + 0u, 0u);
    writeGuest32(rdram, m + 4u, 0u);
    writeGuest32(rdram, m + 8u, 0u);
    writeGuest32(rdram, m + 12u, 0u);
  }
  NFSMW_LOG("[nfsmw-mutex] MutexDelete(0x%08X) (ra=0x%08X)\n", m, ra);
  setReturnU32(ctx, 0u);
  ctx->pc = ra;
}

void override_sub_00490C50(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t m = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (isValidGuestPtr(m)) {
    const uint32_t count = readGuest32(rdram, m + 8u);
    if (count == 0xEEEEEEEEu || count == 0u) {
      writeGuest32(rdram, m + 0u, 1u);
      writeGuest32(rdram, m + 4u, 1u); // currentThreadId = 1
      writeGuest32(rdram, m + 8u, 1u); // lockCount = 1
      writeGuest32(rdram, m + 12u, 0u);
    } else {
      writeGuest32(rdram, m + 4u, 1u);
      writeGuest32(rdram, m + 8u, count + 1u);
    }
  }
  NFSMW_LOG("[nfsmw-mutex] MutexLock(0x%08X) -> acquired (ra=0x%08X)\n", m, ra);
  setReturnU32(ctx, 0u);
  ctx->pc = ra;
}

void override_sub_00490D38(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t m = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (isValidGuestPtr(m)) {
    uint32_t count = readGuest32(rdram, m + 8u);
    if (count != 0xEEEEEEEEu && count > 0u) {
      count--;
      writeGuest32(rdram, m + 8u, count);
      if (count == 0u) {
        writeGuest32(rdram, m + 4u, 0u);
      }
    }
  }
  NFSMW_LOG("[nfsmw-mutex] MutexUnlock(0x%08X) -> released (ra=0x%08X)\n", m,
            ra);
  setReturnU32(ctx, 0u);
  ctx->pc = ra;
}

// 0x00163808: StringTable::Add / SymbolTable::Add(table, str)
void override_sub_00163808(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t table = getRegU32(ctx, 4);
  const uint32_t strPtr = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  if (!isValidGuestPtr(strPtr)) {
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }

  // If strPtr points to 0x004FA548 (or known bundle string) but memory has 0xEE
  // or corrupted:
  if (strPtr == 0x004FA548u) {
    const char *expected = "NFS\\IRX281B.BUN";
    if (std::memcmp(getGuestPtr(rdram, strPtr), expected, 15) != 0) {
      std::printf(
          "[nfsmw-symbol] Restoring corrupted string at 0x004FA548 -> '%s'\n",
          expected);
      std::memcpy(getGuestPtr(rdram, strPtr), expected, 16);
    }
  }

  // Safe copy of string (clamped to 64 bytes to prevent buffer overflows in
  // sub_0031A840)
  char safeBuf[128];
  char printBuf[128];
  size_t len = 0;
  while (len < 64) {
    const unsigned char uc = *getGuestPtr(rdram, strPtr + len);
    if (uc == 0 || uc == 0xEE || uc == 0xCD || uc < 32 || uc > 126)
      break;
    safeBuf[len] = static_cast<char>(uc);
    printBuf[len] = static_cast<char>(uc);
    len++;
  }
  safeBuf[len] = '\0';
  printBuf[len] = '\0';

  if (len == 0) {
    std::printf(
        "[nfsmw-symbol] WARNING: SymbolTable::Add strPtr=0x%08X is empty "
        "(scratchpad=%d)! hex=[%02X %02X %02X %02X] ra=0x%08X\n",
        strPtr, ps2IsScratchpadAddress(strPtr) ? 1 : 0,
        *getGuestPtr(rdram, strPtr + 0), *getGuestPtr(rdram, strPtr + 1),
        *getGuestPtr(rdram, strPtr + 2), *getGuestPtr(rdram, strPtr + 3), ra);
    std::snprintf(safeBuf, sizeof(safeBuf), "sym_%08X", strPtr);
    len = std::strlen(safeBuf);
    std::snprintf(printBuf, sizeof(printBuf), "%s", safeBuf);
  }

  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-symbol] SymbolTable::Add: table=0x%08X, str='%s' (len=%zu, "
        "ptr=0x%08X, hex=[%02X %02X %02X %02X %02X %02X %02X %02X]), "
        "ra=0x%08X\n",
        table, printBuf, len, strPtr, *getGuestPtr(rdram, strPtr + 0),
        *getGuestPtr(rdram, strPtr + 1), *getGuestPtr(rdram, strPtr + 2),
        *getGuestPtr(rdram, strPtr + 3), *getGuestPtr(rdram, strPtr + 4),
        *getGuestPtr(rdram, strPtr + 5), *getGuestPtr(rdram, strPtr + 6),
        *getGuestPtr(rdram, strPtr + 7), ra);
    std::fflush(stdout);
  }

  static std::unordered_map<std::string, uint32_t> s_internMap;
  std::string s(safeBuf, len);
  auto it = s_internMap.find(s);
  if (it != s_internMap.end()) {
    setReturnU32(ctx, it->second);
    ctx->pc = ra;
    return;
  }

  // Allocate entry with header (offset 0: next, offset 4: refCount, offset 6:
  // string)
  const uint32_t entrySize = static_cast<uint32_t>((len + 8 + 15) & ~15);
  s_guestHeapCur = (s_guestHeapCur + 15u) & ~15u;
  const uint32_t entryPtr = s_guestHeapCur;
  s_guestHeapCur += entrySize;

  writeGuest16(rdram, entryPtr + 0u, 0u); // next
  writeGuest16(rdram, entryPtr + 2u, 0u);
  writeGuest16(rdram, entryPtr + 4u, 1u); // refCount = 1
  std::memcpy(getGuestPtr(rdram, entryPtr + 6u), safeBuf, len + 1);

  const uint32_t retStrPtr = entryPtr + 6u;
  s_internMap[s] = retStrPtr;

  setReturnU32(ctx, retStrPtr);
  ctx->pc = ra;
}

// 0x00495680: SignalSema(int id) - Syscall 0x42 wrapper
void override_SignalSema(uint8_t *rdram, R5900Context *ctx,
                         PS2Runtime *runtime) {
  const int id = static_cast<int>(getRegU32(ctx, 4));
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[sync-diag] SignalSema(id=%d) called from ra=0x%08X\n", id,
                ra);
    std::fflush(stdout);
  }
  ctx->pc = ra;
  runtime->handleSyscall(rdram, ctx, 0x42u);
}

// 0x00495580: SleepThread() - Syscall 0x32 wrapper
void override_SleepThread(uint8_t *rdram, R5900Context *ctx,
                          PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[sync-diag] SleepThread called from ra=0x%08X (sp=0x%08X)\n",
                ra, getRegU32(ctx, 29));
    std::fflush(stdout);
  }
  ctx->pc = ra;
  runtime->handleSyscall(rdram, ctx, 0x32u);
}

// 0x0031A970: File directory entry lookup
void override_sub_0031A970(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t strPtr = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);

  char name[128] = {0};
  if (isValidGuestPtr(strPtr)) {
    for (size_t i = 0; i < 127; ++i) {
      char c = static_cast<char>(readGuest8(rdram, strPtr + static_cast<uint32_t>(i)));
      if (c == '\0')
        break;
      name[i] = (c >= 32 && c <= 126) ? c : '?';
    }
  }

  const uint32_t head = 0x00574238u;
  const uint32_t cur = readGuest32(rdram, head);

  // Normalize string to uppercase, convert slash to backslash
  char norm[128] = {0};
  size_t nlen = 0;
  for (size_t i = 0; i < 127 && name[i]; ++i) {
    char c = name[i];
    if (c >= 'a' && c <= 'z')
      c -= 32;
    if (c == '/')
      c = '\\';
    norm[nlen++] = c;
  }
  norm[nlen] = '\0';

  // Compute EA bStringHash (32-bit: init 0xFFFFFFFF, h = h * 33 + char)
  uint32_t h = 0xFFFFFFFFu;
  for (size_t i = 0; i < nlen; ++i) {
    h = (h * 33u) + static_cast<uint8_t>(norm[i]);
  }

  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-file] sub_0031A970 (LookupFile): name='%s' norm='%s' "
                "(hash=0x%08X), head=0x%08X, cur=0x%08X, ra=0x%08X\n",
                name, norm, h, head, cur, ra);
    std::fflush(stdout);
  }

  // If list is empty or uninitialized, return 0 (not found)
  if (cur == 0u || cur == 0xEEEEEEEEu || cur == head) {
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }

  // Safe walk of list
  uint32_t node = cur;
  uint32_t steps = 0;
  while (isValidGuestPtr(node) && node != head && steps < 500) {
    steps++;
    const int32_t count = static_cast<int32_t>(readGuest32(rdram, node + 12u));
    if (count > 0 && count < 20000) {
      for (int32_t i = 0; i < count; ++i) {
        const uint32_t entryAddr =
            node + 16u + (static_cast<uint32_t>(i) * 20u);
        const uint32_t entryHash = readGuest32(rdram, entryAddr);
        if (entryHash == h) {
          if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-file] LookupFile: FOUND '%s' (hash=0x%08X) at "
                        "0x%08X (node=0x%08X, entry #%d)\n",
                        norm, h, entryAddr, node, i);
            std::fflush(stdout);
          }
          setReturnU32(ctx, entryAddr);
          ctx->pc = ra;
          return;
        }
      }
    }
    const uint32_t next = readGuest32(rdram, node + 0u);
    if (next == node || next == 0u || next == 0xEEEEEEEEu)
      break;
    node = next;
  }

  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-file] LookupFile: NOT FOUND '%s' (hash=0x%08X) after "
                "%u steps\n",
                norm, h, steps);
    std::fflush(stdout);
  }
  setReturnU32(ctx, 0u);
  ctx->pc = ra;
}

// 0x00154008: Attrib::Database::AddClass safeguard against circular loop on
// null/empty database
void override_sub_00154008(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (!isValidGuestPtr(a0) || !isValidGuestPtr(readGuest32(rdram, a0))) {
    std::printf("[nfsmw-attrib] sub_00154008 (AddClass) bypassed: a0=0x%08X is "
                "invalid (ra=0x%08X)\n",
                a0, ra);
    std::fflush(stdout);
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }
  const uint32_t a2 = readGuest32(rdram, a0);
  const uint32_t v1 = readGuest32(rdram, a2 + 52u);
  if (!isValidGuestPtr(v1)) {
    std::printf("[nfsmw-attrib] sub_00154008 (AddClass) bypassed: a2=0x%08X "
                "field_34=0x%08X is invalid (ra=0x%08X)\n",
                a2, v1, ra);
    std::fflush(stdout);
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }
  sub_00154008_0x154008(rdram, ctx, runtime);
}

// 0x0031AA28: FindRegisteredObject(const char* name)
void override_sub_0031AA28(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t namePtr = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);

  char safeName[64];
  char printName[64];
  size_t nlen = 0;
  if (isValidGuestPtr(namePtr)) {
    while (nlen < 63) {
      char c = static_cast<char>(readGuest8(rdram, namePtr + static_cast<uint32_t>(nlen)));
      if (c == '\0')
        break;
      safeName[nlen] = c;
      printName[nlen] = (c >= 32 && c <= 126) ? c : '?';
      nlen++;
    }
  }
  safeName[nlen] = '\0';
  printName[nlen] = '\0';

  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-object] FindRegisteredObject: name='%s' (0x%08X), ra=0x%08X\n",
        printName, namePtr, ra);
    std::fflush(stdout);
  }

  const uint32_t head = 0x00574248u;
  uint32_t cur = readGuest32(rdram, head);
  static uint32_t s_aa28MissCount = 0;
  if (cur == 0u || cur == 0xEEEEEEEEu || cur == head) {
    writeGuest32(rdram, head, head);
    writeGuest32(rdram, head + 4u, head);
    if (++s_aa28MissCount <= 8) {
      std::printf("[nfsmw-object] FindRegisteredObject MISS #%u (empty list): "
                  "name='%s' head=0x%08X zdirMgr=0x%08X\n",
                  s_aa28MissCount, printName, cur,
                  readGuest32(rdram, 0x00574254u));
      std::fflush(stdout);
    }
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }

  uint32_t visited = 0;
  char firstNodeName[64] = "<none>";
  while (isValidGuestPtr(cur) && cur != head && visited < 1000) {
    visited++;
    const uint32_t nodeNamePtr = readGuest32(rdram, cur + 20u); // offset 0x14
    if (isValidGuestPtr(nodeNamePtr)) {
      char nodeName[64];
      size_t n = 0;
      while (n < 63) {
        char c = static_cast<char>(readGuest8(rdram, nodeNamePtr + static_cast<uint32_t>(n)));
        if (c == '\0')
          break;
        nodeName[n++] = c;
      }
      nodeName[n] = '\0';
      if (visited == 1) {
        std::strncpy(firstNodeName, nodeName, 63);
        firstNodeName[63] = '\0';
      }
      if (std::strcmp(nodeName, safeName) == 0) {
        setReturnU32(ctx, cur);
        ctx->pc = ra;
        return;
      }
    }
    const uint32_t next = readGuest32(rdram, cur + 0u);
    if (next == cur || next == 0u)
      break;
    cur = next;
  }

  if (++s_aa28MissCount <= 8) {
    std::printf("[nfsmw-object] FindRegisteredObject MISS #%u: name='%s' "
                "visited=%u headNext=0x%08X first='%s' zdirMgr=0x%08X\n",
                s_aa28MissCount, printName, visited, readGuest32(rdram, head),
                firstNodeName, readGuest32(rdram, 0x00574254u));
    std::fflush(stdout);
  }

  setReturnU32(ctx, 0u);
  ctx->pc = ra;
}

// 0x00319970: JoyLog_Init (controller replay & input recording subsystem)
// EA dev tool for recording/replaying gameplay inputs from file.
// In normal PC runtime mode, JoyLog must remain strictly disabled so the engine
// proceeds immediately to real-time input and rendering loops without blocking
// on missing logs.
void override_sub_00319970(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] JoyLog_Init (sub_00319970) intercepted -> "
                "disabling JoyLog playback/recording (ra=0x%08X)\n",
                ra);
    std::fflush(stdout);
  }

  // Explicitly clear all JoyLog active state flags
  writeGuest32(rdram, 0x005740C0u, 0u);
  writeGuest32(rdram, 0x005740C8u, 0u);
  writeGuest32(rdram, 0x0057416Cu, 0u); // playing = false
  writeGuest32(rdram, 0x00574170u, 0u); // recording = false
  writeGuest32(rdram, 0x00574174u, 0u);
  writeGuest32(rdram, 0x00574178u, 0u);
  writeGuest32(rdram, 0x0057417Cu, 0u);
  writeGuest32(rdram, 0x005747BCu, 0u);

  // Ensure all channel pending flags are cleared
  for (uint32_t ch = 0; ch < 16; ++ch) {
    writeGuest8(rdram, 0x005740D0u + (ch * 12u) + 9u, 0u);
  }

  setReturnS32(ctx, 0);
  ctx->pc = ra;
}

// 0x00318A70: Stream_WaitForRead / JoyLog Stream parser
// If invoked directly, completes immediately by setting cur_pos = total_size
// and clearing busy flags.
void override_sub_00318A70(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t stream = getRegU32(ctx, 4); // $a0
  const uint32_t target = getRegU32(ctx, 6); // $a2
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-override] sub_00318A70 (Stream_WaitForRead, stream=0x%08X, "
        "target=0x%08X, ra=0x%08X) -> instant complete\n",
        stream, target, ra);
    std::fflush(stdout);
  }
  if (isValidGuestPtr(stream)) {
    const uint32_t total = readGuest32(rdram, stream + 16u);
    writeGuest32(rdram, stream + 0u, total > 0u ? total : target);
  }
  for (uint32_t ch = 0; ch < 16; ++ch) {
    writeGuest8(rdram, 0x005740D0u + (ch * 12u) + 9u, 0u);
  }
  setReturnS32(ctx, 0);
  ctx->pc = ra;
}

void override_sub_0020E3E0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  repairJumpTables(rdram);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-diag] sub_0020E3E0 ENTRY: ra=0x%08X sp=0x%08X\n", ra,
                sp);
    std::printf(
        "[nfsmw-diag] table 0x004D5520: 0x%08X 0x%08X 0x%08X 0x%08X\n",
        readGuest32(rdram, 0x004D5520u), readGuest32(rdram, 0x004D5524u),
        readGuest32(rdram, 0x004D5528u), readGuest32(rdram, 0x004D552Cu));
    std::fflush(stdout);
  }
  ::sub_0020E3E0_0x20e3e0(rdram, ctx, runtime);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-diag] sub_0020E3E0 EXIT: pc=0x%08X ra=0x%08X sp=0x%08X\n",
        ctx->pc, getRegU32(ctx, 31), getRegU32(ctx, 29));
    std::fflush(stdout);
  }
}

void override_sub_0020E980(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  repairJumpTables(rdram);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-diag] sub_0020E980 ENTRY: ra=0x%08X sp=0x%08X\n", ra,
                sp);
    std::printf(
        "[nfsmw-diag] table 0x004D5540: 0x%08X 0x%08X 0x%08X 0x%08X\n",
        readGuest32(rdram, 0x004D5540u), readGuest32(rdram, 0x004D5544u),
        readGuest32(rdram, 0x004D5548u), readGuest32(rdram, 0x004D554Cu));
    std::fflush(stdout);
  }
  ::sub_0020E980_0x20e980(rdram, ctx, runtime);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-diag] sub_0020E980 EXIT: pc=0x%08X ra=0x%08X sp=0x%08X\n",
        ctx->pc, getRegU32(ctx, 31), getRegU32(ctx, 29));
    std::fflush(stdout);
  }
}

// 0x0015B678: TicksToSeconds conversion helper
// Inputs: $a0 = lastCount, $a1 = currentCount
// Output: $f0 = (float)(currentCount - lastCount) * 3.3890001e-6f (delta in
// frame pacing units)
void override_sub_0015B678(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t last_count = getRegU32(ctx, 4); // $a0
  uint32_t current_count = getRegU32(ctx, 5);    // $a1

  // In case the prelude read before cop0_count advanced, refresh current_count
  if (current_count == last_count && ctx->cop0_count != last_count) {
    current_count = ctx->cop0_count;
    setRegU32(ctx, 5, current_count);
  }

  const uint32_t delta_ticks = current_count - last_count;
  const float dt = static_cast<float>(delta_ticks) * 3.389000089e-6f;
  ctx->f[0] = dt;

  static uint32_t s_logCount = 0;
  if (std::getenv("NFSMW_DIAG") && (s_logCount++ % 200 == 0)) {
    std::printf("[nfsmw-timer] TicksToSeconds: last=0x%08X curr=0x%08X "
                "delta=%u dt=%.5f\n",
                last_count, current_count, delta_ticks, dt);
    std::fflush(stdout);
  }

  ctx->pc = getRegU32(ctx, 31); // return via $ra
}

// 0x0015B650: GetElapsedTime(lastCount in $a0) -> calls 0x0015B678 with $a1 =
// cop0_count
void override_sub_0015B650(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  setRegU32(ctx, 5, ctx->cop0_count); // $a1 = Count
  override_sub_0015B678(rdram, ctx, runtime);
}

// -------------------------------------------------------------------------
// NFS MW Controller / DualShock 2 Input Subsystem
// -------------------------------------------------------------------------
static uint32_t g_nfsPadDataAddr[2] = {0u, 0u};
static uint32_t g_nfsPadFrameCounter = 0u;
static bool g_holdMenuBenchmarkInput = false;
static bool g_mainMenuReached = false;

#include <chrono>
static bool g_splashExited = false;

extern "C" std::atomic<uint64_t> g_ps2EngineFrameCount;
void updateNfsPadData(uint8_t *rdram) {
  uint16_t btn = 0xFFFFu; // active low (0 = pressed, 1 = released)

#ifdef _WIN32
  using Clock = std::chrono::steady_clock;
  const auto now = Clock::now();
  auto pollKey = [&](int vk, Clock::time_point &holdUntil) -> bool {
    const SHORT st = GetAsyncKeyState(vk);
    if ((st & 0x8000) != 0) {
      holdUntil = now + std::chrono::milliseconds(80);
      return true;
    }
    if ((st & 0x0001) != 0) {
      if (now >= holdUntil) {
        holdUntil = now + std::chrono::milliseconds(80);
      }
      return true;
    }
    return now < holdUntil;
  };

  static Clock::time_point hEnter{}, hSpace{}, hEsc{}, hBack{}, hTab{};
  static Clock::time_point hUp{}, hDown{}, hLeft{}, hRight{};
  static Clock::time_point hW{}, hS{}, hA{}, hD{}, hX{}, hZ{}, hC{}, hV{};
  static Clock::time_point hQ{}, hE{}, hShift{}, hCtrl{}, hR{}, hP{};
  static Clock::time_point h1{}, h3{};

  const bool kEnter = pollKey(VK_RETURN, hEnter);
  const bool kSpace = pollKey(VK_SPACE, hSpace);
  const bool kEsc = pollKey(VK_ESCAPE, hEsc);
  const bool kBack = pollKey(VK_BACK, hBack);
  const bool kTab = pollKey(VK_TAB, hTab);
  const bool kUp = pollKey(VK_UP, hUp);
  const bool kDown = pollKey(VK_DOWN, hDown);
  const bool kLeft = pollKey(VK_LEFT, hLeft);
  const bool kRight = pollKey(VK_RIGHT, hRight);
  const bool kW = pollKey('W', hW);
  const bool kS = pollKey('S', hS);
  const bool kA = pollKey('A', hA);
  const bool kD = pollKey('D', hD);
  const bool kX = pollKey('X', hX);
  const bool kZ = pollKey('Z', hZ);
  const bool kC = pollKey('C', hC);
  const bool kV = pollKey('V', hV);
  const bool kQ = pollKey('Q', hQ);
  const bool kE = pollKey('E', hE);
  const bool kShift = pollKey(VK_SHIFT, hShift);
  const bool kCtrl = pollKey(VK_CONTROL, hCtrl);
  const bool kR = pollKey('R', hR);
  const bool kP = pollKey('P', hP);
  const bool k1 = pollKey('1', h1);
  const bool k3 = pollKey('3', h3);

  // Start (bit 3) - Space, P, or Enter while on splash screen
  if (kSpace || kP || (kEnter && !g_splashExited))
    btn &= ~(1u << 3);
  // Select (bit 0) - Tab, R
  if (kTab || kR)
    btn &= ~(1u << 0);

  // D-Pad: Arrow keys / WASD
  if (kUp || kW)
    btn &= ~(1u << 4); // Up
  if (kRight || kD)
    btn &= ~(1u << 5); // Right
  if (kDown || kS)
    btn &= ~(1u << 6); // Down
  if (kLeft || kA)
    btn &= ~(1u << 7); // Left

  // Action buttons:
  // Cross (bit 14) - X, or Enter after leaving splash screen
  if (kX || (kEnter && g_splashExited))
    btn &= ~(1u << 14);
  // Square (bit 15) - Z (Brake / Reverse)
  if (kZ)
    btn &= ~(1u << 15);
  // Circle (bit 13) - C, Ctrl (Handbrake / Cancel)
  if (kC || kCtrl)
    btn &= ~(1u << 13);
  // Triangle (bit 12) - V, Esc, Backspace (Camera / Back)
  if (kV || kEsc || kBack)
    btn &= ~(1u << 12);

  // Shoulder buttons:
  // L1 (bit 10) - Shift, Q (Nitrous / NOS)
  if (kShift || kQ)
    btn &= ~(1u << 10);
  // R1 (bit 11) - E (Handbrake / Speedbreaker)
  if (kE)
    btn &= ~(1u << 11);
  // L2 (bit 8) - '1'
  if (k1)
    btn &= ~(1u << 8);
  // R2 (bit 9) - '3'
  if (k3)
    btn &= ~(1u << 9);
#endif

  uint8_t lx = 0x80, ly = 0x80, rx = 0x80, ry = 0x80;
#ifdef _WIN32
  if (kW || kUp)
    ly = 0x00;
  if (kS || kDown)
    ly = 0xFF;
  if (kA || kLeft)
    lx = 0x00;
  if (kD || kRight)
    lx = 0xFF;
#endif

  ++g_nfsPadFrameCounter;

  // Auto-pulse START and CROSS only during automated benchmark/auto-input runs.
  static const bool s_autoInput = [] {
    const char *v1 = std::getenv("NFSMW_AUTO_INPUT");
    const char *v2 = std::getenv("NFSMW_BENCH_MAIN_MENU");
    return (v1 && v1[0] == '1') || (v2 && v2[0] == '1');
  }();
  static const bool s_testQuickRace = [] {
    const char *v = std::getenv("NFSMW_TEST_QUICK_RACE");
    return v && v[0] == '1';
  }();
  if (s_autoInput && !g_holdMenuBenchmarkInput && g_nfsPadFrameCounter > 180u &&
      (g_nfsPadFrameCounter % 120u) < 40u) {
    btn &= ~(1u << 3); // Pulse Start
  }
  if (s_autoInput && !g_holdMenuBenchmarkInput && g_nfsPadFrameCounter > 360u &&
      ((g_nfsPadFrameCounter + 60u) % 120u) < 40u) {
    btn &= ~(1u << 14); // Pulse Cross
  }
  if (s_testQuickRace && !s_autoInput && !g_mainMenuReached &&
      g_nfsPadFrameCounter > 400u && (g_nfsPadFrameCounter % 90u) < 5u) {
    btn &= ~(1u << 3); // Clean Start pulse past Splash -> MainMenu
  }
  if (g_mainMenuReached && s_testQuickRace) {
    static uint64_t s_qrStartFrame = 0u;
    if (s_qrStartFrame == 0u)
      s_qrStartFrame = g_ps2EngineFrameCount.load();
    const uint64_t df = g_ps2EngineFrameCount.load() - s_qrStartFrame;
    static const bool s_testDrive = [] {
      const char *v = std::getenv("NFSMW_TEST_DRIVE");
      return v && v[0] == '1';
    }();
    if ((df >= 150u && df < 155u) || (df >= 180u && df < 185u)) {
      btn &= ~(1u << 5); // 2x Right -> Quick Race (3rd item)
    } else if (s_testDrive && df >= 1100u) {
      btn &= ~(1u << 14); // Hold Cross (throttle) in race after skipping NIS
    } else if (df >= 220u && ((df - 220u) % 60u) < 6u) {
      btn &= ~(1u << 14); // Periodic Cross into Quick Race -> BootFE & skip NIS
    }
  }
  if (g_holdMenuBenchmarkInput) {
    static const bool s_autoLeft = [] {
      const char *v = std::getenv("NFSMW_AUTO_LEFT");
      return v && v[0] == '1';
    }();
    static uint32_t s_menuLeftStart = 0u;
    if (s_autoLeft) {
      if (s_menuLeftStart == 0u)
        s_menuLeftStart = g_nfsPadFrameCounter;
      const uint32_t dt = g_nfsPadFrameCounter - s_menuLeftStart;
      if (dt >= 5u && dt < 20u) {
        btn &= ~(1u << 7); // Pulse Left
      }
    }
  }

#ifdef _WIN32
  static uint16_t s_prevLoggedBtn = 0xFFFFu;
  if (btn != 0xFFFFu && btn != s_prevLoggedBtn) {
    std::printf("[nfsmw-input] Keypress: 0x%04X (Cross=%d Sq=%d Cir=%d Tri=%d "
                "Start=%d Up=%d Down=%d Left=%d Right=%d)\n",
                btn, !(btn & (1u << 14)), !(btn & (1u << 15)),
                !(btn & (1u << 13)), !(btn & (1u << 12)), !(btn & (1u << 3)),
                !(btn & (1u << 4)), !(btn & (1u << 6)), !(btn & (1u << 7)),
                !(btn & (1u << 5)));
    std::fflush(stdout);
    s_prevLoggedBtn = btn;
  } else if (btn == 0xFFFFu) {
    s_prevLoggedBtn = 0xFFFFu;
  }
#endif

  for (int port = 0; port < 2; ++port) {
    const uint32_t base = g_nfsPadDataAddr[port];
    if (base < 0x00100000u || base >= 0x02000000u)
      continue;

    if (port == 0) {
      // DualShock 2 pressure-sensitive buttons (0xFF = max pressure, 0x00 =
      // none)
      uint8_t pressure[12] = {0};
      if (!(btn & (1u << 5)))
        pressure[0] = 0xFF; // Right (offset +8)
      if (!(btn & (1u << 7)))
        pressure[1] = 0xFF; // Left (+9)
      if (!(btn & (1u << 4)))
        pressure[2] = 0xFF; // Up (+10)
      if (!(btn & (1u << 6)))
        pressure[3] = 0xFF; // Down (+11)
      if (!(btn & (1u << 12)))
        pressure[4] = 0xFF; // Triangle (+12)
      if (!(btn & (1u << 13)))
        pressure[5] = 0xFF; // Circle (+13)
      if (!(btn & (1u << 14)))
        pressure[6] = 0xFF; // Cross / Throttle (+14)
      if (!(btn & (1u << 15)))
        pressure[7] = 0xFF; // Square / Brake (+15)
      if (!(btn & (1u << 10)))
        pressure[8] = 0xFF; // L1 (+16)
      if (!(btn & (1u << 11)))
        pressure[9] = 0xFF; // R1 (+17)
      if (!(btn & (1u << 8)))
        pressure[10] = 0xFF; // L2 (+18)
      if (!(btn & (1u << 9)))
        pressure[11] = 0xFF; // R2 (+19)

      // Buffer 0: offset 0x00 (Sony libpad padarea DMA layout)
      writeGuest8(rdram, base + 0x00u, 0x00); // status OK
      writeGuest8(
          rdram, base + 0x01u,
          0x79); // DualShock 2 (ID=7, 9 halfwords = 18 bytes + 2 header)
      writeGuest8(rdram, base + 0x02u, static_cast<uint8_t>(btn & 0xFFu));
      writeGuest8(rdram, base + 0x03u,
                  static_cast<uint8_t>((btn >> 8) & 0xFFu));
      writeGuest8(rdram, base + 0x04u, rx);
      writeGuest8(rdram, base + 0x05u, ry);
      writeGuest8(rdram, base + 0x06u, lx);
      writeGuest8(rdram, base + 0x07u, ly);
      for (uint32_t k = 0u; k < 12u; ++k) {
        writeGuest8(rdram, base + 8u + k, pressure[k]);
      }
      writeGuest16(rdram, base + 0x50u, 0x0007u); // modeConfig[0] = DualShock 2
      writeGuest16(rdram, base + 0x52u, 0x0004u); // modeConfig[1] = Digital
      writeGuest32(rdram, base + 0x58u, g_nfsPadFrameCounter);
      writeGuest32(rdram, base + 0x60u,
                   32u); // pad DMA payload length (ret by scePadRead)
      writeGuest8(rdram, base + 0x64u, 2u);    // padman info phase >= 2
      writeGuest8(rdram, base + 0x65u, 0x79u); // modeCurId (0x79 >> 4 == 7)
      writeGuest8(rdram, base + 0x66u, 2u);    // buttonInfo ready (>= 2)
      writeGuest8(rdram, base + 0x68u, 2u);    // nr_modes
      writeGuest8(rdram, base + 0x69u, 0u);    // modeCurOffs (0 -> 0x0007)
      writeGuest8(rdram, base + 0x6Au, 2u);    // nr_actuators (scePadInfoAct)
      writeGuest8(rdram, base + 0x70u, 6u);    // PAD_STATE_STABLE
      writeGuest8(rdram, base + 0x71u, 0u);    // PAD_RSTAT_COMPLETE
      writeGuest8(rdram, base + 0x72u, 1u);    // mode active
      writeGuest8(rdram, base + 0x79u, 0xFFu); // buttonInfo = 0x0003FFFF
      writeGuest8(rdram, base + 0x7Au, 0xFFu);
      writeGuest8(rdram, base + 0x7Bu, 0x03u);
      writeGuest8(rdram, base + 0x7Cu, 0x00u);

      // Buffer 1: offset 0x80 (ping-pong, always set newer counter)
      writeGuest8(rdram, base + 0x80u, 0x00); // status OK
      writeGuest8(rdram, base + 0x81u, 0x79); // DualShock 2
      writeGuest8(rdram, base + 0x82u, static_cast<uint8_t>(btn & 0xFFu));
      writeGuest8(rdram, base + 0x83u,
                  static_cast<uint8_t>((btn >> 8) & 0xFFu));
      writeGuest8(rdram, base + 0x84u, rx);
      writeGuest8(rdram, base + 0x85u, ry);
      writeGuest8(rdram, base + 0x86u, lx);
      writeGuest8(rdram, base + 0x87u, ly);
      for (uint32_t k = 0u; k < 12u; ++k) {
        writeGuest8(rdram, base + 0x80u + 8u + k, pressure[k]);
      }
      writeGuest16(rdram, base + 0xD0u, 0x0007u); // modeConfig[0]
      writeGuest16(rdram, base + 0xD2u, 0x0004u); // modeConfig[1]
      writeGuest32(rdram, base + 0xD8u, g_nfsPadFrameCounter + 1u);
      writeGuest32(rdram, base + 0xE0u,
                   32u); // pad DMA payload length (ret by scePadRead)
      writeGuest8(rdram, base + 0xE4u, 2u);    // padman info phase >= 2
      writeGuest8(rdram, base + 0xE5u, 0x79u); // modeCurId
      writeGuest8(rdram, base + 0xE6u, 2u);    // buttonInfo ready
      writeGuest8(rdram, base + 0xE8u, 2u);    // nr_modes
      writeGuest8(rdram, base + 0xE9u, 0u);    // modeCurOffs
      writeGuest8(rdram, base + 0xEAu, 2u);    // nr_actuators
      writeGuest8(rdram, base + 0xF0u, 6u);    // PAD_STATE_STABLE
      writeGuest8(rdram, base + 0xF1u, 0u);    // PAD_RSTAT_COMPLETE
      writeGuest8(rdram, base + 0xF2u, 1u);    // mode active
      writeGuest8(rdram, base + 0xF9u, 0xFFu); // buttonInfo = 0x0003FFFF
      writeGuest8(rdram, base + 0xFAu, 0xFFu);
      writeGuest8(rdram, base + 0xFBu, 0x03u);
      writeGuest8(rdram, base + 0xFCu, 0x00u);
    } else {
      // Port 1 disconnected cleanly (PAD_STATE_DISCONN = 0)
      writeGuest32(rdram, base + 0x60u, 0u);
      writeGuest8(rdram, base + 0x70u, 0u);
      writeGuest32(rdram, base + 0xE0u, 0u);
      writeGuest8(rdram, base + 0xF0u, 0u);
    }
  }
}

// 0x00494540: scePadPortOpen(int port, int slot, void *addr)
// Guest buffer (e.g. 0x00EECF30) is 16-byte aligned instead of 64-byte aligned,
// causing native scePadPortOpen to reject it and leave the pad port closed.
void override_sub_00494540(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t port = getRegU32(ctx, 4);
  const uint32_t slot = getRegU32(ctx, 5);
  const uint32_t buf = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  if (port < 2u && slot < 4u && buf != 0u && isValidGuestPtr(buf)) {
    const uint32_t slotPtr = 0x005CD310u + port * 0x70u + slot * 0x1Cu;
    writeGuest32(rdram, slotPtr + 0x00u, buf);
    writeGuest32(rdram, slotPtr + 0x10u, 1u); // opened
    writeGuest32(rdram, slotPtr + 0x14u, 0u);
    writeGuest32(rdram, 0x005A748Cu, 1u);
    writeGuest8(rdram, buf + 0x67u, 0u);
    writeGuest8(rdram, buf + 0x70u, 6u); // PAD_STATE_STABLE
    writeGuest8(rdram, buf + 0x71u, 0u); // PAD_RSTAT_COMPLETE
    writeGuest8(rdram, buf + 0xE7u, 0u);
    writeGuest8(rdram, buf + 0xF0u, 6u);
    writeGuest8(rdram, buf + 0xF1u, 0u);
    if (slot == 0u) {
      g_nfsPadDataAddr[port] = buf;
    }
    NFSMW_LOG(
        "[nfsmw-pad] scePadPortOpen(port=%u, slot=%u, buf=0x%08X) -> ok\n",
        port, slot, buf);
    updateNfsPadData(rdram);
    setReturnS32(ctx, 1);
  } else {
    setReturnS32(ctx, 0);
  }
  ctx->pc = ra;
}

// 0x00494840: scePadRead
void override_sub_00494840(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  updateNfsPadData(rdram);
  ::sub_00494840_0x494840(rdram, ctx, runtime);
}

// 0x004947E0: padGetDmaStr (internal libpad DMA buffer selector)
void override_sub_004947E0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  updateNfsPadData(rdram);
  ::sub_004947E0_0x4947e0(rdram, ctx, runtime);
}

// 0x002088A8: GS VSync wait and display frame buffer flip
extern "C" volatile uint32_t g_nfsmw2088a8Stage;
void override_sub_002088A8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  // Wait for any in-flight async VIF1/VU1 frame rendering to finish before
  // entering submitDisplayFlip (avoids GS lock inversion and frame flicker).
  g_nfsmw2088a8Stage = 1u;
  if (runtime) {
    runtime->memory().waitVif1Idle();
  }
  const uint32_t callerRa = getRegU32(ctx, 31);

  // Update DualShock 2 controller state before frame flip
  updateNfsPadData(rdram);

  const auto applyDisplay = [&] {
    g_nfsmw2088a8Stage = 5u;
    setRegU32(ctx, 31, 0x002088D8u);
    ::sub_002086D8_0x2086d8(rdram, ctx, runtime);
    g_nfsmw2088a8Stage = 6u;
  };
  // eDisplayFrame calls here after eSwapScreenBuffers. Engine initialization
  // also calls VRAMView and must not publish a game-frame ID.
  // NFSMW-Port (R1): frame publication must not depend on NFSMW_PERF.
  if (callerRa == 0x0020DB04u) {
    g_nfsmw2088a8Stage = 2u;
    runtime->gs().submitDisplayFlip(true, applyDisplay);
    g_ps2EngineFrameCount.fetch_add(1, std::memory_order_relaxed);

    // NFSMW-Port: Pace uncapped 2D screens (e.g., MW_LS_Splash.fng) to PAL 50 Hz (20 ms)
    // so animations don't run at 170+ FPS with erratic frame drops.
    static const bool uncappedVblank = [] {
      const char *v = std::getenv("NFSMW_UNCAPPED_VBLANK");
      return v && v[0] == '1';
    }();
    if (!uncappedVblank) {
      g_nfsmw2088a8Stage = 3u;
      static auto s_nextPalFrame = std::chrono::steady_clock::now();
      auto now = std::chrono::steady_clock::now();
      constexpr auto kPalPeriod = std::chrono::microseconds(20000);
      if (now < s_nextPalFrame) {
        const auto rem = s_nextPalFrame - now;
        if (rem > std::chrono::milliseconds(2)) {
          std::this_thread::sleep_for(rem - std::chrono::milliseconds(2));
        }
        while (std::chrono::steady_clock::now() < s_nextPalFrame) {
          std::this_thread::yield();
        }
        now = std::chrono::steady_clock::now();
      }
      s_nextPalFrame = (now - s_nextPalFrame < kPalPeriod) ? (s_nextPalFrame + kPalPeriod) : (now + kPalPeriod);
    }
    // NFSMW-Port: eDisplayFrame paces frames on the host without yielding via
    // waitVSync, so credit 1 PAL VBlank (20 ms @ 294.912 MHz) to EeScheduler
    // to keep VBlankStart, EeTimers, IOP, and SNDDRV_thread running at 50 Hz.
    if (runtime) {
      g_nfsmw2088a8Stage = 4u;
      runtime->eeScheduler().accountCycles(5898240u);
    }
  } else {
    applyDisplay();
  }
  g_nfsmw2088a8Stage = 0u;

  // Clear flip pending flags
  writeGuest32(rdram, 0x0054ED90u, 0);
  writeGuest32(rdram, 0x0054ED94u, 0);
  writeGuest32(rdram, 0x0054B8F0u, 0u);
  writeGuest32(rdram, 0x0054B8F4u, 0u);

  // Rotate display frame stats without forging VBLANK counter (0x0054B8EC is owned by 0x002085A0 / WaitUntilVSync)
  writeGuest32(rdram, 0x0054ED7Cu, readGuest32(rdram, 0x0054ED80u));
  writeGuest32(rdram, 0x0054ED80u, 0);
  writeGuest32(rdram, 0x0054ED84u, readGuest32(rdram, 0x0054ED88u));
  writeGuest32(rdram, 0x0054ED88u, 0);

  static uint32_t s_vsyncCount = 0;
  if ((s_vsyncCount++ <= 20) || (s_vsyncCount % 60 == 0)) {
    const uint32_t vblank = readGuest32(rdram, 0x0054B8ECu);
    NFSMW_LOG("[nfsmw-vsync] sub_002088A8 flip #%u: vblank=%u, ra=0x%08X\n",
              s_vsyncCount, vblank, callerRa);
  }

  ctx->pc = callerRa;
}

// 0x002082E0: WaitForVBlank
void override_sub_002082E0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t callerRa = getRegU32(ctx, 31);

  // Update DualShock 2 controller state on VBlank wait
  updateNfsPadData(rdram);

  // Advance VBLANK counter
  const uint32_t vblank = readGuest32(rdram, 0x0054B8ECu) + 1;
  writeGuest32(rdram, 0x0054B8ECu, vblank);

  // Update VBLANK timestamp
  writeGuest32(rdram, 0x00552B38u, ctx->cop0_count);
  writeGuest32(rdram, 0x0054B8F8u, 0);
  writeGuest32(rdram, 0x0054B8F0u, 0u);
  writeGuest32(rdram, 0x0054B8F4u, 0u);

  ctx->pc = callerRa;
}

// 0x00208350: WaitForFrameRender / GS Frame Sync
void override_sub_00208350(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t callerRa = getRegU32(ctx, 31);
  const uint32_t callerSp = getRegU32(ctx, 29);

  // Update DualShock 2 controller state on frame render sync
  updateNfsPadData(rdram);

  // Check re-entrancy flag 0x00544B78
  if (readGuest32(rdram, 0x00544B78u) != 0u) {
    ctx->pc = callerRa;
    return;
  }

  // 1. If frame render is in flight, complete it synchronously
  // In PS2Recomp, VIF1 DMA executes synchronously during sceDmaSend.
  // We trigger the state updates normally performed by INTC 5 handler
  // sub_00207F30:
  if (readGuest32(rdram, 0x0054B8F0u) != 0u) {
    writeGuest32(rdram, 0x0054B8F0u, 0u);
    writeGuest32(rdram, 0x0054B8F4u, 1u);
    writeGuest32(rdram, 0x00552B34u, 1u);

    // Copy render statistics structure (0x68 bytes from 0x00552A50 to
    // 0x00552AC0) as done by sub_00207F30
    for (uint32_t offset = 0; offset < 0x68; offset += 4) {
      writeGuest32(rdram, 0x00552AC0u + offset,
                   readGuest32(rdram, 0x00552A50u + offset));
    }
  }

  // 2. Consume ready frame (normally done by VBLANK handler sub_002085A0):
  if (readGuest32(rdram, 0x0054B8F4u) != 0u) {
    const uint32_t vblank = readGuest32(rdram, 0x0054B8ECu) + 1;
    writeGuest32(rdram, 0x0054B8ECu, vblank);
    writeGuest32(rdram, 0x00552B38u, ctx->cop0_count);

    // Clear frame ready flag
    writeGuest32(rdram, 0x0054B8F4u, 0u);
  }

  static uint32_t s_waitCount = 0;
  if ((s_waitCount++ <= 20) || (s_waitCount % 60 == 0)) {
    NFSMW_LOG("[nfsmw-sync] sub_00208350 #%u: callerRa=0x%08X sp=0x%08X\n",
              s_waitCount, callerRa, callerSp);
  }

  ctx->pc = callerRa;
}

// ------------------------------------------------------------------------------
// Event Manager & Observer Release Overrides (0x00153E48, 0x00153F28,
// 0x0015A078, 0x0015AB48)
// ------------------------------------------------------------------------------
static void eventManagerEnqueuePendingDelete(uint8_t *rdram, R5900Context *ctx,
                                             PS2Runtime *runtime,
                                             uint32_t listOffset) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t targetObj = getRegU32(ctx, 5);
  const uint32_t callerRa = getRegU32(ctx, 31);

  if (a0 < 0x00100000u || a0 >= 0x02000000u || targetObj < 0x00100000u ||
      targetObj >= 0x02000000u) {
    ctx->pc = callerRa;
    return;
  }

  uint32_t evMgr = a0;
  const uint32_t deref = readGuest32(rdram, evMgr);
  if (deref >= 0x00100000u && deref < 0x02000000u) {
    evMgr = deref;
  }

  const uint32_t sentinel = readGuest32(rdram, evMgr + listOffset);
  if (sentinel < 0x00100000u || sentinel >= 0x02000000u) {
    ctx->pc = callerRa;
    return;
  }

  // Check if sentinel links are intact; self-heal if uninitialized or broken
  uint32_t next = readGuest32(rdram, sentinel + 0);
  uint32_t prev = readGuest32(rdram, sentinel + 4);
  if (next < 0x00100000u || next >= 0x02000000u) {
    writeGuest32(rdram, sentinel + 0, sentinel);
    writeGuest32(rdram, sentinel + 4, sentinel);
    next = sentinel;
    prev = sentinel;
  }

  // Traverse to check if targetObj is already present in this pending deletion
  // list
  uint32_t curr = next;
  uint32_t safety = 0;
  while (curr != sentinel && curr >= 0x00100000u && curr < 0x02000000u &&
         safety++ < 1000) {
    if (readGuest32(rdram, curr + 8) == targetObj) {
      // Already queued for deletion, do not duplicate
      ctx->pc = callerRa;
      return;
    }
    curr = readGuest32(rdram, curr + 0);
  }

  // If a cycle or broken link was encountered, restore sentinel links
  if (curr != sentinel) {
    writeGuest32(rdram, sentinel + 0, sentinel);
    writeGuest32(rdram, sentinel + 4, sentinel);
    prev = sentinel;
  } else {
    prev = readGuest32(rdram, sentinel + 4);
    if (prev < 0x00100000u || prev >= 0x02000000u) {
      prev = sentinel;
    }
  }

  // Allocate 12-byte node from pool 0x005738B8 with tag 0x004D90C0
  const uint32_t savedSp = getRegU32(ctx, 29);
  if (savedSp >= 0x00100000u && savedSp < 0x02000000u) {
    SET_GPR_S32(ctx, 29, static_cast<int32_t>(savedSp - 0x40));
    writeGuest64(rdram, savedSp - 0x40 + 0x30, callerRa);
  }

  SET_GPR_S32(ctx, 4, static_cast<int32_t>(0x005738B8u));
  SET_GPR_S32(ctx, 5, 12);
  SET_GPR_S32(ctx, 6, static_cast<int32_t>(0x004D90C0u));
  SET_GPR_U32(ctx, 31, 0x153EE8u);
  ctx->pc = 0x2A3BA8u;
  sub_002A3BA8_0x2a3ba8(rdram, ctx, runtime);

  const uint32_t newNode = getRegU32(ctx, 2);
  SET_GPR_S32(ctx, 29, static_cast<int32_t>(savedSp));
  SET_GPR_U32(ctx, 31, callerRa);

  if (newNode >= 0x00100000u && newNode < 0x02000000u) {
    writeGuest32(rdram, newNode + 8, targetObj);
    writeGuest32(rdram, newNode + 0, sentinel);
    writeGuest32(rdram, newNode + 4, prev);
    writeGuest32(rdram, prev + 0, newNode);
    writeGuest32(rdram, sentinel + 4, newNode);
  }

  ctx->pc = callerRa;
}

void override_sub_00153E48(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  eventManagerEnqueuePendingDelete(rdram, ctx, runtime, 0x34);
}

void override_sub_00153F28(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  eventManagerEnqueuePendingDelete(rdram, ctx, runtime, 0x38);
}

void override_sub_0015A078(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t obj = getRegU32(ctx, 4);
  const uint32_t callerRa = getRegU32(ctx, 31);
  if (obj < 0x00100000u || obj >= 0x02000000u) {
    ctx->pc = callerRa;
    return;
  }
  const uint32_t refCount = readGuest32(rdram, obj + 0x1C);
  if (refCount >= 2u) {
    writeGuest32(rdram, obj + 0x1C, refCount - 1u);
    setReturnU32(ctx, refCount - 1u);
    ctx->pc = callerRa;
    return;
  }
  // RefCount drops to 0
  writeGuest32(rdram, obj + 0x1C, 0u);
  setReturnU32(ctx, 0u);
  const uint32_t evMgrPtr = readGuest32(rdram, 0x00538694u);
  if (evMgrPtr < 0x00100000u || evMgrPtr >= 0x02000000u) {
    ctx->pc = callerRa;
    return;
  }
  SET_GPR_S32(ctx, 4, static_cast<int32_t>(evMgrPtr));
  SET_GPR_S32(ctx, 5, static_cast<int32_t>(obj));
  override_sub_00153E48(rdram, ctx, runtime);
}

void override_sub_0015AB48(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t obj = getRegU32(ctx, 4);
  const uint32_t callerRa = getRegU32(ctx, 31);
  if (obj < 0x00100000u || obj >= 0x02000000u) {
    ctx->pc = callerRa;
    return;
  }
  const uint32_t refCount = readGuest32(rdram, obj + 0x04);
  if (refCount >= 2u) {
    writeGuest32(rdram, obj + 0x04, refCount - 1u);
    setReturnU32(ctx, refCount - 1u);
    ctx->pc = callerRa;
    return;
  }
  // RefCount drops to 0
  writeGuest32(rdram, obj + 0x04, 0u);
  setReturnU32(ctx, 0u);
  const uint32_t evMgrPtr = readGuest32(rdram, 0x00538694u);
  if (evMgrPtr < 0x00100000u || evMgrPtr >= 0x02000000u) {
    ctx->pc = callerRa;
    return;
  }
  SET_GPR_S32(ctx, 4, static_cast<int32_t>(evMgrPtr));
  SET_GPR_S32(ctx, 5, static_cast<int32_t>(obj));
  override_sub_00153F28(rdram, ctx, runtime);
}

// Safety stub for 0x005488F0 (unmapped data branch)
void override_stub_005488F0(uint8_t *rdram, R5900Context *ctx,
                            PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  std::printf("[nfsmw-stub] 0x005488F0 stub hit: ra=0x%08X sp=0x%08X v0=0x%08X "
              "v1=0x%08X a0=0x%08X a1=0x%08X t9=0x%08X\n",
              ra, sp, getRegU32(ctx, 2), getRegU32(ctx, 3), getRegU32(ctx, 4),
              getRegU32(ctx, 5), getRegU32(ctx, 25));
  for (uint32_t offset = 0; offset < 256; offset += 4) {
    uint32_t val = readGuest32(rdram, sp + offset);
    if (val >= 0x00100000u && val < 0x00500000u) {
      std::printf("  [sp+0x%03X] = 0x%08X\n", offset, val);
    }
  }
  std::fflush(stdout);
  setReturnU32(ctx, 0u);
  if (ra >= 0x00100000u && ra < 0x00500000u) {
    ctx->pc = ra;
  } else {
    // Find first valid return address on stack
    uint32_t target = 0;
    for (uint32_t offset = 0; offset < 256; offset += 4) {
      uint32_t val = readGuest32(rdram, sp + offset);
      if (val >= 0x00100000u && val < 0x00500000u) {
        target = val;
        break;
      }
    }
    if (target >= 0x0020B2E8u && target < 0x0020DCF0u &&
        s_currentRenderSp != 0) {
      std::printf(
          "[nfsmw-stub] recovering to render target=0x%08X with sp=0x%08X\n",
          target, s_currentRenderSp);
      std::fflush(stdout);
      ctx->pc = target;
      setRegU32(ctx, 29, s_currentRenderSp);
    } else if (target != 0) {
      std::printf("[nfsmw-stub] recovering to target=0x%08X\n", target);
      std::fflush(stdout);
      ctx->pc = target;
    } else {
      ctx->pc = s_currentRenderRa ? s_currentRenderRa : 0x00313368u;
      if (s_currentRenderSp) {
        setRegU32(ctx, 29, s_currentRenderSp + 0xB40u);
      }
      std::printf("[nfsmw-stub] fallback recovery to pc=0x%08X sp=0x%08X\n",
                  ctx->pc, getRegU32(ctx, 29));
      std::fflush(stdout);
    }
  }
}
} // namespace nfsmw

// Forward declaration of recompiled functions in global namespace
void sub_00313490_0x313490(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048E138_0x48e138(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0038D1A0_0x38d1a0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0038D200_0x38d200(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0048E298_0x48e298(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00162AA8_0x162aa8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00243B90_0x243b90(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00317EF8_0x317ef8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00243560_0x243560(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001FE000_0x1fe000(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0020B2E8_0x20b2e8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_00161F70_0x161f70(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002932D8_0x2932d8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_0029C1A8_0x29c1a8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002A1FF8_0x2a1ff8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_002A2008_0x2a2008(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void sub_001A4900_0x1a4900(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);

namespace nfsmw {
// 0x00313490: Engine main frame update and render dispatcher
void override_sub_00313490(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  writeGuest32(rdram, 0x00573BE4u, 0u);
  static uint32_t s_frameCounter = 0;
  s_frameCounter++;
  if ((s_frameCounter <= 20) || (s_frameCounter % 60 == 0)) {
    const uint32_t a0Val = getRegU32(ctx, 4);
    const float dtMs =
        static_cast<float>(static_cast<int32_t>(a0Val)) / 65536.0f;
    NFSMW_LOG("[nfsmw-frame] *** Frame #%u running *** (dt_fixed=0x%08X "
              "(%.2fms / ~%.4fs), f0=%.5f, count=0x%08X)\n",
              s_frameCounter, a0Val, dtMs, dtMs / 1000.0f, ctx->f[0],
              ctx->cop0_count);
  }
  static const bool s_perf = isPerfEnabled();
  const auto _ft0 = s_perf ? std::chrono::steady_clock::now()
                           : std::chrono::steady_clock::time_point{};
  if (s_perf) {
    if (!s_eePerf.inited) {
      s_eePerf.winStart = _ft0;
      s_eePerf.lastFrameExit = _ft0;
      s_eePerf.inited = true;
    } else if (s_eePerf.frames > 0) {
      s_eePerf.outFrameUs += static_cast<uint64_t>(
          std::chrono::duration_cast<std::chrono::microseconds>(
              _ft0 - s_eePerf.lastFrameExit)
              .count());
    }
  }
  ::sub_00313490_0x313490(rdram, ctx, runtime);
  if (s_perf) {
    const auto _ft1 = std::chrono::steady_clock::now();
    s_eePerf.lastFrameExit = _ft1;
    s_eePerf.frameUs += static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(_ft1 - _ft0)
            .count());
    ++s_eePerf.frames;
    const auto _winUs =
        std::chrono::duration_cast<std::chrono::microseconds>(_ft1 - s_eePerf.winStart)
            .count();
    if (_winUs >= 1000000) {
      const double f = static_cast<double>(s_eePerf.frames);
      std::printf("[perf:ee-frame] %u f in %.2fs: frame=%.2f out=%.2f | "
                  "feRen=%.2f r3d=%.2f load=%.2f decomp=%.2f fng=%.2f ms/f\n",
                  s_eePerf.frames, _winUs / 1000000.0,
                  (s_eePerf.frameUs / 1000.0) / f,
                  (s_eePerf.outFrameUs / 1000.0) / f,
                  (s_eePerf.feRenderUs / 1000.0) / f,
                  (s_eePerf.render3dUs / 1000.0) / f,
                  (s_eePerf.loadProcUs / 1000.0) / f,
                  (s_eePerf.decompUs / 1000.0) / f,
                  (s_eePerf.fngChunkUs / 1000.0) / f);
      std::fflush(stdout);
      s_eePerf.frameUs = s_eePerf.outFrameUs = s_eePerf.feRenderUs =
          s_eePerf.render3dUs = s_eePerf.loadProcUs = s_eePerf.decompUs =
              s_eePerf.fngChunkUs = 0;
      s_eePerf.frames = 0;
      s_eePerf.winStart = _ft1;
    }
  }
  writeGuest32(rdram, 0x00573BE4u, 0u);
  if ((s_frameCounter <= 20) || (s_frameCounter % 60 == 0)) {
    NFSMW_LOG("[nfsmw-frame] *** Frame #%u finished ***\n", s_frameCounter);
  }
}

void override_sub_002099D8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (ctx->pc == 0x002099D8u) {
    static uint32_t s_cnt = 0;
    if (s_cnt < 10u) {
      s_cnt++;
      auto readF32 = [&](uint32_t addr) -> float {
        uint32_t b = readGuest32(rdram, addr);
        float f = 0.0f;
        std::memcpy(&f, &b, 4);
        return f;
      };
      const uint32_t a0 = getRegU32(ctx, 4);
      const uint32_t ra = getRegU32(ctx, 31);
      std::printf(
          "[nfsmw-quad] #%u a0=0x%08X ra=0x%08X scale=(%.4f,%.4f) "
          "off=(%.4f,%.4f) "
          "v0=(%.3f,%.3f) v1=(%.3f,%.3f) v2=(%.3f,%.3f) v3=(%.3f,%.3f)\n",
          s_cnt, a0, ra, readF32(0x005AD084u), readF32(0x005AD088u),
          readF32(0x005AD08Cu), readF32(0x005AD090u), readF32(a0 + 0x00u),
          readF32(a0 + 0x04u), readF32(a0 + 0x10u), readF32(a0 + 0x14u),
          readF32(a0 + 0x20u), readF32(a0 + 0x24u), readF32(a0 + 0x30u),
          readF32(a0 + 0x34u));
      std::fflush(stdout);
    }
  }
  ::sub_002099D8_0x2099d8(rdram, ctx, runtime);
}

void override_sub_0020A9C8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (ctx->pc == 0x0020A9C0u) {
    ctx->pc = 0x0020A9C8u;
  }
  if (ctx->pc == 0x0020A9C8u) {
    static uint32_t s_cnt = 0;
    if (s_cnt < 10u) {
      s_cnt++;
      auto readF32 = [&](uint32_t addr) -> float {
        uint32_t b = readGuest32(rdram, addr);
        float f = 0.0f;
        std::memcpy(&f, &b, 4);
        return f;
      };
      const uint32_t a1 = getRegU32(ctx, 5);
      const uint32_t ra = getRegU32(ctx, 31);
      std::printf(
          "[nfsmw-quadB] #%u a1=0x%08X ra=0x%08X scale=(%.4f,%.4f) "
          "off=(%.4f,%.4f) "
          "v0=(%.3f,%.3f) v1=(%.3f,%.3f) v2=(%.3f,%.3f) v3=(%.3f,%.3f)\n",
          s_cnt, a1, ra, readF32(0x005AD094u), readF32(0x005AD098u),
          readF32(0x005AD09Cu), readF32(0x005AD0A0u), readF32(a1 + 0x00u),
          readF32(a1 + 0x04u), readF32(a1 + 0x10u), readF32(a1 + 0x14u),
          readF32(a1 + 0x20u), readF32(a1 + 0x24u), readF32(a1 + 0x30u),
          readF32(a1 + 0x34u));
      std::fflush(stdout);
    }
  }
  ::sub_0020A9C8_0x20a9c8(rdram, ctx, runtime);
}

void override_sub_0015DED0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0;
  const bool log = (s_cnt < 8u);
  uint32_t a0 = getRegU32(ctx, 4);
  uint32_t a1 = getRegU32(ctx, 5);
  uint32_t a2 = getRegU32(ctx, 6);
  uint32_t ra = getRegU32(ctx, 31);
  auto readF32 = [&](uint32_t addr) -> float {
    uint32_t b = readGuest32(rdram, addr);
    float f = 0.0f;
    std::memcpy(&f, &b, 4);
    return f;
  };
  float vx = 0, vy = 0, vz = 0, vw = 0;
  float m00 = 0, m01 = 0, m10 = 0, m11 = 0, m30 = 0, m31 = 0, m32 = 0, m33 = 0;
  if (log) {
    s_cnt++;
    vx = readF32(a2 + 0);
    vy = readF32(a2 + 4);
    vz = readF32(a2 + 8);
    vw = readF32(a2 + 12);
    m00 = readF32(a1 + 0x00);
    m01 = readF32(a1 + 0x04);
    m10 = readF32(a1 + 0x10);
    m11 = readF32(a1 + 0x14);
    m30 = readF32(a1 + 0x30);
    m31 = readF32(a1 + 0x34);
    m32 = readF32(a1 + 0x38);
    m33 = readF32(a1 + 0x3C);
  }
  ::sub_0015DED0_0x15ded0(rdram, ctx, runtime);
  if (log) {
    alignas(16) float vf0[4]{};
    _mm_storeu_ps(vf0, ctx->vu0_vf[0]);
    std::printf("[nfsmw-vecmat] #%u ra=0x%08X in=(%.3f,%.3f,%.3f,%.3f) "
                "M0=(%.3f,%.3f) M1=(%.3f,%.3f) M3=(%.3f,%.3f,%.3f,%.3f) "
                "vf0=(%.1f,%.1f,%.1f,%.1f) -> out=(%.3f,%.3f,%.3f,%.3f)\n",
                s_cnt, ra, vx, vy, vz, vw, m00, m01, m10, m11, m30, m31, m32,
                m33, vf0[0], vf0[1], vf0[2], vf0[3], readF32(a0 + 0),
                readF32(a0 + 4), readF32(a0 + 8), readF32(a0 + 12));
    std::fflush(stdout);
  }
}

void override_sub_002762C0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (ctx->pc == 0x002762C0u) {
    static uint32_t s_cnt = 0;
    if (s_cnt < 8u) {
      s_cnt++;
      auto readF32 = [&](uint32_t addr) -> float {
        uint32_t b = readGuest32(rdram, addr);
        float f = 0.0f;
        std::memcpy(&f, &b, 4);
        return f;
      };
      const uint32_t a0 = getRegU32(ctx, 4);
      const uint32_t ra = getRegU32(ctx, 31);
      std::printf(
          "[nfsmw-2762c0] #%u ra=0x%08X a0=0x%08X a2=0x%08X "
          "f12..15=(%.3f,%.3f,%.3f,%.3f) "
          "M0=(%.3f,%.3f,%.3f) M1=(%.3f,%.3f,%.3f) M3=(%.3f,%.3f,%.3f)\n",
          s_cnt, ra, a0, getRegU32(ctx, 6), ctx->f[12], ctx->f[13], ctx->f[14],
          ctx->f[15], readF32(a0 + 0x30), readF32(a0 + 0x34),
          readF32(a0 + 0x38), readF32(a0 + 0x40), readF32(a0 + 0x44),
          readF32(a0 + 0x48), readF32(a0 + 0x60), readF32(a0 + 0x64),
          readF32(a0 + 0x68));
      std::fflush(stdout);
    }
  }
  ::sub_002762C0_0x2762c0(rdram, ctx, runtime);
}

// 0x001A4900: FrontEnd Engine render dispatcher
void override_sub_001A4900(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_feRenderCount = 0;
  s_feRenderCount++;
  const uint32_t callerRa = getRegU32(ctx, 31);
  const float dt = ctx->f[12];
  if (s_feRenderCount <= 20 || s_feRenderCount % 60 == 0) {
    NFSMW_LOG("[nfsmw-fe-render] #%u sub_001A4900 ENTER: ra=0x%08X dt=%.5f "
              "574890=%u\n",
              s_feRenderCount, callerRa, dt, readGuest32(rdram, 0x00574890u));
  }
  static const bool s_perf = isPerfEnabled();
  {
    EeScopedTimer _tm(s_eePerf.feRenderUs, s_perf);
    ::sub_001A4900_0x1a4900(rdram, ctx, runtime);
  }
  if (s_feRenderCount <= 20 || s_feRenderCount % 60 == 0) {
    NFSMW_LOG(
        "[nfsmw-fe-render] #%u sub_001A4900 DONE: pc=0x%08X ra=0x%08X\n",
        s_feRenderCount, ctx->pc, getRegU32(ctx, 31));
  }
}

// FrontEnd Screen Creators & Boot Flow Diagnostics
void override_sub_00317CA0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-boot] sub_00317CA0: queuing boot screen sequence!\n");
  std::fflush(stdout);
  ::sub_00317CA0_0x317ca0(rdram, ctx, runtime);
}

void override_sub_00317A08(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static bool s_logged = false;
  if (!s_logged) {
    s_logged = true;
    std::printf(
        "[nfsmw-boot] sub_00317A08 ENTER (PLATFORMCRIB cb): ra=0x%08X\n",
        getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_00317A08_0x317a08(rdram, ctx, runtime);
}

void override_sub_003179B8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static bool s_logged = false;
  if (!s_logged) {
    s_logged = true;
    std::printf("[nfsmw-boot] sub_003179B8 ENTER: ra=0x%08X 56EB04=%u\n",
                getRegU32(ctx, 31), readGuest32(rdram, 0x0056EB04u));
    std::fflush(stdout);
  }
  ::sub_003179B8_0x3179b8(rdram, ctx, runtime);
}

void override_sub_00317978(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0;
  const uint32_t v = readGuest32(rdram, 0x0056EB04u);
  if (s_cnt < 3 || v != 0u) {
    s_cnt++;
    std::printf("[nfsmw-boot] sub_00317978 #%u: 56EB04=%u ra=0x%08X\n", s_cnt,
                v, getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_00317978_0x317978(rdram, ctx, runtime);
}

void override_sub_001A84D0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0;
  s_cnt++;
  const uint32_t s0 = getRegU32(ctx, 4);
  const uint32_t cb =
      isValidGuestPtr(s0 + 4u) ? readGuest32(rdram, s0 + 4u) : 0u;
  const uint32_t p114 =
      isValidGuestPtr(s0 + 0x114u) ? readGuest32(rdram, s0 + 0x114u) : 0u;
  const uint32_t p124 =
      isValidGuestPtr(s0 + 0x124u) ? readGuest32(rdram, s0 + 0x124u) : 0u;
  const uint32_t f00 =
      (p114 && isValidGuestPtr(p114)) ? readGuest32(rdram, p114) : 0u;
  const uint32_t f38 = (p114 && isValidGuestPtr(p114 + 0x38u))
                           ? readGuest32(rdram, p114 + 0x38u)
                           : 0u;
  const uint32_t f3c = (p114 && isValidGuestPtr(p114 + 0x3Cu))
                           ? readGuest32(rdram, p114 + 0x3Cu)
                           : 0u;
  if (s_cnt <= 3 || (cb != 0u && (s_cnt % 60 == 0))) {
    std::printf(
        "[nfsmw-boot] sub_001A84D0 #%u: s0=0x%08X cb=0x%08X "
        "p114=0x%08X(st=%u,38=0x%X,3C=0x%X) p124=0x%08X 128=%u 5BEC60=%u\n",
        s_cnt, s0, cb, p114, f00, f38, f3c, p124,
        isValidGuestPtr(s0 + 0x128u) ? readGuest32(rdram, s0 + 0x128u) : 0u,
        readGuest32(rdram, 0x005BEC60u));
    std::fflush(stdout);
  }
  ::sub_001A84D0_0x1a84d0(rdram, ctx, runtime);
}

void override_sub_001A8CA0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0;
  if (s_cnt < 5) {
    s_cnt++;
    const uint32_t a0 = getRegU32(ctx, 4);
    const uint32_t st = isValidGuestPtr(a0) ? readGuest32(rdram, a0) : 0xDEADu;
    std::printf("[nfsmw-boot] sub_001A8CA0 #%u: a0=0x%08X st=%u ra=0x%08X\n",
                s_cnt, a0, st, getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_001A8CA0_0x1a8ca0(rdram, ctx, runtime);
}

void override_sub_001A8B40(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0;
  if (s_cnt < 5) {
    s_cnt++;
    std::printf("[nfsmw-boot] sub_001A8B40 #%u: a0=0x%08X ra=0x%08X\n", s_cnt,
                getRegU32(ctx, 4), getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_001A8B40_0x1a8b40(rdram, ctx, runtime);
}

void override_sub_00510C98(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (ctx->pc == 0x00510C98u) {
    uint32_t head = readGuest32(rdram, 0x00544D48u);
    static bool s_logged = false;
    if (!s_logged) {
      s_logged = true;
      std::printf("[nfsmw-diag] sub_00510C98 ENTER: 0x00544D48=0x%08X "
                  "a0=0x%08X a1=0x%08X ra=0x%08X\n",
                  head, getRegU32(ctx, 4), getRegU32(ctx, 5),
                  getRegU32(ctx, 31));
      std::fflush(stdout);
    }
    if (head == 0u) {
      writeGuest32(rdram, 0x00544D08u, 0x00544D08u);
      writeGuest32(rdram, 0x00544D0Cu, 0x00544D08u);
      writeGuest32(rdram, 0x00544D10u, 0x00544D10u);
      writeGuest32(rdram, 0x00544D14u, 0x00544D10u);
      writeGuest32(rdram, 0x00544D38u, 0x00544D38u);
      writeGuest32(rdram, 0x00544D3Cu, 0x00544D38u);
      writeGuest32(rdram, 0x00544D40u, 0x00544D40u);
      writeGuest32(rdram, 0x00544D44u, 0x00544D40u);
      writeGuest32(rdram, 0x00544D48u, 0x00544D48u);
      writeGuest32(rdram, 0x00544D4Cu, 0x00544D48u);
    } else {
      uint32_t cur = head;
      uint32_t prev = 0x00544D48u;
      for (int i = 0; i < 4096 && cur != 0x00544D48u; ++i) {
        if (cur < 0x00100000u || cur >= 0x08000000u || (cur & 3u) != 0u) {
          std::printf("[nfsmw-diag] sub_00510C98 repairing invalid node 0x%08X "
                      "(prev=0x%08X)\n",
                      cur, prev);
          std::fflush(stdout);
          writeGuest32(rdram, prev, 0x00544D48u);
          break;
        }
        const uint32_t next = readGuest32(rdram, cur);
        if (next == 0u || next == cur) {
          std::printf("[nfsmw-diag] sub_00510C98 repairing broken next=0x%08X "
                      "at cur=0x%08X\n",
                      next, cur);
          std::fflush(stdout);
          writeGuest32(rdram, cur, 0x00544D48u);
          break;
        }
        prev = cur;
        cur = next;
      }
    }
  }
  ::sub_00510C98_0x510c98(rdram, ctx, runtime);
}

void override_sub_001F42D8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (ctx->pc == 0x001F42D8u) {
    auto isValidGuestPtr = [](uint32_t p) -> bool {
      return p >= 0x00100000u && p < 0x08000000u && (p & 3u) == 0u;
    };
    const uint32_t head = readGuest32(rdram, 0x00544D38u);
    if (head == 0u) {
      writeGuest32(rdram, 0x00544D38u, 0x00544D38u);
      writeGuest32(rdram, 0x00544D3Cu, 0x00544D38u);
    } else {
      uint32_t s2 = head;
      uint32_t prevS2 = 0x00544D38u;
      for (int i = 0; i < 4096 && s2 != 0x00544D38u; ++i) {
        if (!isValidGuestPtr(s2)) {
          std::printf("[nfsmw-diag] sub_001F42D8 repairing invalid s2=0x%08X "
                      "(prev=0x%08X)\n",
                      s2, prevS2);
          std::fflush(stdout);
          writeGuest32(rdram, prevS2, 0x00544D38u);
          break;
        }
        const uint32_t subHeadAddr = s2 + 0x88u;
        const uint32_t subHead = readGuest32(rdram, subHeadAddr);
        if (subHead == 0u) {
          std::printf("[nfsmw-diag] sub_001F42D8 initializing null subHead at "
                      "s2=0x%08X+0x88\n",
                      s2);
          std::fflush(stdout);
          writeGuest32(rdram, subHeadAddr, subHeadAddr);
        } else {
          uint32_t cur = subHead;
          uint32_t prev = subHeadAddr;
          for (int j = 0; j < 4096 && cur != subHeadAddr; ++j) {
            if (!isValidGuestPtr(cur)) {
              std::printf("[nfsmw-diag] sub_001F42D8 repairing invalid node "
                          "0x%08X in s2=0x%08X\n",
                          cur, s2);
              std::fflush(stdout);
              writeGuest32(rdram, prev, subHeadAddr);
              break;
            }
            const uint32_t next = readGuest32(rdram, cur);
            if (next == 0u || next == cur) {
              std::printf("[nfsmw-diag] sub_001F42D8 repairing broken "
                          "next=0x%08X at cur=0x%08X (s2=0x%08X)\n",
                          next, cur, s2);
              std::fflush(stdout);
              writeGuest32(rdram, cur, subHeadAddr);
              break;
            }
            prev = cur;
            cur = next;
          }
        }
        const uint32_t nextS2 = readGuest32(rdram, s2);
        if (nextS2 == 0u || nextS2 == s2) {
          std::printf("[nfsmw-diag] sub_001F42D8 repairing broken s2 "
                      "next=0x%08X at s2=0x%08X\n",
                      nextS2, s2);
          std::fflush(stdout);
          writeGuest32(rdram, s2, 0x00544D38u);
          break;
        }
        prevS2 = s2;
        s2 = nextS2;
      }
    }
  }
  ::sub_001F42D8_0x1f42d8(rdram, ctx, runtime);
}

// 0x0045A9E0: SndDriver_IsIdle - native check on 0x005BEC60 (with transition log)
void override_sub_0045A9E0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_lastBusy = 0xFFFFFFFFu;
  static uint32_t s_calls = 0;
  ++s_calls;
  const uint32_t busy = readGuest32(rdram, 0x005BEC60u);
  if (busy != s_lastBusy && s_calls <= 500000u) {
    s_lastBusy = busy;
    std::printf("[nfsmw-snddrv] SndDriver_IsIdle #%u: 0x005BEC60=%u (ra=0x%08X)\n",
                s_calls, busy, getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_0045A9E0_0x45a9e0(rdram, ctx, runtime);
}

void override_sub_00469088(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_rpcLog = 0;
  const uint32_t cmd = getRegU32(ctx, 4);
  const uint32_t data = getRegU32(ctx, 5);
  const uint32_t size = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  if (s_rpcLog < 16) {
    ++s_rpcLog;
    const uint32_t w0 = (data && isValidGuestPtr(data)) ? readGuest32(rdram, data) : 0u;
    std::printf("[nfsmw-snddrv] SNDDRV_rpc #%d: cmd=%u data=0x%08X size=%u w0=0x%08X ra=0x%08X\n",
                s_rpcLog, cmd, data, size, w0, ra);
    std::fflush(stdout);
  }
  ::sub_00469088_0x469088(rdram, ctx, runtime);
}

static bool g_inQuickGame = false;

void override_sub_00469AD8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_irqLog = 0;
  const uint32_t pkt = getRegU32(ctx, 4);
  const uint32_t preSp = getRegU32(ctx, 29);
  const uint32_t c = isValidGuestPtr(pkt + 0x14u) ? readGuest32(rdram, pkt + 0x0Cu) : 0u;
  const uint32_t t = isValidGuestPtr(pkt + 0x14u) ? readGuest32(rdram, pkt + 0x10u) : 0xDEADu;
  const uint32_t preSema = readGuest32(rdram, 0x005C11A4u);
  ::sub_00469AD8_0x469ad8(rdram, ctx, runtime);
  if (s_irqLog < 4 || (t != 0u && s_irqLog < 16)) {
    ++s_irqLog;
    const int32_t s0 = (preSp >= 0x40u && isValidGuestPtr(preSp - 0x40u)) ? static_cast<int32_t>(readGuest32(rdram, preSp - 0x40u)) : -99;
    const int32_t s4 = (preSp >= 0x40u && isValidGuestPtr(preSp - 0x3Cu)) ? static_cast<int32_t>(readGuest32(rdram, preSp - 0x3Cu)) : -99;
    const uint32_t cb5A5164 = readGuest32(rdram, 0x005A5164u);
    std::printf("[nfsmw-snddrv] SNDDRV_iopinterrupt #%d: preSp=0x%08X type=%u c=0x%08X sema=0x%X st=(%d,%d) cb5A5164=0x%08X\n",
                s_irqLog, preSp, t, c, preSema, s0, s4, cb5A5164);
    std::fflush(stdout);
  }
}

void override_sub_0045A0C8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_aemsPoll = 0;
  if (s_aemsPoll < 5) {
    ++s_aemsPoll;
    std::printf("[nfsmw-snddrv] sub_0045A0C8 ENTER #%d: ra=0x%08X\n",
                s_aemsPoll, getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_0045A0C8_0x45a0c8(rdram, ctx, runtime);
}

void override_sub_0045A4E8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_log = 0;
  const uint32_t a0 = getRegU32(ctx, 4);
  if (s_log < 5) {
    ++s_log;
    const char *path = isValidGuestPtr(a0) ? reinterpret_cast<const char *>(rdram + a0) : "?";
    std::printf("[nfsmw-snddrv] sub_0045A4E8 ENTER #%d: path='%.64s' ra=0x%08X\n",
                s_log, path, getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_0045A4E8_0x45a4e8(rdram, ctx, runtime);
  if (s_log <= 5) {
    std::printf("[nfsmw-snddrv] sub_0045A4E8 EXIT #%d: v0=%d 5BEC60=%u\n",
                s_log, static_cast<int32_t>(getRegU32(ctx, 2)),
                readGuest32(rdram, 0x005BEC60u));
    std::fflush(stdout);
  }
}

void override_sub_0045A8A8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_log = 0;
  if (s_log < 5) {
    ++s_log;
    std::printf("[nfsmw-snddrv] sub_0045A8A8 ENTER #%d: a0=0x%08X ra=0x%08X\n",
                s_log, getRegU32(ctx, 4), getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_0045A8A8_0x45a8a8(rdram, ctx, runtime);
  if (s_log <= 5) {
    std::printf("[nfsmw-snddrv] sub_0045A8A8 EXIT #%d: v0=%d 5BEC60=%u\n",
                s_log, static_cast<int32_t>(getRegU32(ctx, 2)),
                readGuest32(rdram, 0x005BEC60u));
    std::fflush(stdout);
  }
}

void override_sub_0045A6A8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_log = 0;
  const bool doLog = (s_log < 5);
  if (doLog) {
    ++s_log;
    std::printf("[nfsmw-snddrv] sub_0045A6A8 ENTER #%d: ra=0x%08X 5BECE0=(%d,%d) 5BECD8=%d 5BECDC=%d 5BECF8=%d\n",
                s_log, getRegU32(ctx, 31),
                static_cast<int8_t>(rdram[0x005BECE0u]),
                static_cast<int8_t>(rdram[0x005BECE1u]),
                static_cast<int32_t>(readGuest32(rdram, 0x005BECD8u)),
                static_cast<int32_t>(readGuest32(rdram, 0x005BECDCu)),
                static_cast<int8_t>(rdram[0x005BECF8u]));
    std::fflush(stdout);
  }
  ::sub_0045A6A8_0x45a6a8(rdram, ctx, runtime);
  if (doLog) {
    std::printf("[nfsmw-snddrv] sub_0045A6A8 EXIT #%d: 5BECE0=(%d,%d) 5BECF8=%d 5BEC60=%u\n",
                s_log,
                static_cast<int8_t>(rdram[0x005BECE0u]),
                static_cast<int8_t>(rdram[0x005BECE1u]),
                static_cast<int8_t>(rdram[0x005BECF8u]),
                readGuest32(rdram, 0x005BEC60u));
    std::fflush(stdout);
  }
}

void override_sub_0045C6B0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_log = 0;
  if (s_log < 5) {
    ++s_log;
    std::printf("[nfsmw-snddrv] sub_0045C6B0 ENTER #%d: ra=0x%08X 5BECE0=%u 5BECF8=%u 5BFD00=%d\n",
                s_log, getRegU32(ctx, 31),
                rdram[0x005BECE0u], rdram[0x005BECF8u],
                static_cast<int32_t>(readGuest32(rdram, 0x005BFD00u)));
    std::fflush(stdout);
  }
  ::sub_0045C6B0_0x45c6b0(rdram, ctx, runtime);
}

void override_sub_0046BA40(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_log = 0;
  if (s_log < 5) {
    ++s_log;
    std::printf("[nfsmw-snddrv] Snd::Dma::QueueRequest #%d: a0=0x%08X a1=0x%08X a2=0x%08X a3=0x%08X ra=0x%08X\n",
                s_log, getRegU32(ctx, 4), getRegU32(ctx, 5),
                getRegU32(ctx, 6), getRegU32(ctx, 7), getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_0046BA40_0x46ba40(rdram, ctx, runtime);
  if (s_log <= 5) {
    std::printf("[nfsmw-snddrv] Snd::Dma::QueueRequest EXIT #%d: v0=0x%08X\n",
                s_log, getRegU32(ctx, 2));
    std::fflush(stdout);
  }
}

void override_sub_0046A840(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_cnt = 0;
  if (s_cnt < 5) {
    ++s_cnt;
    std::printf("[nfsmw-snddrv] SNDPLATFORM_restore ENTER #%d: 5BEE78=%u 5BEE79=%u 5BEE80=%u 5BEF40=%u 5C11AD=%u 5BEF38=0x%08X ra=0x%08X\n",
                s_cnt, rdram[0x005BEE78u], rdram[0x005BEE79u],
                readGuest32(rdram, 0x005BEE80u), readGuest32(rdram, 0x005BEF40u),
                rdram[0x005C11ADu], readGuest32(rdram, 0x005BEF38u),
                getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_0046A840_0x46a840(rdram, ctx, runtime);
  if (s_cnt <= 5) {
    std::printf("[nfsmw-snddrv] SNDPLATFORM_restore EXIT #%d: 5BEE80=%u pc=0x%08X\n",
                s_cnt, readGuest32(rdram, 0x005BEE80u), ctx->pc);
    std::fflush(stdout);
  }
}

void override_sub_0045F1E8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_calls = 0;
  static uint32_t s_restoreCalls = 0;
  ++s_calls;
  if (s_restoreCalls < 0u) {
    ++s_restoreCalls;
    std::printf("[nfsmw-snddrv] sub_0045F1E8 (inRestore #%u, call #%u): a0=%d 5BEE78=%u 5C11AD=%u 5BEE80=%u 5BEF40=%u\n",
                s_restoreCalls, s_calls, static_cast<int32_t>(getRegU32(ctx, 4)),
                rdram[0x005BEE78u], rdram[0x005C11ADu],
                readGuest32(rdram, 0x005BEE80u),
                readGuest32(rdram, 0x005BEF40u));
    std::fflush(stdout);
  } else if (s_calls <= 3u) {
    std::printf("[nfsmw-snddrv] sub_0045F1E8 #%u: a0=%d 5BEE78=%u 5C11AD=%u 5BEE80=%u 5BEF40=%u 5BEF34=%d\n",
                s_calls, static_cast<int32_t>(getRegU32(ctx, 4)),
                rdram[0x005BEE78u], rdram[0x005C11ADu],
                readGuest32(rdram, 0x005BEE80u),
                readGuest32(rdram, 0x005BEF40u),
                static_cast<int16_t>(readGuest16(rdram, 0x005BEF44u)));
    std::fflush(stdout);
  }
  ::sub_0045F1E8_0x45f1e8(rdram, ctx, runtime);
}

void override_sub_0045F298(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_calls = 0;
  ++s_calls;
  if (s_calls <= 3u || (rdram[0x005BECF8u] != 0u && s_calls <= 10u)) {
    std::printf("[nfsmw-snddrv] sub_0045F298 #%u: 5BEE7A=%u p0=0x%08X p1=0x%08X\n",
                s_calls, rdram[0x005BEE7Au],
                readGuest32(rdram, 0x005BEE84u),
                readGuest32(rdram, 0x005BEE88u));
    std::fflush(stdout);
  }
  ::sub_0045F298_0x45f298(rdram, ctx, runtime);
}

void override_sub_0046BD18(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_log = 0;
  const uint64_t arg0 = GPR_U64(ctx, 4);
  const uint32_t id = static_cast<uint32_t>(arg0 & 0xFFFFFFFFull);
  const uint32_t ptr = static_cast<uint32_t>(arg0 >> 32);
  const uint32_t stBefore = (ptr && isValidGuestPtr(ptr + 0x18u)) ? readGuest32(rdram, ptr + 0x14u) : 0xDEADu;
  ::sub_0046BD18_0x46bd18(rdram, ctx, runtime);
  if (s_log < 6) {
    ++s_log;
    std::printf("[nfsmw-snddrv] Snd::Dma::IsComplete #%d: id=0x%X ptr=0x%08X st=0x%X -> v0=%u\n",
                s_log, id, ptr, stBefore, getRegU32(ctx, 2));
    std::fflush(stdout);
  }
}

void override_sub_0046BDD0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_log = 0;
  const uint32_t arg = getRegU32(ctx, 4);
  const uint32_t slot = arg >> 24;
  const uint32_t slotHead = readGuest32(rdram, 0x005CA290u + slot * 12u);
  const uint32_t stBefore = (slotHead && isValidGuestPtr(slotHead + 0x18u)) ? readGuest32(rdram, slotHead + 0x14u) : 0xDEADu;
  ::sub_0046BDD0_0x46bdd0(rdram, ctx, runtime);
  if (s_log < 6) {
    ++s_log;
    const uint32_t stAfter = (slotHead && isValidGuestPtr(slotHead + 0x18u)) ? readGuest32(rdram, slotHead + 0x14u) : 0xDEADu;
    std::printf("[nfsmw-snddrv] Snd::Dma::CompletionHandler #%d: arg=0x%08X slot=%u head=0x%08X st=0x%X->0x%X\n",
                s_log, arg, slot, slotHead, stBefore, stAfter);
    std::fflush(stdout);
  }
}

void override_sub_00460280(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint64_t s_enter = 0;
  static uint64_t s_exit = 0;
  ++s_enter;
  if (s_enter <= 5 || (s_enter % 50000u) == 0u) {
    const uint32_t sp = getRegU32(ctx, 29);
    const uint32_t caller2E20 = isValidGuestPtr(sp + 4u) ? readGuest32(rdram, sp) : 0u;
    std::printf("[nfsmw-snddrv] SNDSTRMI_service #%llu (exits=%llu): ra=0x%08X caller2E20=0x%08X 5BED4E=%u\n",
                static_cast<unsigned long long>(s_enter),
                static_cast<unsigned long long>(s_exit),
                getRegU32(ctx, 31), caller2E20, rdram[0x005BED4Eu]);
    std::fflush(stdout);
  }
  ::sub_00460280_0x460280(rdram, ctx, runtime);
  ++s_exit;
}

void override_sub_0045EDA0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_log = 0;
  const uint32_t n = readGuest32(rdram, 0x005BEF58u);
  const uint8_t pollCnt = rdram[0x005BEE7Bu];
  if (s_log < 5 || (n > 0 && s_log < 10)) {
    ++s_log;
    std::printf("[nfsmw-snddrv] sub_0045EDA0 #%d: 5BEF58=%u pollCnt=%u p0=0x%08X p1=0x%08X\n",
                s_log, n, pollCnt,
                readGuest32(rdram, 0x005BEE9Cu),
                readGuest32(rdram, 0x005BEEA0u));
    std::fflush(stdout);
  }
  ::sub_0045EDA0_0x45eda0(rdram, ctx, runtime);
}

void override_sub_00496F40(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t cid = getRegU32(ctx, 4);
  const uint32_t fn = getRegU32(ctx, 5);
  const uint32_t arg = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  ::sub_00496F40_0x496f40(rdram, ctx, runtime);
  R5900Context stubCtx = *ctx;
  setRegU32(&stubCtx, 4, cid);
  setRegU32(&stubCtx, 5, fn);
  setRegU32(&stubCtx, 6, arg);
  ps2_stubs::sceSifAddCmdHandler(rdram, &stubCtx, runtime);
  std::printf("[nfsmw-snddrv] sceSifAddCmdHandler: cid=%u fn=0x%08X arg=0x%08X ra=0x%08X\n",
              cid, fn, arg, ra);
  std::fflush(stdout);
}

void override_sub_00497140(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_cmdLog = 0;
  const uint32_t cid = getRegU32(ctx, 4);
  const uint32_t pkt = getRegU32(ctx, 5);
  const uint32_t pktSize = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  if (s_cmdLog < 16) {
    ++s_cmdLog;
    const uint32_t w3 = isValidGuestPtr(pkt + 0x10u) ? readGuest32(rdram, pkt + 0x0Cu) : 0u;
    const uint32_t w4 = isValidGuestPtr(pkt + 0x14u) ? readGuest32(rdram, pkt + 0x10u) : 0u;
    const uint32_t w5 = isValidGuestPtr(pkt + 0x18u) ? readGuest32(rdram, pkt + 0x14u) : 0u;
    const uint32_t w6 = isValidGuestPtr(pkt + 0x1Cu) ? readGuest32(rdram, pkt + 0x18u) : 0u;
    const uint32_t w7 = isValidGuestPtr(pkt + 0x20u) ? readGuest32(rdram, pkt + 0x1Cu) : 0u;
    std::printf("[nfsmw-snddrv] sceSifSendCmd #%d: cid=0x%X pkt=0x%08X sz=%u w3..7=(0x%08X,0x%08X,0x%08X,0x%08X,0x%08X) ra=0x%08X\n",
                s_cmdLog, cid, pkt, pktSize, w3, w4, w5, w6, w7, ra);
    std::fflush(stdout);
  }
  ::sub_00497140_0x497140(rdram, ctx, runtime);
  if (cid == 0u && pkt == 0x005CA260u && isValidGuestPtr(pkt + 0x24u)) {
    const uint32_t f18 = readGuest32(rdram, pkt + 0x18u);
    uint32_t reply[8] = {};
    reply[0] = 32u;
    reply[3] = f18; // dmaId / (slot << 24)
    reply[4] = 2u;  // type = 2 -> Snd::Dma::CompletionHandler
    const bool ok = ps2_stubs::dispatchSifCommand(rdram, runtime, 1u, reply, sizeof(reply));
    std::printf("[nfsmw-snddrv] SndDma reply: f18=0x%08X dispatchOk=%d\n", f18, ok ? 1 : 0);
    std::fflush(stdout);
  }
}

void override_sub_002675D0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-boot] sub_002675D0: initializing boot screen queue "
              "(a0=0x%08X a1=0x%08X)\n",
              getRegU32(ctx, 4), getRegU32(ctx, 5));
  std::fflush(stdout);
  ::sub_002675D0_0x2675d0(rdram, ctx, runtime);
}

void override_sub_0027A408(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-screen] sub_0027A408: LS_LangSelect screen creator ENTER "
              "(a0=0x%08X)\n",
              getRegU32(ctx, 4));
  std::fflush(stdout);
  ::sub_0027A408_0x27a408(rdram, ctx, runtime);
  std::printf("[nfsmw-screen] sub_0027A408: LS_LangSelect screen creator "
              "RETURNED (v0=0x%08X)\n",
              getRegU32(ctx, 2));
  std::fflush(stdout);
}

void override_sub_0024A2F8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-screen] sub_0024A2F8: MC_Bootup screen creator ENTER "
              "(a0=0x%08X)\n",
              getRegU32(ctx, 4));
  std::fflush(stdout);
  ::sub_0024A2F8_0x24a2f8(rdram, ctx, runtime);
  std::printf("[nfsmw-screen] sub_0024A2F8: MC_Bootup screen creator RETURNED "
              "(v0=0x%08X)\n",
              getRegU32(ctx, 2));
  std::fflush(stdout);
}

void override_sub_0027A370(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-screen] sub_0027A370: LS_EALogo / Movie screen creator "
              "ENTER (a0=0x%08X)\n",
              getRegU32(ctx, 4));
  std::fflush(stdout);
  ::sub_0027A370_0x27a370(rdram, ctx, runtime);
  std::printf("[nfsmw-screen] sub_0027A370: LS_EALogo / Movie screen creator "
              "RETURNED (v0=0x%08X)\n",
              getRegU32(ctx, 2));
  std::fflush(stdout);
}

void override_sub_00244B70(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-screen] sub_00244B70: FEAnyMovieScreen creator ENTER "
              "(a0=0x%08X)\n",
              getRegU32(ctx, 4));
  std::fflush(stdout);
  ::sub_00244B70_0x244b70(rdram, ctx, runtime);
  std::printf("[nfsmw-screen] sub_00244B70: FEAnyMovieScreen creator RETURNED "
              "(v0=0x%08X)\n",
              getRegU32(ctx, 2));
  std::fflush(stdout);
}

void override_sub_0027A3A8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-screen] sub_0027A3A8: MW_LS_Splash screen creator ENTER "
              "(a0=0x%08X)\n",
              getRegU32(ctx, 4));
  std::fflush(stdout);
  ::sub_0027A3A8_0x27a3a8(rdram, ctx, runtime);
  std::printf("[nfsmw-screen] sub_0027A3A8: MW_LS_Splash screen creator "
              "RETURNED (v0=0x%08X)\n",
              getRegU32(ctx, 2));
  std::fflush(stdout);
}

void override_sub_00268380(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-screen] sub_00268380: setting 0x56EB04 = 1 (boot "
              "transition flag)\n");
  std::fflush(stdout);
  ::sub_00268380_0x268380(rdram, ctx, runtime);
}

void override_sub_0026B058(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-flow] sub_0026B058 ENTER: ra=0x%08X sp=0x%08X\n",
              getRegU32(ctx, 31), getRegU32(ctx, 29));
  std::fflush(stdout);
  ::sub_0026B058_0x26b058(rdram, ctx, runtime);
  std::printf("[nfsmw-flow] sub_0026B058 RETURNED: v0=0x%08X pc=0x%08X\n",
              getRegU32(ctx, 2), ctx->pc);
  std::fflush(stdout);
}

void override_sub_0026B278(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-flow] sub_0026B278 ENTER: ra=0x%08X sp=0x%08X a0=0x%08X "
              "a1=0x%08X\n",
              getRegU32(ctx, 31), getRegU32(ctx, 29), getRegU32(ctx, 4),
              getRegU32(ctx, 5));
  std::fflush(stdout);
  ::sub_0026B278_0x26b278(rdram, ctx, runtime);
  std::printf("[nfsmw-flow] sub_0026B278 RETURNED: pc=0x%08X\n", ctx->pc);
  std::fflush(stdout);
}

void override_sub_002A10F0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (ctx->pc == 0u || ctx->pc == 0x002A10F0u) {
    const uint32_t a0 = getRegU32(ctx, 4);
    if (a0 >= 0x00100000u) {
      const uint32_t v68c = readGuest32(rdram, a0 + 0x68Cu);
      const uint32_t v690 = readGuest32(rdram, a0 + 0x690u);
      uint32_t listLen = 0u;
      uint32_t cur = v690;
      while (cur >= 0x00100000u && cur < 0x08000000u && listLen < 64u) {
        ++listLen;
        cur = readGuest32(rdram, cur);
      }
      if (v68c != listLen) {
        std::printf("[nfsmw-diag] sub_002A10F0 MISMATCH: ra=0x%08X a0=0x%08X [68C]=%u listLen=%u [690]=0x%08X [694]=0x%08X\n",
                    getRegU32(ctx, 31), a0, v68c, listLen, v690, readGuest32(rdram, a0 + 0x694u));
        std::fflush(stdout);
      }
    }
  }
  ::sub_002A10F0_0x2a10f0(rdram, ctx, runtime);
}

void override_sub_003174F0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-flow] sub_003174F0 ENTER (enqueuing sub_00317D10 / "
              "BootFE): ra=0x%08X\n",
              getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_003174F0_0x3174f0(rdram, ctx, runtime);
}


// 0x002690A0: split tail function inside 0x00269058..0x002690B8 (callback from 0x001F1ED0)
void override_sub_002690A0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  if (a0 == 0u) {
    ctx->pc = getRegU32(ctx, 31);
    return;
  }
  setRegU32(ctx, 5, 0u);
  ::sub_00269038_0x269038(rdram, ctx, runtime);
}

// 0x004597E0: SNDAEMS_removemodulebank
// Original MIPS loops infinitely via (next - 0x50) != 0 when list is empty or
// bankId is missing (0 - 0x50 == 0xFFFFFFB0 != 0, reading RDRAM[0] == 0).
void override_sub_004597E0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t bankId = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  uint32_t node = readGuest32(rdram, 0x005BEC54u);
  bool found = false;
  uint32_t steps = 0u;
  while (isValidGuestPtr(node) && node >= 0x50u && steps < 256u) {
    const uint32_t bank = node - 0x50u;
    if (readGuest32(rdram, bank + 0x3Cu) == bankId) {
      found = true;
      break;
    }
    node = readGuest32(rdram, bank + 0x50u);
    ++steps;
  }
  if (!found) {
    static int s_missCount = 0;
    if (s_missCount < 8) {
      ++s_missCount;
      std::printf("[nfsmw-sound] SNDAEMS_removemodulebank(0x%08X): bank not in list (head=0x%08X, ra=0x%08X) -> skipping\n",
                  bankId, readGuest32(rdram, 0x005BEC54u), ra);
      std::fflush(stdout);
    }
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }
  static int s_foundLog = 0;
  const uint32_t preHead = readGuest32(rdram, 0x005BEC54u);
  const uint32_t preNext = readGuest32(rdram, node);
  const uint32_t prePrev = readGuest32(rdram, node + 4u);
  ::sub_004597E0_0x4597e0(rdram, ctx, runtime);
  if (s_foundLog < 8) {
    ++s_foundLog;
    const uint32_t postHead = readGuest32(rdram, 0x005BEC54u);
    std::printf("[nfsmw-sound] SNDAEMS_removemodulebank(0x%08X) FOUND #%d: node=0x%08X preHead=0x%08X postHead=0x%08X next=0x%08X prev=0x%08X v0=0x%X ra=0x%08X\n",
                bankId, s_foundLog, node, preHead, postHead, preNext, prePrev, getRegU32(ctx, 2), ra);
    std::fflush(stdout);
  }
  if (preNext == node && readGuest32(rdram, 0x005BEC54u) == node) {
    writeGuest32(rdram, 0x005BEC54u, 0u);
    writeGuest32(rdram, node, 0u);
    writeGuest32(rdram, node + 4u, 0u);
  }
}

void override_sub_00459B08(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_addLog = 0;
  const uint32_t bank = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t head = readGuest32(rdram, 0x005BEC54u);
  const uint32_t node = bank + 0x50u;
  if (s_addLog < 12) {
    ++s_addLog;
    std::printf("[nfsmw-sound] SNDAEMS_addmodulebank #%d: bank=0x%08X node=0x%08X head=0x%08X ra=0x%08X\n",
                s_addLog, bank, node, head, ra);
    std::fflush(stdout);
  }
  ::sub_00459B08_0x459b08(rdram, ctx, runtime);
}

void override_sub_00457E20(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t s0 = getRegU32(ctx, 4);
  if (isValidGuestPtr(s0) && isValidGuestPtr(s0 + 0x10u)) {
    const uint16_t cur = readGuest16(rdram, s0 + 8u);
    const uint16_t maxCount = readGuest16(rdram, s0 + 10u);
    const uint8_t elemSize = readGuest8(rdram, s0 + 2u);
    // Some AEMS templates (e.g. engine banks) store 4 byte indices at +0x08
    // with elemSize==4, causing SNDAEMSI_updaterandomshuffle to interpret
    // 0x0302 (770) as 16-bit array length and corrupt adjacent SndMalloc blocks.
    if (maxCount == 0u || maxCount > 128u || cur >= maxCount ||
        (elemSize != 1u && elemSize != 2u)) {
      const uint32_t val = readGuest32(rdram, s0 + 12u);
      setRegU32(ctx, 2, val);
      ctx->pc = getRegU32(ctx, 31);
      return;
    }
  }
  ::sub_00457E20_0x457e20(rdram, ctx, runtime);
}

void override_sub_00459598(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_cnt = 0;
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t a2 = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t fn28 = isValidGuestPtr(a2 + 0x2Cu) ? readGuest32(rdram, a2 + 0x28u) : 0u;
  ::sub_00459598_0x459598(rdram, ctx, runtime);
  if (s_cnt < 12) {
    ++s_cnt;
    const uint32_t w0 = isValidGuestPtr(fn28 + 16u) ? readGuest32(rdram, fn28 + 0u) : 0u;
    const uint32_t w1 = isValidGuestPtr(fn28 + 16u) ? readGuest32(rdram, fn28 + 4u) : 0u;
    const uint32_t w2 = isValidGuestPtr(fn28 + 16u) ? readGuest32(rdram, fn28 + 8u) : 0u;
    const uint32_t w3 = isValidGuestPtr(fn28 + 16u) ? readGuest32(rdram, fn28 + 12u) : 0u;
    std::printf("[nfsmw-sound] CreateModuleInstance #%d: a0=0x%08X a1=0x%08X s2=0x%08X fn28=0x%08X words=(%08X,%08X,%08X,%08X) head5BEC50=0x%08X v0=0x%08X ra=0x%08X\n",
                s_cnt, a0, a1, a2, fn28, w0, w1, w2, w3, readGuest32(rdram, 0x005BEC50u), getRegU32(ctx, 2), ra);
    std::fflush(stdout);
  }
}

// 0x001A7BB8: EAXAemsManager::RemoveAEMSBank (tail-jumps to 0x004597E0)
void override_sub_001A7BB8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t mgr = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t obj = isValidGuestPtr(mgr) ? readGuest32(rdram, mgr + 0x118u) : 0u;
  const uint32_t bankId = isValidGuestPtr(obj) ? readGuest32(rdram, obj + 0x34u) : 0xFFFFFFFFu;
  if (bankId == 0xFFFFFFFFu) {
    ctx->pc = ra;
    return;
  }
  setRegU32(ctx, 4, bankId);
  override_sub_004597E0(rdram, ctx, runtime);
}

void override_sub_00317D10(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-flow] sub_00317D10 ENTER (BootFE transition executing!): "
              "ra=0x%08X sp=0x%08X\n",
              getRegU32(ctx, 31), getRegU32(ctx, 29));
  std::fflush(stdout);
  ::sub_00317D10_0x317d10(rdram, ctx, runtime);
  std::printf("[nfsmw-flow] sub_00317D10 FINISHED: v0=0x%08X pc=0x%08X\n",
              getRegU32(ctx, 2), ctx->pc);
  std::fflush(stdout);
}

void override_sub_00316058(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-flow] sub_00316058 (InGame Enter) ENTER: a0=0x%08X ra=0x%08X\n",
              getRegU32(ctx, 4), getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_00316058_0x316058(rdram, ctx, runtime);
}

void override_sub_00316298(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-flow] sub_00316298 (LoadInGame) ENTER: ra=0x%08X\n",
              getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_00316298_0x316298(rdram, ctx, runtime);
  std::printf("[nfsmw-flow] sub_00316298 (LoadInGame) EXIT: pc=0x%08X\n",
              ctx->pc);
  std::fflush(stdout);
}

void override_sub_003164D0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-flow] sub_003164D0 (InGame Ready) ENTER: ra=0x%08X\n",
              getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_003164D0_0x3164d0(rdram, ctx, runtime);
}

static uint32_t g_qgAudioLoading = 99;
static uint32_t g_qgModelsLoading = 99;
static uint32_t g_qgTrackLoading = 99;

void override_sub_002B2978(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  ::sub_002B2978_0x2b2978(rdram, ctx, runtime);
  g_qgAudioLoading = getRegU32(ctx, 2);
}

void override_sub_002B2A70(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  ::sub_002B2A70_0x2b2a70(rdram, ctx, runtime);
  g_qgModelsLoading = getRegU32(ctx, 2);
}

void override_sub_003D7C30(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  ::sub_003D7C30_0x3d7c30(rdram, ctx, runtime);
  g_qgTrackLoading = getRegU32(ctx, 2);
}

void override_sub_0046CB80(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_tagCalls = 0;
  static uint32_t s_lastS0 = 0;
  static int s_warned = 0;
  const uint32_t s0 = getRegU32(ctx, 4);
  const uint32_t ptr = isValidGuestPtr(s0) ? readGuest32(rdram, s0) : 0u;
  if (s0 == s_lastS0) {
    ++s_tagCalls;
    if (s_tagCalls >= 256u) {
      if (s_warned < 8) {
        ++s_warned;
        const uint8_t b0 = isValidGuestPtr(ptr) ? rdram[ptr] : 0xFFu;
        const uint8_t b1 = isValidGuestPtr(ptr + 1u) ? rdram[ptr + 1u] : 0xFFu;
        std::printf("[nfsmw-sound] SNDI_gettag RUNAWAY #%d: s0=0x%08X ptr=0x%08X bytes=%02X,%02X ra=0x%08X -> forcing end-of-tags (0)\n",
                    s_warned, s0, ptr, b0, b1, getRegU32(ctx, 31));
        std::fflush(stdout);
      }
      s_tagCalls = 0;
      setReturnU32(ctx, 0u);
      ctx->pc = getRegU32(ctx, 31);
      return;
    }
  } else {
    s_lastS0 = s0;
    s_tagCalls = 1;
  }
  ::sub_0046CB80_0x46cb80(rdram, ctx, runtime);
}

void override_sub_00488160(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0;
  ++s_cnt;
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  if (isValidGuestPtr(a0)) {
    const uint32_t clsData = readGuest32(rdram, a0);
    if (isValidGuestPtr(clsData)) {
      uint32_t node = readGuest32(rdram, clsData);
      uint32_t visited[64];
      uint32_t n = 0;
      uint32_t prev = 0;
      while (node && isValidGuestPtr(node) && n < 64u) {
        bool dup = false;
        for (uint32_t k = 0; k < n; ++k) {
          if (visited[k] == node) {
            dup = true;
            break;
          }
        }
        if (dup) {
          std::printf("[nfsmw-sound] CreateInstance CYCLE DETECTED #%u: ra=0x%08X cls=0x%08X name=0x%08X dupNode=0x%08X prev=0x%08X len=%u fn=0x%08X -> breaking cycle\n",
                      s_cnt, ra, a0, a1, node, prev, n, readGuest32(rdram, node + 8u));
          std::fflush(stdout);
          if (prev && isValidGuestPtr(prev)) {
            writeGuest32(rdram, prev, 0u);
          }
          break;
        }
        visited[n++] = node;
        prev = node;
        node = readGuest32(rdram, node);
      }
    }
  }
  ::sub_00488160_0x488160(rdram, ctx, runtime);
  if (s_cnt <= 5) {
    std::printf("[nfsmw-sound] CreateInstance #%u: ra=0x%08X cls=0x%08X name=0x%08X v0=0x%X\n",
                s_cnt, ra, a0, a1, getRegU32(ctx, 2));
    std::fflush(stdout);
  }
}

void override_sub_001E6658(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static int s_cnt = 0;
  ++s_cnt;
  const uint32_t obj = getRegU32(ctx, 4);
  const int32_t sample = static_cast<int32_t>(getRegU32(ctx, 5));
  const int32_t count = isValidGuestPtr(obj + 0x10u) ? static_cast<int32_t>(readGuest32(rdram, obj + 0x10u)) : -1;
  const uint32_t arr = isValidGuestPtr(obj + 0x20u) ? readGuest32(rdram, obj + 0x20u) : 0u;
  const uint32_t stepBits = isValidGuestPtr(obj + 0x28u) ? readGuest32(rdram, obj + 0x28u) : 0u;
  float stepF = 0.0f;
  std::memcpy(&stepF, &stepBits, sizeof(float));
  if (s_cnt <= 8 || stepBits == 0u || count <= 0 || !isValidGuestPtr(arr)) {
    const int32_t a0 = (arr && isValidGuestPtr(arr)) ? static_cast<int32_t>(readGuest32(rdram, arr)) : -1;
    const int32_t an = (arr && count > 0 && isValidGuestPtr(arr + static_cast<uint32_t>(count) * 4u))
                           ? static_cast<int32_t>(readGuest32(rdram, arr + static_cast<uint32_t>(count) * 4u))
                           : -1;
    std::printf("[nfsmw-sound] SampleToCycle #%d: obj=0x%08X sample=%d count=%d arr=0x%08X step=%.4f (0x%08X) a[0]=%d a[n]=%d ra=0x%08X\n",
                s_cnt, obj, sample, count, arr, stepF, stepBits, a0, an, getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_001E6658_0x1e6658(rdram, ctx, runtime);
}

void override_sub_002EB468(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0;
  ++s_cnt;
  const uint32_t g53E1CC = readGuest32(rdram, 0x0053E1CCu);
  if (s_cnt <= 5) {
    std::printf("[nfsmw-flow] sub_002EB468 #%u ENTER: a0=0x%08X g53E1CC=0x%08X\n",
                s_cnt, getRegU32(ctx, 4), g53E1CC);
    std::fflush(stdout);
  }
  ::sub_002EB468_0x2eb468(rdram, ctx, runtime);
  if (s_cnt <= 5) {
    std::printf("[nfsmw-flow] sub_002EB468 #%u EXIT\n", s_cnt);
    std::fflush(stdout);
  }
}

void override_sub_001A4DA0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0;
  ++s_cnt;
  const uint32_t listBegin = readGuest32(rdram, 0x0053FF70u);
  const uint32_t listCount = readGuest32(rdram, 0x0053FF78u);
  if (s_cnt <= 5) {
    std::printf("[nfsmw-flow] EAXSound::CommitAssets #%u ENTER: L=[0x%08X,%u]\n",
                s_cnt, listBegin, listCount);
    std::fflush(stdout);
  }
  ::sub_001A4DA0_0x1a4da0(rdram, ctx, runtime);
  if (s_cnt <= 5) {
    std::printf("[nfsmw-flow] EAXSound::CommitAssets #%u EXIT\n", s_cnt);
    std::fflush(stdout);
  }
}

void override_sub_0039E388(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0;
  ++s_cnt;
  const uint32_t qgThis = getRegU32(ctx, 4);
  const uint32_t qgState =
      (qgThis && isValidGuestPtr(qgThis + 0x13Cu))
          ? readGuest32(rdram, qgThis + 0x13Cu)
          : 0xFFFFFFFFu;
  ::sub_0039E388_0x39e388(rdram, ctx, runtime);
  g_inQuickGame = true;
  const uint32_t ret = getRegU32(ctx, 2);
  if (s_cnt <= 6 || (s_cnt % 120) == 0) {
    const uint32_t listBegin = readGuest32(rdram, 0x00574E78u);
    const uint32_t listCount = readGuest32(rdram, 0x00574E80u);
    const uint32_t list6Begin = readGuest32(rdram, 0x00576008u);
    const uint32_t list6Count = readGuest32(rdram, 0x00576010u);
    std::printf("[nfsmw-flow] QuickGame::IsStateDone #%u: qgState=%u v0=%u (audio=%u models=%u track=%u) L2=[0x%08X,%u] L6=[0x%08X,%u]\n",
                s_cnt, qgState, ret, g_qgAudioLoading, g_qgModelsLoading, g_qgTrackLoading,
                listBegin, listCount, list6Begin, list6Count);
    if (ret == 0 && qgState == 2 && listBegin && isValidGuestPtr(listBegin) && listCount > 0 && listCount <= 32) {
      for (uint32_t i = 0; i < listCount; ++i) {
        const uint32_t elem = readGuest32(rdram, listBegin + i * 4u);
        const uint32_t ilist = (elem && isValidGuestPtr(elem)) ? readGuest32(rdram, elem) : 0u;
        R5900Context tmp = *ctx;
        setRegU32(&tmp, 4, ilist);
        setRegU32(&tmp, 5, 0x002CEC20u);
        tmp.pc = 0x002A5510u;
        uint32_t iface = 0, fn = 0, hsim = 0, conn8 = 0xDEAD, connFn = 0;
        if (ilist) {
          ::sub_002A5510_0x2a5510(rdram, &tmp, runtime);
          iface = getRegU32(&tmp, 2);
          if (iface && isValidGuestPtr(iface + 0xB4u)) {
            const uint32_t vt = readGuest32(rdram, iface + 4u);
            int32_t adj = 0;
            if (vt && isValidGuestPtr(vt + 0x18u)) {
              adj = static_cast<int16_t>(readGuest16(rdram, vt + 0x10u));
              fn = readGuest32(rdram, vt + 0x14u);
            }
            const uint32_t thisAdj = iface + static_cast<uint32_t>(adj);
            if (isValidGuestPtr(thisAdj + 0xB4u)) {
              hsim = readGuest32(rdram, thisAdj + 0xB0u);
              if (hsim && isValidGuestPtr(hsim + 0x10u)) {
                conn8 = readGuest32(rdram, hsim + 8u);
                const uint32_t cvt = readGuest32(rdram, hsim + 0x0Cu);
                if (cvt && isValidGuestPtr(cvt + 0x20u)) {
                  connFn = readGuest32(rdram, cvt + 0x1Cu);
                }
              }
            }
          }
        }
        const uint32_t g53E1CC = readGuest32(rdram, 0x0053E1CCu);
        const uint32_t h14 = (hsim && isValidGuestPtr(hsim + 0x24u)) ? readGuest32(rdram, hsim + 0x14u) : 0u;
        const uint32_t h20 = (hsim && isValidGuestPtr(hsim + 0x24u)) ? readGuest32(rdram, hsim + 0x20u) : 0u;
        const uint32_t o23c = (h20 && isValidGuestPtr(h20 + 0x240u)) ? readGuest32(rdram, h20 + 0x23Cu) : 0xDEADu;
        std::printf("  [L2 #%u] elem=0x%08X iface=0x%08X hsim=0x%08X conn8=0x%X h14=0x%X h20=0x%08X o23c=0x%X g53E1CC=%u\n",
                    i, elem, iface, hsim, conn8, h14, h20, o23c, g53E1CC);
      }
    }
    std::fflush(stdout);
  }
}

void override_sub_00316E58(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0;
  ++s_cnt;
  if (s_cnt <= 5 || (s_cnt % 120) == 0) {
    const uint32_t simPtr = readGuest32(rdram, 0x005B3174u);
    const uint32_t simState =
        (simPtr && isValidGuestPtr(simPtr + 0x34u))
            ? readGuest32(rdram, simPtr + 0x34u)
            : 0xFFFFFFFFu;
    std::printf("[nfsmw-flow] sub_00316E58 #%u: simPtr=0x%08X simState=%u\n",
                s_cnt, simPtr, simState);
    std::fflush(stdout);
  }
  ::sub_00316E58_0x316e58(rdram, ctx, runtime);
}

void override_sub_00316EB8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t cFEng = readGuest32(rdram, 0x0056DF1Cu);
  const uint32_t targetStrPtr = readGuest32(rdram, 0x00573DC4u);
  const char *targetStr = (targetStrPtr && isValidGuestPtr(targetStrPtr))
                              ? reinterpret_cast<const char *>(rdram + targetStrPtr)
                              : "(null)";
  std::printf("[nfsmw-flow] sub_00316EB8 (StartRace) ENTER: ra=0x%08X cFEng=0x%08X 573DC4='%s' (0x%08X)\n",
              getRegU32(ctx, 31), cFEng, targetStr, targetStrPtr);
  if (cFEng && isValidGuestPtr(cFEng)) {
    const uint32_t fengEngine = readGuest32(rdram, cFEng);
    if (fengEngine && isValidGuestPtr(fengEngine + 0xE8u)) {
      uint32_t pkg = readGuest32(rdram, fengEngine + 0xE8u + 8u);
      int idx = 0;
      while (pkg && isValidGuestPtr(pkg + 0x30u) && idx < 16) {
        const uint32_t namePtr = readGuest32(rdram, pkg + 0x0Cu);
        const uint32_t ctrl = readGuest32(rdram, pkg + 0x2Cu);
        const char *name = (namePtr && isValidGuestPtr(namePtr))
                               ? reinterpret_cast<const char *>(rdram + namePtr)
                               : "(null)";
        std::printf("  [feng-pkg #%d] pkg=0x%08X name='%s' ctrl=0x%08X\n",
                    idx, pkg, name, ctrl);
        pkg = readGuest32(rdram, pkg + 4u);
        ++idx;
      }
    }
  }
  std::fflush(stdout);
  ::sub_00316EB8_0x316eb8(rdram, ctx, runtime);
  std::printf("[nfsmw-flow] sub_00316EB8 (StartRace) EXIT: pc=0x%08X\n",
              ctx->pc);
  std::fflush(stdout);
}

void override_sub_00243480(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_popCnt = 0;
  if (++s_popCnt <= 30) {
    const uint32_t pkgPtr = getRegU32(ctx, 4);
    const char *pkgName = (pkgPtr && isValidGuestPtr(pkgPtr))
                              ? reinterpret_cast<const char *>(rdram + pkgPtr)
                              : "(null)";
    std::printf("[nfsmw-screen] QueuePackagePop #%u: pkg='%s' (0x%08X) a1=%u ra=0x%08X\n",
                s_popCnt, pkgName, pkgPtr, getRegU32(ctx, 5), getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_00243480_0x243480(rdram, ctx, runtime);
}

// 0x001E7A08, 0x001EB890, 0x001EBA40: MixMap/SoundBank init & updates now run
// natively (MAPOUTPUT.mxb is genuine Little-Endian; stubbing 0x1E7A08 caused
// uninitialized +0x8C/+0x130 state in sub_001E80B8 / sub_001E8710).

void override_sub_002444D8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf("[nfsmw-screen] sub_002444D8 ENTER "
              "(cFrontEndManager::PopNextScreen): this=0x%08X ra=0x%08X\n",
              getRegU32(ctx, 4), getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_002444D8_0x2444d8(rdram, ctx, runtime);
  std::printf("[nfsmw-screen] sub_002444D8 RETURNED: v0=0x%08X\n",
              getRegU32(ctx, 2));
  std::fflush(stdout);
}

void override_sub_00267948(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t bootFlowMgr = getRegU32(ctx, 4);
  const uint32_t scrNamePtr = getRegU32(ctx, 5);
  const char *scrName = (scrNamePtr && isValidGuestPtr(scrNamePtr))
                            ? reinterpret_cast<const char *>(rdram + scrNamePtr)
                            : "(null)";
  std::printf("[nfsmw-screen] sub_00267948 ENTER (BootFlow::JumpToScreen): "
              "queue=0x%08X screen='%s' ra=0x%08X\n",
              bootFlowMgr, scrName, getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_00267948_0x267948(rdram, ctx, runtime);
  std::printf("[nfsmw-screen] sub_00267948 RETURNED: v0=0x%08X\n",
              getRegU32(ctx, 2));
  std::fflush(stdout);
}

void override_sub_00267A18(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t bootFlowMgr = getRegU32(ctx, 4);
  const uint32_t mask = getRegU32(ctx, 5);
  const uint32_t curScr = (bootFlowMgr && isValidGuestPtr(bootFlowMgr))
                              ? readGuest32(rdram, bootFlowMgr + 8u)
                              : 0;
  const uint32_t curNamePtr =
      (curScr && isValidGuestPtr(curScr)) ? readGuest32(rdram, curScr + 8u) : 0;
  const char *curName = (curNamePtr && isValidGuestPtr(curNamePtr))
                            ? reinterpret_cast<const char *>(rdram + curNamePtr)
                            : "(null)";

  std::printf("[nfsmw-screen] sub_00267A18 ENTER "
              "(BootFlow::ChangeToNextBootFlowScreen): mgr=0x%08X mask=0x%08X "
              "curScreen='%s' ra=0x%08X\n",
              bootFlowMgr, mask, curName, getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_00267A18_0x267a18(rdram, ctx, runtime);

  const uint32_t nextScr = (bootFlowMgr && isValidGuestPtr(bootFlowMgr))
                               ? readGuest32(rdram, bootFlowMgr + 8u)
                               : 0;
  const uint32_t nextNamePtr = (nextScr && isValidGuestPtr(nextScr))
                                   ? readGuest32(rdram, nextScr + 8u)
                                   : 0;
  const char *nextName =
      (nextNamePtr && isValidGuestPtr(nextNamePtr))
          ? reinterpret_cast<const char *>(rdram + nextNamePtr)
          : "(null)";

  std::printf("[nfsmw-screen] sub_00267A18 RETURNED: newScreen='%s' (0x%08X)\n",
              nextName, nextScr);
  std::fflush(stdout);
}



void override_sub_00243368(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t called_pc = ctx->pc;
  const uint32_t scr_name_ptr = getRegU32(ctx, 5); // a1 = screen name string
  const char *scr_name =
      (scr_name_ptr && isValidGuestPtr(scr_name_ptr))
          ? reinterpret_cast<const char *>(rdram + scr_name_ptr)
          : "(null)";
  const uint32_t original_ra = getRegU32(ctx, 31);
  const uint32_t original_sp = getRegU32(ctx, 29);
  const uint32_t fe_this = getRegU32(ctx, 4);

  std::printf("[nfsmw-screen] PushScreen ENTER (pc=0x%08X): this=0x%08X "
              "screen='%s' (0x%08X) ra=0x%08X sp=0x%08X\n",
              called_pc, fe_this, scr_name, scr_name_ptr, original_ra,
              original_sp);
  std::fflush(stdout);

  // Check PC skip-list for PS2-specific screens that have no assets or are
  // unneeded on PC
  const bool is_mc_bootup =
      (scr_name && std::strcmp(scr_name, "MC_Bootup.fng") == 0);
  const bool is_lang_select =
      (scr_name && std::strcmp(scr_name, "LS_LangSelect.fng") == 0);
  const bool is_ea_logo =
      (scr_name && std::strcmp(scr_name, "LS_EAlogo.fng") == 0);
  const bool is_psa = (scr_name && std::strcmp(scr_name, "LS_PSA.fng") == 0);
  const bool is_attract =
      (scr_name && std::strcmp(scr_name, "MW_LS_AttractFMV.fng") == 0);
  const bool is_mc_main =
      (scr_name && std::strcmp(scr_name, "MC_Main.fng") == 0);

  static int s_boot_skip_depth = 0;
  if (!g_mainMenuReached && s_boot_skip_depth < 8 &&
      (is_mc_bootup || is_lang_select || is_ea_logo || is_psa || is_attract ||
       is_mc_main)) {
    s_boot_skip_depth++;

    std::printf("[nfsmw-screen] SKIPPING '%s' (depth=%d) for PC port -> "
                "advancing BootFlow via sub_00267A18\n",
                scr_name, s_boot_skip_depth);
    std::fflush(stdout);

    uint32_t bootFlowMgr = readGuest32(rdram, 0x0056E85Cu);
    if (!isValidGuestPtr(bootFlowMgr)) {
      bootFlowMgr = readGuest32(rdram, 0x0056E810u);
    }

    if (isValidGuestPtr(bootFlowMgr)) {
      setRegU32(ctx, 4, bootFlowMgr);
      setRegU32(ctx, 5, 0xFFu); // mask
      setRegU32(ctx, 31, original_ra);
      ::sub_00267A18_0x267a18(rdram, ctx, runtime);

      std::printf(
          "[nfsmw-screen] BootFlow advanced! flowState=%u queue=0x%08X\n",
          readGuest32(rdram, 0x00573E50u), readGuest32(rdram, 0x0056E85Cu));
      std::fflush(stdout);
    } else {
      std::printf("[nfsmw-screen] WARNING: bootFlowMgr is NULL "
                  "(0x0056E85C=0x%08X), cannot advance!\n",
                  bootFlowMgr);
      std::fflush(stdout);
    }

    s_boot_skip_depth--;

    // Return success (1) without executing original PushScreen
    setRegU32(ctx, 2, 1u);
    setRegU32(ctx, 31, original_ra);
    setRegU32(ctx, 29, original_sp);
    ctx->pc = original_ra;
    return;
  }

  if (called_pc == 0x00243560u) {
    ::sub_00243560_0x243560(rdram, ctx, runtime);
  } else {
    ::sub_00243368_0x243368(rdram, ctx, runtime);
  }
  std::printf("[nfsmw-screen] PushScreen (pc=0x%08X) RETURNED: v0=0x%08X\n",
              called_pc, getRegU32(ctx, 2));
  std::fflush(stdout);
}

void override_sub_00244608(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_feUpdateCount = 0;
  static uint32_t s_lastFlowState = 0xFFFFFFFFu;
  s_feUpdateCount++;
  const uint32_t fe_mgr = getRegU32(ctx, 4); // a0 = this
  const uint32_t flow_state = readGuest32(rdram, 0x00573E50u);

  // flowState=3 is the normal BOOT_SCREENS state (displaying splash / press
  // START). In the original game, user pressing START or timeout calls
  // sub_0026B278, which transitions into MainMenu. We DO NOT auto-advance here
  // immediately, allowing the Most Wanted splash screen to render and animate!
  // Auto-advancing here was causing a black screen by tearing down the screen
  // queue before the splash could even display.

  if (s_feUpdateCount <= 10 || s_feUpdateCount % 30 == 0 ||
      flow_state != s_lastFlowState) {
    s_lastFlowState = flow_state;
    const uint32_t flag_47d4 = readGuest32(rdram, 0x005747D4u);
    const uint32_t queue_ptr = readGuest32(rdram, 0x0056E85Cu);
    const uint32_t scr0 = (fe_mgr && isValidGuestPtr(fe_mgr))
                              ? readGuest32(rdram, fe_mgr + 0u)
                              : 0;
    const uint32_t scr1 = (fe_mgr && isValidGuestPtr(fe_mgr))
                              ? readGuest32(rdram, fe_mgr + 4u)
                              : 0;
    const uint32_t scr2 = (fe_mgr && isValidGuestPtr(fe_mgr))
                              ? readGuest32(rdram, fe_mgr + 8u)
                              : 0;
    const uint32_t f40 = (fe_mgr && isValidGuestPtr(fe_mgr))
                             ? readGuest32(rdram, fe_mgr + 0x40u)
                             : 0;
    const uint32_t f44 = (fe_mgr && isValidGuestPtr(fe_mgr))
                             ? readGuest32(rdram, fe_mgr + 0x44u)
                             : 0;
    std::printf("[nfsmw-fe] FE::Update #%u: fe=0x%08X flowState=%u 47D4=%u "
                "queue=0x%08X scr=[0x%08X, 0x%08X, 0x%08X] f40=%u f44=%d\n",
                s_feUpdateCount, fe_mgr, flow_state, flag_47d4, queue_ptr, scr0,
                scr1, scr2, f40, static_cast<int32_t>(f44));
    std::fflush(stdout);
  }
  ::sub_00244608_0x244608(rdram, ctx, runtime);
}

// 0x003138D8: DispatchChunk
void override_sub_003138D8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (isDiagEnabled()) {
    const uint32_t chunkPtr = getRegU32(ctx, 4);
    const uint32_t ra = getRegU32(ctx, 31);
    if (isValidGuestPtr(chunkPtr)) {
      const uint32_t chunkId = readGuest32(rdram, chunkPtr);
      const uint32_t chunkSize = readGuest32(rdram, chunkPtr + 4u);
      if (chunkId == 0x00030203u || chunkId == 0x00030210u ||
          (chunkId & 0xFFFF0000u) == 0x00030000u) {
        NFSMW_LOG("[nfsmw-chunk] DispatchChunk: chunk=0x%08X id=0x%08X size=%u "
                  "ra=0x%08X\n",
                  chunkPtr, chunkId, chunkSize, ra);
      }
    }
  }
  ::sub_003138D8_0x3138d8(rdram, ctx, runtime);
}

// 0x0027BC38: FNG chunk loader handler
void override_sub_0027BC38(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (isDiagEnabled()) {
    const uint32_t chunkPtr = getRegU32(ctx, 4);
    const uint32_t ra = getRegU32(ctx, 31);
    const uint32_t chunkId =
        isValidGuestPtr(chunkPtr) ? readGuest32(rdram, chunkPtr) : 0u;
    const uint32_t chunkSize =
        isValidGuestPtr(chunkPtr) ? readGuest32(rdram, chunkPtr + 4u) : 0u;
    NFSMW_LOG("[nfsmw-fng] sub_0027BC38 ENTER (FNG Chunk Loader): chunk=0x%08X "
              "id=0x%08X size=%u ra=0x%08X\n",
              chunkPtr, chunkId, chunkSize, ra);
  }
  static const bool s_perf = isPerfEnabled();
  {
    EeScopedTimer _tm(s_eePerf.fngChunkUs, s_perf);
    ::sub_0027BC38_0x27bc38(rdram, ctx, runtime);
  }
  if (isDiagEnabled()) {
    NFSMW_LOG("[nfsmw-fng] sub_0027BC38 DONE: v0=0x%08X listHead=0x%08X\n",
              getRegU32(ctx, 2), readGuest32(rdram, 0x0056FACCu));
  }
}

// 0x0027BAE8: FNG package registration in *(0x0056FACC)
void override_sub_0027BAE8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (isDiagEnabled()) {
    const uint32_t a0 = getRegU32(ctx, 4);
    const uint32_t a1 = getRegU32(ctx, 5);
    const uint32_t a2 = getRegU32(ctx, 6);
    const uint32_t ra = getRegU32(ctx, 31);
    const char *pkgName = "<unknown>";
    if (isValidGuestPtr(a1)) {
      const uint32_t cid = readGuest32(rdram, a1);
      if (cid == 0x00030203u && isValidGuestPtr(a1 + 8u + 0x28u)) {
        pkgName =
            reinterpret_cast<const char *>(getGuestPtr(rdram, a1 + 8u + 0x28u));
      } else {
        for (uint32_t off = 8; off <= 96; off += 4) {
          if (isValidGuestPtr(a1 + off)) {
            const char *s =
                reinterpret_cast<const char *>(getGuestPtr(rdram, a1 + off));
            if (s && std::strstr(s, ".fng")) {
              pkgName = s;
              break;
            }
          }
        }
      }
    }
    NFSMW_LOG("[nfsmw-fng] sub_0027BAE8 ENTER (RegisterFngPackage): a0=0x%08X "
              "chunk=0x%08X pkg='%s' a2=0x%08X ra=0x%08X listHead=0x%08X\n",
              a0, a1, pkgName, a2, ra, readGuest32(rdram, 0x0056FACCu));
  }
  ::sub_0027BAE8_0x27bae8(rdram, ctx, runtime);
  if (isDiagEnabled()) {
    NFSMW_LOG("[nfsmw-fng] sub_0027BAE8 DONE: v0=0x%08X newListHead=0x%08X\n",
              getRegU32(ctx, 2), readGuest32(rdram, 0x0056FACCu));
  }
}

// 0x0027B838: FindLoadedFng in *(0x0056FACC)
void override_sub_0027B838(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  const char *nameA1 =
      isValidGuestPtr(a1)
          ? reinterpret_cast<const char *>(getGuestPtr(rdram, a1))
          : "<null>";
  const char *nameA0 =
      isValidGuestPtr(a0)
          ? reinterpret_cast<const char *>(getGuestPtr(rdram, a0))
          : "<null>";
  NFSMW_LOG("[nfsmw-fng] sub_0027B838 ENTER (FindLoadedFng): a0=0x%08X "
            "('%s') a1=0x%08X ('%s') listHead=0x%08X ra=0x%08X\n",
            a0, nameA0, a1, nameA1, readGuest32(rdram, 0x0056FACCu), ra);
  ::sub_0027B838_0x27b838(rdram, ctx, runtime);
  if (ctx->pc != ra) {
    return;
  }
  uint32_t found = getRegU32(ctx, 2);

  if (found == 0 || isDiagEnabled()) {
    const uint32_t listHead = readGuest32(rdram, 0x0056FACCu);
    if (isValidGuestPtr(listHead)) {
      uint32_t cur = readGuest32(rdram, listHead);
      int node_idx = 0;
      uint32_t any_valid_pkg = 0;
      while (isValidGuestPtr(cur) && cur != listHead && node_idx < 64) {
        const uint32_t pkgObj = readGuest32(rdram, cur + 0x10u);
        const uint32_t pkgChunk = readGuest32(rdram, cur + 0x14u);
        const char *curPkgName = "<unknown>";
        if (isValidGuestPtr(pkgObj) && isValidGuestPtr(pkgObj + 0x28u)) {
          curPkgName =
              reinterpret_cast<const char *>(getGuestPtr(rdram, pkgObj + 0x28u));
          if (any_valid_pkg == 0)
            any_valid_pkg = pkgObj;
        }
        NFSMW_LOG("[nfsmw-fng]   List node #%d: cur=0x%08X pkg=0x%08X "
                  "chunk=0x%08X name='%s'\n",
                  node_idx, cur, pkgObj, pkgChunk, curPkgName);

        if (nameA1 && curPkgName) {
          const bool match_direct = (std::strcmp(nameA1, curPkgName) == 0);
          const bool match_splash =
              ((std::strcmp(nameA1, "MW_LS_Splash.fng") == 0 ||
                std::strcmp(nameA1, "WS_MW_LS_Splash.fng") == 0) &&
               (std::strcmp(curPkgName, "WS_MW_LS_Splash.fng") == 0 ||
                std::strcmp(curPkgName, "MW_LS_Splash.fng") == 0));
          if (match_direct || match_splash) {
            found = pkgObj;
            setRegU32(ctx, 2, found);
            NFSMW_LOG("[nfsmw-fng] FindLoadedFng MATCHED '%s' -> returning "
                      "pkg=0x%08X!\n",
                      curPkgName, found);
            break;
          }
        }
        cur = readGuest32(rdram, cur);
        node_idx++;
      }

      if (found == 0 && nameA1 &&
          (std::strcmp(nameA1, "MW_LS_Splash.fng") == 0 ||
           std::strcmp(nameA1, "WS_MW_LS_Splash.fng") == 0)) {
        if (any_valid_pkg != 0) {
          NFSMW_LOG("[nfsmw-fng] WARNING: Splash FNG not found in list -> "
                    "substituting with loaded package 0x%08X\n",
                    any_valid_pkg);
          found = any_valid_pkg;
          setRegU32(ctx, 2, found);
        }
      }
    }
  }

  NFSMW_LOG("[nfsmw-fng] sub_0027B838 DONE: found=0x%08X\n", found);
}

// Temporary HUD diagnostic observers
void override_sub_002961D8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);
void override_sub_00243680(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t cfeng = getRegU32(ctx, 4);
  const uint32_t fngPtr = getRegU32(ctx, 5);
  const uint32_t prio = getRegU32(ctx, 6) & 0xFFu;
  const char *fngName = isValidGuestPtr(fngPtr)
      ? reinterpret_cast<const char *>(getGuestPtr(rdram, fngPtr))
      : "(null)";
  std::printf("[nfsmw-hud] cFEng::PushNoControlPackage: cfeng=0x%08X fng='%s' prio=%u ra=0x%08X\n",
              cfeng, fngName, prio, getRegU32(ctx, 31));
  std::fflush(stdout);
  setRegU32(ctx, 4, readGuest32(rdram, cfeng));
  setRegU32(ctx, 6, prio);
  setRegU32(ctx, 7, 0u);
  override_sub_002961D8(rdram, ctx, runtime);
}

void override_sub_00395E18(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t self = getRegU32(ctx, 4);
  const uint32_t hudType = getRegU32(ctx, 5);
  const int32_t joyPort = isValidGuestPtr(self)
      ? static_cast<int32_t>(readGuest32(rdram, self + 0xF0u))
      : -999;
  std::printf("[nfsmw-hud] LocalPlayer::SetHud ENTER: this=0x%08X type=%u joyPort=%d ra=0x%08X\n",
              self, hudType, joyPort, getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_00395E18_0x395e18(rdram, ctx, runtime);
}

void override_sub_0025B498(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t f0 = getRegU32(ctx, 4);
  const uint32_t hudType = getRegU32(ctx, 5);
  const uint32_t fngPtr = getRegU32(ctx, 6);
  const char *fngName = isValidGuestPtr(fngPtr)
      ? reinterpret_cast<const char *>(getGuestPtr(rdram, fngPtr))
      : "(null)";
  std::printf("[nfsmw-hud] FEngHud::FEngHud ENTER: this=0x%08X type=%u fng='%s' player=0x%08X ra=0x%08X\n",
              f0, hudType, fngName, getRegU32(ctx, 7), getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_0025B498_0x25b498(rdram, ctx, runtime);
}

void override_sub_00396590(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cntZero = 0u;
  static uint32_t s_cntNonZero = 0u;
  const uint32_t self = getRegU32(ctx, 4);
  const uint32_t hudPtr = isValidGuestPtr(self) ? readGuest32(rdram, self + 0xFCu) : 0u;
  if ((hudPtr == 0u && s_cntZero < 2u) || (hudPtr != 0u && s_cntNonZero < 5u)) {
    if (hudPtr == 0u) ++s_cntZero; else ++s_cntNonZero;
    std::printf("[nfsmw-hud] LocalPlayer::UpdateHud: this=0x%08X hud=0x%08X\n",
                self, hudPtr);
    std::fflush(stdout);
  }
  ::sub_00396590_0x396590(rdram, ctx, runtime);
}

void override_sub_0025C0D0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0u;
  if (s_cnt < 5u) {
    ++s_cnt;
    std::printf("[nfsmw-hud] FEngHud::Update #%u: this=0x%08X\n",
                s_cnt, getRegU32(ctx, 4));
    std::fflush(stdout);
  }
  ::sub_0025C0D0_0x25c0d0(rdram, ctx, runtime);
}

void override_sub_0025D428(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cnt = 0u;
  if (s_cnt < 10u) {
    ++s_cnt;
    std::printf("[nfsmw-hud] FEngHud::SetHudFeatures #%u: this=0x%08X features=0x%08X ra=0x%08X\n",
                s_cnt, getRegU32(ctx, 4), getRegU32(ctx, 5), getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_0025D428_0x25d428(rdram, ctx, runtime);
}

void override_sub_002978C8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cntFs6 = 0u;
  if (readGuest32(rdram, 0x00573E50u) == 6u && s_cntFs6 < 5u) {
    ++s_cntFs6;
    std::printf("[nfsmw-hud] FEngine::Render (flowState=6) #%u: this=0x%08X\n",
                s_cntFs6, getRegU32(ctx, 4));
    std::fflush(stdout);
  }
  ::sub_002978C8_0x2978c8(rdram, ctx, runtime);
}

void override_sub_00279DE8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cntFs6 = 0u;
  if (readGuest32(rdram, 0x00573E50u) == 6u && s_cntFs6 < 10u) {
    ++s_cntFs6;
    std::printf("[nfsmw-hud] cFEngRender::AddToRenderList (flowState=6) #%u: a0=0x%08X a1=0x%08X a2=0x%08X\n",
                s_cntFs6, getRegU32(ctx, 4), getRegU32(ctx, 5), getRegU32(ctx, 6));
    std::fflush(stdout);
  }
  ::sub_00279DE8_0x279de8(rdram, ctx, runtime);
}

void override_sub_00244530(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cntFs6 = 0u;
  if (readGuest32(rdram, 0x00573E50u) == 6u) {
    ++s_cntFs6;
    if (s_cntFs6 <= 3u || s_cntFs6 == 200u || s_cntFs6 == 400u) {
      std::printf("[nfsmw-hud] sub_00244530 (flowState=6) #%u: g56DF5C=0x%08X g56DF1C=0x%08X\n",
                  s_cntFs6, readGuest32(rdram, 0x0056DF5Cu), readGuest32(rdram, 0x0056DF1Cu));
      std::fflush(stdout);
    }
  }
  ::sub_00244530_0x244530(rdram, ctx, runtime);
}

void override_sub_0020DD08(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_cntFs6 = 0u;
  if (readGuest32(rdram, 0x00573E50u) == 6u) {
    ++s_cntFs6;
    if (s_cntFs6 <= 3u || s_cntFs6 == 200u || s_cntFs6 == 500u) {
      std::printf("[nfsmw-hud] FinishedRenderingFEngLayer (flowState=6) #%u: ra=0x%08X v54EEEC=0x%08X v54EEF0=0x%08X hudRes=0x%08X\n",
                  s_cntFs6, getRegU32(ctx, 31), readGuest32(rdram, 0x0054EEECu),
                  readGuest32(rdram, 0x0054EEF0u), readGuest32(rdram, 0x0056E6C4u));
      std::fflush(stdout);
    }
  }
  ::sub_0020DD08_0x20dd08(rdram, ctx, runtime);
}

// 0x002961D8: FEng OpenScreen / FindOrCreateScreen
void override_sub_002961D8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t feRoot = getRegU32(ctx, 4);
  const uint32_t namePtr = getRegU32(ctx, 5);
  const uint32_t flag = getRegU32(ctx, 6);
  const uint32_t mask = getRegU32(ctx, 7);
  const uint32_t ra = getRegU32(ctx, 31);
  const char *scrName =
      (namePtr && isValidGuestPtr(namePtr))
          ? reinterpret_cast<const char *>(getGuestPtr(rdram, namePtr))
          : "(null)";
  std::printf(
      "[nfsmw-feng] sub_002961D8 ENTER (OpenScreen): root=0x%08X screen='%s' "
      "(0x%08X) flag=%u mask=0x%08X ra=0x%08X listHead=0x%08X\n",
      feRoot, scrName, namePtr, flag, mask, ra,
      readGuest32(rdram, 0x0056FACCu));
  std::fflush(stdout);
  ::sub_002961D8_0x2961d8(rdram, ctx, runtime);
  if (ctx->pc != ra) {
    return;
  }
  const uint32_t screenObj = getRegU32(ctx, 2);
  static const bool holdMainMenu = [] {
    const char *value = std::getenv("NFSMW_BENCH_MAIN_MENU");
    return value && value[0] == '1';
  }();
  if (screenObj != 0u && std::strcmp(scrName, "MainMenu.fng") == 0) {
    g_mainMenuReached = true;
    static bool s_mcBootEnded = false;
    if (!s_mcBootEnded) {
      s_mcBootEnded = true;
      const uint32_t mcMgr = readGuest32(rdram, 0x0056E224u);
      if (isValidGuestPtr(mcMgr)) {
        const R5900Context savedCtx = *ctx;
        setRegU32(ctx, 4, mcMgr);
        setRegU32(ctx, 31, 0x002961D8u);
        ::sub_002471E8_0x2471e8(rdram, ctx, runtime);
        *ctx = savedCtx;
      }
    }
    if (holdMainMenu) {
      g_holdMenuBenchmarkInput = true;
      std::printf("[perf:menu] MainMenu.fng ready\n");
    }
  }
  std::printf(
      "[nfsmw-feng] sub_002961D8 DONE: screenObj=0x%08X (listHead=0x%08X)\n",
      screenObj, readGuest32(rdram, 0x0056FACCu));
  std::fflush(stdout);

  if (screenObj == 0 && scrName &&
      (std::strcmp(scrName, "LS_EAlogo.fng") == 0 ||
       std::strcmp(scrName, "LS_PSA.fng") == 0 ||
       std::strcmp(scrName, "MW_LS_AttractFMV.fng") == 0 ||
       std::strcmp(scrName, "LS_LangSelect.fng") == 0 ||
       std::strcmp(scrName, "MC_Bootup.fng") == 0)) {
    std::printf("[nfsmw-feng] Screen '%s' has no FNG asset (screenObj=0) -> "
                "auto-jumping BootFlow to Splash!\n",
                scrName);
    std::fflush(stdout);

    uint32_t bootFlowMgr = readGuest32(rdram, 0x0056E85Cu);
    if (isValidGuestPtr(bootFlowMgr)) {
      setRegU32(ctx, 4, bootFlowMgr);
      setRegU32(ctx, 5, 0x004DD9D8u); // MW_LS_Splash.fng
      setRegU32(ctx, 31, ra);
      ::sub_00267948_0x267948(rdram, ctx, runtime);
    }
    setRegU32(ctx, 2, 0u);
    setRegU32(ctx, 31, ra);
    ctx->pc = ra;
  }
}

// 0x00267EA0: MW_LS_Splash::NotificationMessage observer (tracks screen state &
// START transitions)
void override_sub_00267EA0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t obj = getRegU32(ctx, 4);
  const uint32_t msg = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t prev2C =
      isValidGuestPtr(obj) ? readGuest32(rdram, obj + 0x2Cu) : 0u;
  static uint32_t s_tickLogs = 0;
  static uint32_t s_lastLogged2C = 0xFFFFFFFFu;
  if (msg != 0xC98356BAu || s_tickLogs < 3u || prev2C != s_lastLogged2C) {
    if (msg == 0xC98356BAu)
      s_tickLogs++;
    s_lastLogged2C = prev2C;
    std::printf("[nfsmw-splash] NotificationMessage ENTER: obj=0x%08X "
                "msg=0x%08X flag2C=%u timer34=0x%08X clk=0x%08X ra=0x%08X\n",
                obj, msg, prev2C,
                isValidGuestPtr(obj) ? readGuest32(rdram, obj + 0x34u) : 0u,
                readGuest32(rdram, 0x005745B8u), ra);
    std::fflush(stdout);
  }
  ::sub_00267EA0_0x267ea0(rdram, ctx, runtime);
  if (ctx->pc == ra && isValidGuestPtr(obj)) {
    const uint32_t new2C = readGuest32(rdram, obj + 0x2Cu);
    if (msg == 0x406415E3u) {
      g_splashExited = true;
    }
    if (new2C != prev2C) {
      std::printf("[nfsmw-splash] flag2C changed %u -> %u after msg=0x%08X!\n",
                  prev2C, new2C, msg);
      std::fflush(stdout);
    }
  }
}

// 0x0048EF10: SoundDriverSetup / RegisterDevice
void override_sub_0048EF10(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t src = getRegU32(ctx, 4); // $a0 (config struct pointer)
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t dst = 0x005A6E88u;

  static const uint32_t s_defaultDriverConfig[20] = {
      0x00000050, 0x00000000, 0x00000008, 0x00000080, 0x00000002,
      0x00000400, 0x00000004, 0x00002000, 0x00000000, 0x00000000,
      0x00008000, 0x00000080, 0x00000000, 0x00000000, 0x0050B860,
      0x00000400, 0x00001505, 0x00000000, 0x00000000, 0x00000003};

  uint32_t size = readGuest32(rdram, src);
  if (size != 0x50u) {
    for (int i = 0; i < 20; ++i) {
      writeGuest32(rdram, src + (i * 4), s_defaultDriverConfig[i]);
      writeGuest32(rdram, dst + (i * 4), s_defaultDriverConfig[i]);
    }
  } else if (uint8_t *dstHost = resolveGuestRange(rdram, dst, 80u, true)) {
    if (const uint8_t *srcHost = resolveConstGuestRange(rdram, src, 80u)) {
      std::memmove(dstHost, srcHost, 80u);
    }
  }

  // Ensure driver pointer at offset 4 (0x005A6E8C) is valid
  uint32_t drv = readGuest32(rdram, dst + 4);
  if (!isValidGuestPtr(drv)) {
    drv = readGuest32(rdram, 0x0053BF54u);
    if (!isValidGuestPtr(drv))
      drv = 0x005396E0u;
    writeGuest32(rdram, dst + 4, drv);
    writeGuest32(rdram, src + 4, drv);
  }

  // Ensure driver object at drv has valid vtable
  if (isValidGuestPtr(drv)) {
    uint32_t vtbl = readGuest32(rdram, drv);
    if (!isValidGuestPtr(vtbl)) {
      writeGuest32(rdram, drv, 0x004C9978u); // DeviceDriver vtable
    }
  }

  // Ensure CSIS allocator object has valid vtable
  writeGuest32(rdram, 0x0053F8E0u, 0x004CFDE0u);

  writeGuest32(rdram, 0x005CBDE4u, readGuest32(rdram, src + 44));

  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_0048EF10 (SoundDriverSetup): configured "
                "0x5A6E88, active=0x%08X (ra=0x%08X)\n",
                readGuest32(rdram, src + 44), ra);
    std::fflush(stdout);
  }

  setReturnU32(ctx, 1u); // success
  ctx->pc = ra;
}

// 0x0048EEB8: GetSoundDriverConfig
void override_sub_0048EEB8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t dst = getRegU32(ctx, 4); // $a0 (destination buffer)
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t src = 0x005A6E88u;

  if (uint8_t *dstHost = resolveGuestRange(rdram, dst, 80u, true)) {
    std::memcpy(dstHost, getGuestPtr(rdram, src), 80);
  }

  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_0048EEB8 (GetSoundDriverConfig): copied "
                "80 bytes to 0x%08X (ra=0x%08X)\n",
                dst, ra);
    std::fflush(stdout);
  }

  setReturnU32(ctx, 1u);
  ctx->pc = ra;
}

// 0x0048D130: RealFile::DeviceInit (call real decompiled implementation!)
void override_sub_0048D130(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t allocTbl = readGuest32(rdram, 0x005A6E8Cu);
  std::printf("[nfsmw-vfs] sub_0048D130 (RealFile_DeviceInit) ENTER: a0=0x%08X "
              "a1=0x%08X allocTbl=0x%08X ra=0x%08X\n",
              a0, a1, allocTbl, ra);
  std::fflush(stdout);

  ::sub_0048D130_0x48d130(rdram, ctx, runtime);

  const uint32_t dev = readGuest32(rdram, 0x005CBDDCu);
  const uint32_t reqHead =
      isValidGuestPtr(dev) ? readGuest32(rdram, dev + 0x00u) : 0u;
  const uint32_t reqTail =
      isValidGuestPtr(dev) ? readGuest32(rdram, dev + 0x04u) : 0u;
  const uint32_t slots =
      isValidGuestPtr(dev) ? readGuest32(rdram, dev + 0x74u) : 0u;
  std::printf("[nfsmw-vfs] sub_0048D130 DONE: v0=%u dev=0x%08X reqHead=0x%08X "
              "reqTail=0x%08X slots=0x%08X\n",
              getRegU32(ctx, 2), dev, reqHead, reqTail, slots);
  std::fflush(stdout);
}

// 0x0048DDE8: RealFile::GetInfoFastByName(name, flags, outLocation, outSize)
void override_sub_0048DDE8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t namePtr = getRegU32(ctx, 4);
  const uint32_t flags = getRegU32(ctx, 5);
  const uint32_t outInfo = getRegU32(ctx, 6);
  const uint32_t outHandle = getRegU32(ctx, 7);
  const uint32_t ra = getRegU32(ctx, 31);

  char nameBuf[128] = {0};
  if (isValidGuestPtr(namePtr)) {
    for (size_t i = 0; i < sizeof(nameBuf) - 1; ++i) {
      char c = static_cast<char>(readGuest8(rdram, namePtr + static_cast<uint32_t>(i)));
      if (!c)
        break;
      nameBuf[i] = (c >= 32 && c <= 126) ? c : '?';
    }
  }

  // Normalize path: strip prefix, convert to lowercase and '/' slashes
  char normBuf[128] = {0};
  size_t n = 0;
  const char *p = nameBuf;
  if (std::strncmp(p, "cdrom0:", 7) == 0 || std::strncmp(p, "cdrom1:", 7) == 0)
    p += 7;
  else if (std::strncmp(p, "cdrom:", 6) == 0)
    p += 6;
  while (*p == '\\' || *p == '/')
    p++;
  for (; *p && n < sizeof(normBuf) - 1; ++p) {
    char c = *p;
    if (c == '\\')
      c = '/';
    else if (c >= 'A' && c <= 'Z')
      c = static_cast<char>(c + 32);
    normBuf[n++] = c;
  }

  // Look up against known disc layout catalog
  uint64_t loc = 0;
  uint64_t size = 0;
  bool found = false;

  struct KnownDiscFile {
    const char *path;
    uint32_t lbn;
    uint64_t bytes;
  };
  static const KnownDiscFile s_discFiles[] = {
      {"sles_538.57", 194, 4944336ull},
      {"system.cnf", 193, 57ull},
      {"nfs/irx281a.bun", 2609, 422784ull},
      {"nfs/irx281b.bun", 2816, 361984ull},
      {"nfs/zdir.bin", 2993, 35928ull},
      {"nfs/zzdata0.bin", 3011, 1011668992ull},
      {"nfs/zzdata1.bin", 496991, 998379520ull},
      {"nfs/zzdata2.bin", 984481, 952168448ull},
      {"nfs/zzdata3.bin", 1449407, 1130661888ull},
      {"nfs/movies/psa.tgz", 2002161, 3350438ull}};

  for (const auto &f : s_discFiles) {
    if (std::strcmp(normBuf, f.path) == 0) {
      loc = static_cast<uint64_t>(f.lbn) * 2048ull;
      size = f.bytes;
      found = true;
      break;
    }
  }

  if (found) {
    if (std::getenv("NFSMW_DIAG")) {
      std::printf(
          "[nfsmw-file] RealFile::GetInfoFastByName('%s', flags=0x%08X) -> "
          "disc found=1, loc=%llu, size=%llu (ra=0x%08X)\n",
          nameBuf, flags, static_cast<unsigned long long>(loc),
          static_cast<unsigned long long>(size), ra);
      std::fflush(stdout);
    }
    if (isValidGuestPtr(outInfo)) {
      writeGuest64(rdram, outInfo, loc);
    }
    if (isValidGuestPtr(outHandle)) {
      writeGuest64(rdram, outHandle, size);
    }
    setReturnU32(ctx, 1u);
    ctx->pc = ra;
    return;
  }

  // Delegate packed / virtual device paths (e.g. discu: / ZDIR entries like
  // GLOBAL\GLOBALA.BUN) to native RealFile.
  ::sub_0048DDE8_0x48dde8(rdram, ctx, runtime);
  const uint64_t nativeSize =
      isValidGuestPtr(outHandle) ? readGuest64(rdram, outHandle) : 0ull;
  if (nativeSize == 0ull) {
    const uint32_t zdirMgr = readGuest32(rdram, 0x00574254u);
    if (isValidGuestPtr(zdirMgr)) {
      const uint32_t entriesPtr = readGuest32(rdram, zdirMgr + 0x14u);
      const uint32_t count = readGuest32(rdram, zdirMgr + 0x18u);
      if (isValidGuestPtr(entriesPtr) && count > 0u && count <= 10000u) {
        const char *zp = normBuf;
        if (std::strncmp(zp, "discu:", 6) == 0)
          zp += 6;
        while (*zp == '/' || *zp == '\\')
          ++zp;
        uint32_t h = 0xFFFFFFFFu;
        for (; *zp; ++zp) {
          uint8_t c = static_cast<uint8_t>(*zp);
          if (c == '/')
            c = '\\';
          else if (c >= 'a' && c <= 'z')
            c = static_cast<uint8_t>(c - 32);
          h = (h << 5) + h + c;
        }
        for (uint32_t i = 0; i < count; ++i) {
          const uint32_t entryAddr = entriesPtr + i * 24u;
          if (readGuest32(rdram, entryAddr) == h) {
            const uint32_t entrySize = readGuest32(rdram, entryAddr + 16u);
            if (entrySize > 0u) {
              if (isValidGuestPtr(outInfo)) {
                writeGuest64(rdram, outInfo, 0ull);
              }
              if (isValidGuestPtr(outHandle)) {
                writeGuest64(rdram, outHandle,
                             static_cast<uint64_t>(entrySize));
              }
              setReturnU32(ctx, 1u);
              std::printf("[nfsmw-file] ZDIR GetInfoFastByName('%s') -> "
                          "hash=0x%08X size=%u (ra=0x%08X)\n",
                          nameBuf, h, entrySize, ra);
              std::fflush(stdout);
              return;
            }
            break;
          }
        }
      }
    }
  }
  if (std::getenv("NFSMW_DIAG")) {
    const uint64_t nativeLoc =
        isValidGuestPtr(outInfo) ? readGuest64(rdram, outInfo) : 0ull;
    std::printf("[nfsmw-file] RealFile::GetInfoFastByName('%s', flags=0x%08X) "
                "-> native v0=%u, loc=%llu, size=%llu (ra=0x%08X)\n",
                nameBuf, flags, getRegU32(ctx, 2),
                static_cast<unsigned long long>(nativeLoc),
                static_cast<unsigned long long>(nativeSize), ra);
    std::fflush(stdout);
  }
}

// 0x0048E138: DevicePathFormat (diagnostics and dispatch wrapper)
void override_sub_0048E138(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t strAddr = getRegU32(ctx, 4);
  const uint32_t mode = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  if (std::getenv("NFSMW_DIAG")) {
    const char *str =
        isValidGuestPtr(strAddr)
            ? reinterpret_cast<const char *>(getGuestPtr(rdram, strAddr))
            : "<invalid>";
    std::printf("[nfsmw-override] sub_0048E138 (DevicePathFormat): prefix='%s' "
                "(0x%08X), mode=%u (sp=0x%08X, ra=0x%08X)\n",
                str, strAddr, mode, sp, ra);
    std::fflush(stdout);
  }
  ::sub_0048E138_0x48e138(rdram, ctx, runtime);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_0048E138 completed -> target pc=0x%08X, "
                "ra=0x%08X, sp=0x%08X\n",
                ctx->pc, getRegU32(ctx, 31), getRegU32(ctx, 29));
    std::fflush(stdout);
  }
}

// 0x0048C570: RealFile_SlotStartThread(RealDeviceSlot* slot)
void override_sub_0048C570(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t slot = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t drv =
      isValidGuestPtr(slot) ? readGuest32(rdram, slot + 0x70u) : 0u;
  std::printf("[nfsmw-vfs] sub_0048C570 (RealFile_SlotStartThread) ENTER: "
              "slot=0x%08X drv=0x%08X ra=0x%08X\n",
              slot, drv, ra);
  std::fflush(stdout);
  ::sub_0048C570_0x48c570(rdram, ctx, runtime);
  const uint32_t act =
      isValidGuestPtr(slot) ? readGuest32(rdram, slot + 4u) : 0u;
  const uint32_t thr =
      isValidGuestPtr(slot) ? readGuest32(rdram, slot + 0x54u) : 0u;
  std::printf("[nfsmw-vfs] sub_0048C570 EXIT: slot=0x%08X act=%u thrId=%d\n",
              slot, act, static_cast<int32_t>(thr));
  std::fflush(stdout);
}

// 0x0048CFB0: RealFile_WorkerThread(RealDeviceSlot* slot)
void override_sub_0048CFB0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t slot = getRegU32(ctx, 4);
  std::printf(
      "[nfsmw-vfs] sub_0048CFB0 (RealFile_WorkerThread) START: slot=0x%08X\n",
      slot);
  std::fflush(stdout);
  ::sub_0048CFB0_0x48cfb0(rdram, ctx, runtime);
}

// 0x004904A8: RealEvent_Wait(RealEvent* ev) -> WaitSema(ev->semaId)
void override_sub_004904A8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t ev = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  const int32_t semaId = isValidGuestPtr(ev)
                             ? static_cast<int32_t>(readGuest32(rdram, ev + 8u))
                             : -1;
  static uint32_t sLog = 0u;
  if (sLog++ < 16u) {
    std::printf(
        "[nfsmw-vfs] RealEvent_Wait ENTER(ev=0x%08X semaId=%d ra=0x%08X)\n", ev,
        semaId, ra);
    std::fflush(stdout);
  }
  ::sub_004904A8_0x4904a8(rdram, ctx, runtime);
}

// Safe stub for null or uninitialized function pointers called via JALR
void stub_null_call(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  if (std::getenv("NFSMW_DIAG")) {
    const uint32_t a0 = getRegU32(ctx, 4);
    const uint32_t t0 = getRegU32(ctx, 8);
    const uint32_t v1 = getRegU32(ctx, 3);
    const uint32_t s0 = getRegU32(ctx, 16);
    const uint32_t s1 = getRegU32(ctx, 17);
    const uint32_t zdirVtbl = readGuest32(rdram, 0x007303A0u + 0x10u);
    const uint32_t slotDrv =
        isValidGuestPtr(s1) ? readGuest32(rdram, s1 + 0x70u) : 0u;
    const uint32_t slotDrvVtbl =
        isValidGuestPtr(slotDrv) ? readGuest32(rdram, slotDrv + 0x10u) : 0u;
    std::printf(
        "[nfsmw-override] Safe null/uninitialized call intercepted "
        "(target=0x%08X, ra=0x%08X, sp=0x%08X, a0=0x%08X, t0=0x%08X, "
        "v1=0x%08X, s0=0x%08X, s1=0x%08X, slotDrv=0x%08X, slotDrvVtbl=0x%08X, "
        "zdirVtbl=0x%08X, 4ef638+24=0x%08X), returning 0.\n",
        ctx->pc, ra, sp, a0, t0, v1, s0, s1, slotDrv, slotDrvVtbl, zdirVtbl,
        readGuest32(rdram, 0x004EF638u + 0x24u));
    if (isValidGuestPtr(sp)) {
      std::printf("[nfsmw-override] Stack dump around sp=0x%08X:\n", sp);
      for (uint32_t off = 0; off < 0x80; off += 16) {
        std::printf("  +0x%02X: %08X %08X %08X %08X\n", off,
                    readGuest32(rdram, sp + off),
                    readGuest32(rdram, sp + off + 4),
                    readGuest32(rdram, sp + off + 8),
                    readGuest32(rdram, sp + off + 12));
      }
    }
    std::fflush(stdout);
  }

  // If called from Timer 2 IRQ handler (sub_0049AE78 at 0x0049AFA8) where a
  // freed node was encountered:
  if (ra == 0x0049AFA8u) {
    if (std::getenv("NFSMW_DIAG")) {
      std::printf("[nfsmw-override] Resetting corrupted Timer 2 head "
                  "(0x005A8530) to NULL.\n");
    }
    writeGuest32(rdram, 0x005A8530u, 0u);
  }
  // If called from SIF interrupt handler dispatcher (sub_0049B8E0 at
  // 0x0049B958):
  else if (ra == 0x0049B958u) {
    writeGuest32(rdram, 0x005A8538u, 0u);
    writeGuest32(rdram, 0x005A853Cu, 0u);
  }

  setReturnU32(ctx, 0u);
  ctx->pc = (isValidGuestPtr(ra) && ra != 0xEEEEEEEEu) ? ra : 0u;
}

// 0x001618B8: Diagnostic memory pool allocation dump (MemoryPool::Dump)
// Bypassed to prevent tens of seconds of string formatting and infinite loops
// on cyclic/uninitialized lists.
void override_sub_001618B8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t pool = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_001618B8 (MemoryPool::Dump) bypassed for "
                "pool=0x%08X (ra=0x%08X)\n",
                pool, ra);
    std::fflush(stdout);
  }
  setReturnU32(ctx, 1u);
  ctx->pc = ra;
}

// Fallthrough bridge functions
// 0x0015BA50 / 0x0015BA54: lui $v0, 84 and call 0x00538720 callback safely
void override_sub_0015BA50(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t callback = readGuest32(rdram, 0x00538720u);
  const uint32_t ra = getRegU32(ctx, 31);
  if (callback != 0u && callback != 0xEEEEEEEEu && callback != 0x43434343u &&
      (callback >= 0x00100000u && callback < 0x005ABEDCu)) {
    setRegU32(ctx, 31, 0x0015BA6Cu);
    ctx->pc = callback;
    runtime->dispatchGuestBranch(rdram, ctx, callback, 0x0015BA64u, 0x0015BA6Cu,
                                 PS2Runtime::GuestBranchKind::IndirectCall,
                                 "JALR");
  }
  setRegU32(ctx, 31, ra);
  ctx->pc = ra;
}

// 0x0015E070 / 0x0015E08C: EA fast 128-bit SIMD memset(dest=$a0, val=$a1,
// size=$a2)
void override_fast_memset(uint8_t *rdram, R5900Context *ctx,
                          PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t ptr = getRegU32(ctx, 4);
  const uint32_t val = getRegU32(ctx, 5);
  const uint32_t size = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);

  if (ptr != 0u && size > 0u && size <= 0x08000000u) {
    bool isProtected = false;
    bool isOob = false;
    uint8_t *dstHost =
        resolveGuestRange(rdram, ptr, size, true, &isProtected, &isOob);
    if (dstHost) {
      std::memset(dstHost, static_cast<int>(val & 0xFFu), size);
    } else if (isProtected) {
      std::printf("[CRITICAL-MEMSET] Blocked write to code/rodata: "
                  "ptr=0x%08X size=0x%08X val=0x%02X ra=0x%08X\n",
                  ptr, size, val & 0xFFu, ra);
      std::fflush(stdout);
    }
  }
  setReturnU32(ctx, ptr);
  ctx->pc = ra;
}

// 0x004973B8: SIF RPC Bind & Channel Init / Screen Context Table Setup
void override_sub_004973B8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  std::printf("[nfsmw-override] sub_004973B8 (Display/SIF Init) intercepted -> "
              "initializing tables (ra=0x%08X)\n",
              ra);
  std::fflush(stdout);

  // 1. Initialize dispatch tables (sub_00496C70)
  writeGuest32(rdram, 0x005A74D8u, 1u);
  writeGuest32(rdram, 0x005CDF18u, 0x205CDE40u);
  writeGuest32(rdram, 0x005CDF1Cu, 0x205CDEC0u);
  writeGuest32(rdram, 0x005CDF20u, 0u);
  writeGuest32(rdram, 0x005CDF24u,
               0x005CDF40u); // table base (32 entries * 12 bytes = 384 bytes)
  writeGuest32(rdram, 0x005CDF28u, 0x20u); // 32 entries max
  writeGuest32(rdram, 0x005CDF2Cu, 0u);
  writeGuest32(rdram, 0x005CDF30u, 0u);
  writeGuest32(rdram, 0x005CDF34u, 0x005CE0C0u);

  // Clear command dispatch table at 0x005CDF40 (32 * 12 = 384 bytes = 0x180)
  std::memset(rdram + 0x005CDF40u, 0, 384);

  // Clear ready flags at 0x005CE0C0 .. 0x005CE140 (128 bytes)
  std::memset(rdram + 0x005CE0C0u, 0, 128);

  // 2. Initialize Display Context Manager struct at 0x005CF940
  writeGuest32(rdram, 0x005CF940u, 1u); // count / init flag
  writeGuest32(rdram, 0x005CF944u,
               0x205CE140u); // context slot array pointer (uncached kseg1)
  writeGuest32(rdram, 0x005CF948u, 0x20u); // max_count (32 slots)
  writeGuest32(rdram, 0x005CF94Cu, 0u);
  writeGuest32(rdram, 0x005CF950u, 0u);
  writeGuest32(rdram, 0x005CF954u, 0x205CE940u); // secondary buffer array
  writeGuest32(rdram, 0x005CF958u, 0x20u);       // secondary max_count
  writeGuest32(rdram, 0x005CF95Cu, 0x205CF140u); // tertiary buffer array
  writeGuest32(rdram, 0x005CF960u, 0x20u);       // tertiary max_count
  writeGuest32(rdram, 0x005CF964u, 0u);

  // Clear all 32 context slots (64 bytes each = 2048 bytes per bank)
  std::memset(rdram + 0x005CE140u, 0, 32 * 64);
  std::memset(rdram + 0x005CE940u, 0, 32 * 64);
  std::memset(rdram + 0x005CF140u, 0, 32 * 64);

  // 3. Register command handlers in dispatch table via func_496F40 logic:
  // Table base = 0x005CDF40u, each entry = (id & 0x7FFF) * 12
  uint32_t entry8 = 0x005CDF40u + 8 * 12;
  writeGuest32(rdram, entry8 + 0, 0x004976B8u);
  writeGuest32(rdram, entry8 + 4, 0x005CF940u);

  uint32_t entry9 = 0x005CDF40u + 9 * 12;
  writeGuest32(rdram, entry9 + 0, 0x00497928u);
  writeGuest32(rdram, entry9 + 4, 0x005CF940u);

  uint32_t entry10 = 0x005CDF40u + 10 * 12;
  writeGuest32(rdram, entry10 + 0, 0x00497B38u);
  writeGuest32(rdram, entry10 + 4, 0x005CF940u);

  uint32_t entry12 = 0x005CDF40u + 12 * 12;
  writeGuest32(rdram, entry12 + 0, 0x004977C8u);
  writeGuest32(rdram, entry12 + 4, 0x005CF940u);

  // 4. Set ready flags so polling loops immediately see completion
  writeGuest32(rdram, 0x005CE0C0u, 1u);
  writeGuest32(rdram, 0x005CE0C4u, 1u);
  writeGuest32(rdram, 0x005CE0C8u, 1u);
  writeGuest32(rdram, 0x005CE0CCu, 1u);
  writeGuest32(rdram, 0x005A74DCu, 1u);

  setReturnS32(ctx, 1);
  ctx->pc = ra;
}

// 0x00497BC8: Display context configuration & buffer registration
void override_sub_00497BC8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t a0 =
      GPR_U32(ctx, 4); // client struct (e.g. 0x005D10C0 or 0x005D5740)
  const uint32_t a1 = GPR_U32(ctx, 5); // mode / flags (e.g. 255 or 12)
  const uint32_t a2 = GPR_U32(ctx, 6);
  const uint32_t a3 =
      GPR_U32(ctx, 7); // display context (e.g. 0x005CF980 or 0x00515780)
  const uint32_t t0 = GPR_U32(ctx, 8);  // height (e.g. 8 or 576)
  const uint32_t t1 = GPR_U32(ctx, 9);  // param (e.g. 0x005D0600 or 0x00515780)
  const uint32_t t2 = GPR_U32(ctx, 10); // height (e.g. 8 or 576)
  const uint32_t t3 = GPR_U32(ctx, 11);
  const uint32_t gp = GPR_U32(ctx, 28);
  const uint32_t sp = GPR_U32(ctx, 29);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t caller_ra =
      isValidGuestPtr(sp) ? readGuest32(rdram, sp + 0x20) : 0u;

  static uint32_t s_bc8Count = 0;
  ++s_bc8Count;
  if (s_bc8Count <= 15 || (s_bc8Count % 60) == 0) {
    std::printf("[nfsmw-override] sub_00497BC8 #%u ENTER: a0=0x%08X a1=%u "
                "a2=0x%08X a3=0x%08X t0=%u t1=0x%08X t2=%u ra=0x%08X "
                "caller_ra=0x%08X sp=0x%08X\n",
                s_bc8Count, a0, a1, a2, a3, t0, t1, t2, ra, caller_ra, sp);
    std::fflush(stdout);
  }

  // NFSMW-Port: Handle Padman SIF RPC (port 0=0x80000100, port 1=0x80000101)
  const uint32_t clientRpcId =
      isValidGuestPtr(a0) ? readGuest32(rdram, a0 + 0x04u) : 0u;
  if (clientRpcId == 0x80000100u || clientRpcId == 0x80000101u ||
      a0 == 0x005CD2C0u || a0 == 0x005CD2E8u) {
    const uint32_t port =
        (clientRpcId == 0x80000101u || a0 == 0x005CD2E8u) ? 1u : 0u;
    const uint32_t cmd =
        isValidGuestPtr(a3) ? readGuest32(rdram, a3 + 0x00u) : 0u;
    if (isValidGuestPtr(t1)) {
      if (cmd == 18u) {
        // PAD_RPCCMD_GET_MODVERSION: returns module version 4.0 in offset 12
        writeGuest32(rdram, t1 + 0x0Cu, 0x0400u);
      } else if (cmd == 1u) {
        // PAD_RPCCMD_OPEN:
        // a3+4: port, a3+8: slot, a3+16: padDataAddr
        const uint32_t padDataAddr =
            isValidGuestPtr(a3) ? readGuest32(rdram, a3 + 0x10u) : 0u;
        if (isValidGuestPtr(padDataAddr) && port < 2) {
          g_nfsPadDataAddr[port] = padDataAddr;
          updateNfsPadData(rdram);
        }
        writeGuest32(rdram, t1 + 0x0Cu, 1u); // return success
        writeGuest32(rdram, t1 + 0x14u, 0x005CD600u + port * 0x100u);
      } else {
        // Other commands: INIT(16), END(15), SET_MAIN_MODE(6), SET_ACT(8),
        // ENTER_PRESS_MODE(10), etc. Read offsets vary (+0x0C/+0x10/+0x14).
        writeGuest32(rdram, t1 + 0x0Cu, 1u);
        writeGuest32(rdram, t1 + 0x10u, 1u);
        writeGuest32(rdram, t1 + 0x14u, 1u);
      }
    }
    if (s_bc8Count <= 20 || (s_bc8Count % 60) == 0) {
      NFSMW_LOG("[nfsmw-pad] SIF RPC port=%u cmd=%u -> success (ra=0x%08X)\n",
                port, cmd, ra);
    }
    setReturnS32(ctx, 0);
    ctx->pc = ra;
    return;
  }

  // 1. Allocate a display context slot from the 32-slot pool at 0x005CE140
  uint32_t allocatedSlot = 0;
  uint32_t slotId = 0;
  const uint32_t poolBase = 0x005CE140u;
  for (uint32_t i = 0; i < 32; ++i) {
    uint32_t slot = poolBase + i * 64;
    uint32_t flags = readGuest32(rdram, slot + 0x10);
    if ((flags & 1u) == 0u) {
      // Found free slot! Mark allocated (bit 2 set = valid, bit 0 clear =
      // completed)
      writeGuest32(rdram, slot + 0x10, (i << 16) | 4u);
      writeGuest32(rdram, slot + 0x14, slot);
      writeGuest32(rdram, slot + 0x18, i + 1);
      allocatedSlot = slot;
      slotId = i + 1;
      break;
    }
  }

  if (allocatedSlot == 0) {
    // Fallback: use first slot
    allocatedSlot = poolBase;
    slotId = 1;
    writeGuest32(rdram, allocatedSlot + 0x10, 4u);
    writeGuest32(rdram, allocatedSlot + 0x14, allocatedSlot);
    writeGuest32(rdram, allocatedSlot + 0x18, 1u);
  }

  // 2. Configure client struct a0
  if (isValidGuestPtr(a0)) {
    writeGuest32(rdram, a0 + 0x00u, allocatedSlot);
    writeGuest32(rdram, a0 + 0x04u, slotId);
    writeGuest32(rdram, a0 + 0x08u, 0u); // sema / status = 0
    writeGuest32(rdram, a0 + 0x18u, gp);
    writeGuest32(rdram, a0 + 0x1Cu, t3);
    writeGuest32(rdram, a0 + 0x20u, 0u);
  }

  // 3. Configure allocated slot
  if (isValidGuestPtr(allocatedSlot)) {
    writeGuest32(rdram, allocatedSlot + 0x14u, allocatedSlot);
    writeGuest32(rdram, allocatedSlot + 0x1Cu, a0);
    writeGuest32(rdram, allocatedSlot + 0x20u, a1);
    writeGuest32(rdram, allocatedSlot + 0x24u, t0);
    writeGuest32(rdram, allocatedSlot + 0x28u, t1);
    writeGuest32(rdram, allocatedSlot + 0x2Cu, t2);
    if (isValidGuestPtr(a0)) {
      writeGuest32(rdram, allocatedSlot + 0x34u,
                   readGuest32(rdram, a0 + 0x24u));
    }
  }

  // 4. Ensure display sync magic word 0x010B2500 is set on a3
  if (isValidGuestPtr(a3)) {
    writeGuest32(rdram, a3 + 0x04u, 0x010B2500u);
  }
  writeGuest32(rdram, 0x00515784u, 0x010B2500u);

  // 5. Return success (0) to satisfy sub_004A5344 assert check
  if (s_bc8Count <= 15 || (s_bc8Count % 60) == 0) {
    std::printf("[nfsmw-override] sub_00497BC8 #%u EXIT: slot=0x%08X (id=%u) "
                "-> returning 0\n",
                s_bc8Count, allocatedSlot, slotId);
    std::fflush(stdout);
  }

  setReturnS32(ctx, 0);
  ctx->pc = ra;
}

// 0x00497DC0: Check if Display Context Slot is Busy
void override_sub_00497DC0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  // On native PC port, display swaps and RPC commands are synchronous and
  // immediate. Return 0 (not busy) so caller (sub_004A5E00) never stalls.
  setReturnS32(ctx, 0);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x001CA600: obj->field_0xC = a1 (C++ setter / vtable method)
void override_sub_001CA600(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t obj = GPR_U32(ctx, 4); // $a0
  const uint32_t val = GPR_U32(ctx, 5); // $a1
  const uint32_t ra = getRegU32(ctx, 31);
  writeGuest32(rdram, obj + 0xCu, val);
  ctx->pc = ra;
}

// 0x00162A50: obj->refCount++ (AddRef, returns new refCount in $v0)
void override_sub_00162A50(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t obj = GPR_U32(ctx, 4); // $a0
  const uint32_t val = readGuest32(rdram, obj + 4u) + 1u;
  writeGuest32(rdram, obj + 4u, val);
  SET_GPR_S32(ctx, 2, static_cast<int32_t>(val)); // $v0
  const uint32_t ra = getRegU32(ctx, 31);
  ctx->pc = ra;
}

// 0x0043FE6C: obj->field_0x1C > 0 ? 1 : 0
void override_sub_0043FE6C(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t obj = GPR_U32(ctx, 4);
  const uint32_t val = readGuest32(rdram, obj + 28u);
  SET_GPR_S32(ctx, 2, val > 0u ? 1 : 0);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0043FE78: return obj + 0xDEC
void override_sub_0043FE78(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t obj = GPR_U32(ctx, 4);
  SET_GPR_S32(ctx, 2, static_cast<int32_t>(obj + 0xDECu));
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0043FE80: return *(uint32_t*)0x00506268 (Global music/audio mgr ptr)
void override_sub_0043FE80(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t val = readGuest32(rdram, 0x00506268u);
  SET_GPR_S32(ctx, 2, static_cast<int32_t>(val));
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0043FE90: return obj + 0xEE0
void override_sub_0043FE90(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t obj = GPR_U32(ctx, 4);
  SET_GPR_S32(ctx, 2, static_cast<int32_t>(obj + 0xEE0u));
  ctx->pc = getRegU32(ctx, 31);
}

// 0x00242F98: Unified in funcmap as sub_00242F98, runs natively in C++

// 0x002A1718: Jump thunk (j 0x00293288)
void override_sub_002A1718(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  ctx->pc = 0x00293288u;
  sub_00293288_0x293288(rdram, ctx, runtime);
}

// 0x0046EBE8: VU0 audio mix/gain loop (expects a0 > 0 && (a0 & 15) == 0)
void override_sub_0046EBE8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t cnt = getRegU32(ctx, 4);
  if (cnt == 0u || (cnt & 15u) != 0u || cnt > 0x10000u) {
    static int s_badMix = 0;
    if (s_badMix < 10) {
      ++s_badMix;
      std::printf("[nfsmw-mix] BAD 0x0046EBE8 #%d: cnt=0x%08X a1=0x%08X a2=0x%08X f12=%f ra=0x%08X\n",
                  s_badMix, cnt, getRegU32(ctx, 5), getRegU32(ctx, 6),
                  ctx->f[12], getRegU32(ctx, 31));
      std::fflush(stdout);
    }
    ctx->pc = getRegU32(ctx, 31);
    return;
  }
  ::sub_0046EBE8_0x46ebe8(rdram, ctx, runtime);
}

// 0x00462E20: Native execution; pace busy-wait polling inside SNDPLATFORM_restore
// (ra=0x0046A8C8) so EeScheduler VBlankStart/SNDDRV_thread advances at 50 Hz.
void override_sub_00462E20(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t callerRa = getRegU32(ctx, 31);
  ::sub_00462E20_0x462e20(rdram, ctx, runtime);
  if (callerRa == 0x0046A8C8u && runtime) {
    runtime->eeWaitVSyncTicks(1u, callerRa);
  }
}

// 0x004BA9E0 / 0x004BA9FC: GCC MIPS 64-bit integer division (__divdi3)
void override_divdi3(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const int64_t a = GPR_S64(ctx, 4); // $a0
  const int64_t b = GPR_S64(ctx, 5); // $a1
  const uint32_t ra = getRegU32(ctx, 31);
  if (b == 0) {
    SET_GPR_S64(ctx, 2, 0);
  } else {
    SET_GPR_S64(ctx, 2, a / b); // $v0 = quotient
    SET_GPR_S64(ctx, 3, a % b); // $v1 = remainder
  }
  ctx->pc = ra;
}

// 0x004BAFB0: GCC MIPS 64-bit integer modulo (__moddi3)
void override_moddi3(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const int64_t a = GPR_S64(ctx, 4); // $a0
  const int64_t b = GPR_S64(ctx, 5); // $a1
  const uint32_t ra = getRegU32(ctx, 31);
  if (b == 0) {
    SET_GPR_S64(ctx, 2, 0);
  } else {
    SET_GPR_S64(ctx, 2, a % b); // $v0 = remainder
  }
  ctx->pc = ra;
}

// 0x00162258: MemoryPool::Allocate(size, name, align, poolIdx)
void override_sub_00162258(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  uint32_t size = getRegU32(ctx, 4);          // $a0
  const uint32_t namePtr = getRegU32(ctx, 5); // $a1
  uint32_t align = getRegU32(ctx, 6);         // $a2
  const uint32_t poolIdx = getRegU32(ctx, 7); // $a3
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);

  const char *tag = "(anonymous)";
  if (isValidGuestPtr(namePtr)) {
    tag = reinterpret_cast<const char *>(rdram + (namePtr & 0x07FFFFFFu));
  }

  static const bool s_diagMem = (std::getenv("NFSMW_DIAG_MEM") != nullptr);
  if (s_diagMem && size >= 0x10000u) {
    std::printf(
        "[heap-big] tag='%s' size=0x%08X/%u pool=%u cur=0x%08X ra=0x%08X\n",
        tag, size, size, poolIdx, s_guestHeapCur, ra);
    std::fflush(stdout);
  }

  if (s_diagMem) {
    std::printf("[nfsmw-override] MemoryPool::Allocate(size=0x%08X/%u, "
                "align=%u, pool=%u, tag='%s', ra=0x%08X, sp=0x%08X)\n",
                size, size, align, poolIdx, tag, ra, sp);
    std::fflush(stdout);
  }

  // Validate size: reject negative (as signed) or larger than 30MB
  if (size > 0x01E00000u) {
    std::printf("[CRITICAL-OOM] MemoryPool::Allocate rejected invalid huge "
                "size=0x%08X (tag='%s', ra=0x%08X, sp=0x%08X)\n",
                size, tag, ra, sp);
    if (isValidGuestPtr(sp)) {
      std::printf("[CRITICAL-OOM] Caller stack dump around sp=0x%08X:\n", sp);
      for (uint32_t off = 0; off < 0x80; off += 16) {
        std::printf("  +0x%02X: %08X %08X %08X %08X\n", off,
                    readGuest32(rdram, sp + off),
                    readGuest32(rdram, sp + off + 4),
                    readGuest32(rdram, sp + off + 8),
                    readGuest32(rdram, sp + off + 12));
      }
    }
    std::fflush(stdout);
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }

  // NFSMW-Port: Real sub_00162258 (0x162394..0x1623B4) also encodes alignment
  // inside poolIdx/allocFlags ($a3) as ((poolIdx >> 6) & 0x1FFC), defaulting
  // to 16. Respect both explicit $a2 alignment and allocFlags alignment (needed
  // for 128B-aligned .LZC/.TPK bundles).
  const uint32_t flagAlign = (poolIdx >> 6u) & 0x1FFCu;
  if (flagAlign > align) {
    align = flagAlign;
  }
  if (align < 16u) {
    align = 16u;
  } else {
    uint32_t p = 16u;
    while (p < align && p < 8192u) {
      p <<= 1;
    }
    align = p;
  }

  const uint32_t allocSize = (size + 15u) & ~15u;

  // 1. Try to find a fitting block in s_guestFreeChunks
  uint32_t allocatedPtr = 0u;
  for (auto chunkIt = s_guestFreeChunks.begin();
       chunkIt != s_guestFreeChunks.end(); ++chunkIt) {
    const uint32_t aligned = (chunkIt->addr + (align - 1u)) & ~(align - 1u);
    const uint32_t pad = aligned - chunkIt->addr;
    if (chunkIt->size >= pad + allocSize) {
      allocatedPtr = aligned;
      const uint32_t leftover = chunkIt->size - (pad + allocSize);
      const uint32_t origAddr = chunkIt->addr;
      s_guestFreeChunks.erase(chunkIt);

      if (pad >= 16u) {
        s_guestFreeChunks.push_back({origAddr, pad});
      }
      if (leftover >= 16u) {
        s_guestFreeChunks.push_back({aligned + allocSize, leftover});
      }
      std::sort(s_guestFreeChunks.begin(), s_guestFreeChunks.end(),
                [](const GuestFreeChunk &a, const GuestFreeChunk &b) {
                  return a.addr < b.addr;
                });
      break;
    }
  }

  // 2. If no free chunk fit, allocate from bump pointer
  if (allocatedPtr == 0u) {
    const uint32_t alignedCur = (s_guestHeapCur + (align - 1u)) & ~(align - 1u);
    if (alignedCur > s_guestHeapEnd ||
        allocSize > (s_guestHeapEnd - alignedCur)) {
      std::printf(
          "[CRITICAL-OOM] Guest heap exhausted in MemoryPool::Allocate! "
          "cur=0x%08X need=0x%08X end=0x%08X (freeChunks=%zu, ra=0x%08X)\n",
          alignedCur, allocSize, s_guestHeapEnd, s_guestFreeChunks.size(), ra);
      std::fflush(stdout);
      setReturnU32(ctx, 0u);
      ctx->pc = ra;
      return;
    }
    allocatedPtr = alignedCur;
    s_guestHeapCur = alignedCur + allocSize;
  }

  s_guestAllocSizes[allocatedPtr] = allocSize;

  // Zero-initialize allocated memory
  std::memset(rdram + (allocatedPtr & 0x07FFFFFFu), 0, allocSize);

  setReturnU32(ctx, allocatedPtr);
  ctx->pc = ra;
}

// 0x00162230: MemoryPool::AllocateSimple(size, poolIdx)
void override_sub_00162230(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  SET_GPR_U64(ctx, 7, GPR_U64(ctx, 5)); // $a3 = $a1 (poolIdx / allocFlags)
  SET_GPR_U64(ctx, 5, 0u);              // $a1 = 0 (name)
  SET_GPR_U64(ctx, 6, 0u);              // $a2 = 0 (align encoded in allocFlags)
  override_sub_00162258(rdram, ctx, runtime);
}

// 0x00162500: MemoryPool::Free(ptr)
void override_sub_00162500(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t ptr = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  static const bool s_diagMem = (std::getenv("NFSMW_DIAG_MEM") != nullptr);
  if (s_diagMem) {
    std::printf("[nfsmw-override] sub_00162500 (MemoryPool::Free, ptr=0x%08X, "
                "ra=0x%08X)\n",
                ptr, ra);
    std::fflush(stdout);
  }
  auto it = s_guestAllocSizes.find(ptr);
  if (it != s_guestAllocSizes.end()) {
    const uint32_t bsize = it->second;
    if (s_diagMem && bsize >= 0x10000u) {
      std::printf("[heap-free] ptr=0x%08X size=0x%08X ra=0x%08X\n", ptr, bsize,
                  ra);
      std::fflush(stdout);
    }
    s_guestAllocSizes.erase(it);

    if (ptr + bsize == s_guestHeapCur) {
      s_guestHeapCur = ptr;
      // Merge any trailing free chunks at the top of the heap
      while (!s_guestFreeChunks.empty()) {
        auto &last = s_guestFreeChunks.back();
        if (last.addr + last.size == s_guestHeapCur) {
          s_guestHeapCur = last.addr;
          s_guestFreeChunks.pop_back();
        } else {
          break;
        }
      }
    } else {
      // Insert into free list sorted by address and merge adjacent
      GuestFreeChunk chunk{ptr, bsize};
      auto insIt = std::lower_bound(
          s_guestFreeChunks.begin(), s_guestFreeChunks.end(), chunk,
          [](const GuestFreeChunk &a, const GuestFreeChunk &b) {
            return a.addr < b.addr;
          });

      // Try merge with previous
      if (insIt != s_guestFreeChunks.begin() &&
          (insIt - 1)->addr + (insIt - 1)->size == chunk.addr) {
        (insIt - 1)->size += chunk.size;
        // Check if can also merge with next
        if (insIt != s_guestFreeChunks.end() &&
            (insIt - 1)->addr + (insIt - 1)->size == insIt->addr) {
          (insIt - 1)->size += insIt->size;
          s_guestFreeChunks.erase(insIt);
        }
      } else if (insIt != s_guestFreeChunks.end() &&
                 chunk.addr + chunk.size == insIt->addr) {
        // Merge with next
        insIt->addr = chunk.addr;
        insIt->size += chunk.size;
      } else {
        s_guestFreeChunks.insert(insIt, chunk);
      }
    }
  }
  setReturnU32(ctx, 1u);
  ctx->pc = ra;
}

// 0x00162770: MemoryPool::GetPoolFreeMemory / GetLargestFreeBlock
void override_sub_00162770(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  // Return 16 MB free
  setReturnU32(ctx, 16 * 1024 * 1024);
  ctx->pc = ra;
}

// 0x0018CF30: Global allocator wrapper (loaded from 0x0053DA18)
void override_sub_0018CF30(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t size = getRegU32(ctx, 4);
  const uint32_t callerRa = getRegU32(ctx, 31);
  repairJumpTables(rdram);
  static const bool s_diagMem = (std::getenv("NFSMW_DIAG_MEM") != nullptr);
  if (s_diagMem) {
    std::printf("[nfsmw-override] sub_0018CF30 (AllocWrapper, size=%u/0x%X, "
                "ra=0x%08X)\n",
                size, size, callerRa);
    std::fflush(stdout);
  }
  // $a1 = pool 0 (default simple allocate)
  SET_GPR_U64(ctx, 5, 0u);
  override_sub_00162230(rdram, ctx, runtime);
  repairJumpTables(rdram);
  if (s_diagMem) {
    std::printf("[nfsmw-override] sub_0018CF30 allocated ptr=0x%08X (size=%u, "
                "callerRa=0x%08X, pc=0x%08X)\n",
                getRegU32(ctx, 2), size, callerRa, ctx->pc);
    std::fflush(stdout);
  }
}

// 0x0018CF58: Global free wrapper (loaded from 0x0053DA1C)
void override_sub_0018CF58(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t ptr = getRegU32(ctx, 4);
  const uint32_t callerRa = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG_MEM")) {
    std::printf(
        "[nfsmw-override] sub_0018CF58 (FreeWrapper, ptr=0x%08X, ra=0x%08X)\n",
        ptr, callerRa);
    std::fflush(stdout);
  }
  override_sub_00162500(rdram, ctx, runtime);
}

// 0x00146CD0: Free callback adapter registered by sub_00146CE0 ->
// MemoryPool::Free
void override_sub_00146CD0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  override_sub_00162500(rdram, ctx, runtime);
}

// 0x00162A48: Virtual deallocator wrapper (move $a0, $a1; j MemoryPool::Free)
void override_sub_00162A48(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  SET_GPR_U64(ctx, 4, GPR_U64(ctx, 5));
  override_sub_00162500(rdram, ctx, runtime);
}

// 0x0027B4B0: Manager singleton initialization
void override_sub_0027B4B0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  uint32_t mgr = readGuest32(rdram, 0x0056FACCu);
  if (mgr == 0u) {
    mgr = s_guestHeapCur;
    s_guestHeapCur = (s_guestHeapCur + 12u + 15u) & ~15u;
    writeGuest32(rdram, 0x0056FACCu, mgr);
    writeGuest32(rdram, mgr + 0u, mgr);
    writeGuest32(rdram, mgr + 4u, mgr);
    writeGuest32(rdram, mgr + 8u, 0x004E1B40u);
    std::printf(
        "[nfsmw-override] sub_0027B4B0 initialized mgr=0x%08X ra=0x%08X\n", mgr,
        ra);
    std::fflush(stdout);
  }
  setReturnU32(ctx, mgr);
  ctx->pc = ra;
}

// 0x0043693C: Stack switch setup
void override_sub_0043693C(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t fn = GPR_U32(ctx, 4);
  const uint32_t newStack = GPR_U32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  NFSMW_LOG("[nfsmw-stack] sub_0043693C enter: fn=0x%08X newStack=0x%08X "
            "ra=0x%08X sp=0x%08X\n",
            fn, newStack, ra, sp);

  static const bool s_perf = isPerfEnabled();
  static uint32_t s_loopIter = 0;
  static uint64_t s_accumUs = 0;
  static auto s_winStart = std::chrono::steady_clock::now();
  const auto _t0 = s_perf ? std::chrono::steady_clock::now()
                          : std::chrono::steady_clock::time_point{};
  ::sub_0043693C_0x43693c(rdram, ctx, runtime);
  if (s_perf) {
    const auto _t1 = std::chrono::steady_clock::now();
    const uint64_t _iterUs = static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(_t1 - _t0)
            .count());
    s_accumUs += _iterUs;
    ++s_loopIter;
    const auto _winUs =
        std::chrono::duration_cast<std::chrono::microseconds>(_t1 - s_winStart)
            .count();
    if (_iterUs > 50000 || _winUs >= 1000000) {
      std::printf("[perf:ee] loop#%u last=%.2f ms (avg %.2f ms over %u iters "
                  "in %.2f s, pc=0x%08X)\n",
                  s_loopIter, _iterUs / 1000.0,
                  (s_accumUs / 1000.0) / static_cast<double>(s_loopIter),
                  s_loopIter, _winUs / 1000000.0, ctx->pc);
      std::fflush(stdout);
      s_winStart = _t1;
      s_accumUs = 0;
      s_loopIter = 0;
    }
  }

  NFSMW_LOG("[nfsmw-stack] sub_0043693C leave: pc=0x%08X ra=0x%08X sp=0x%08X\n",
            ctx->pc, getRegU32(ctx, 31), getRegU32(ctx, 29));
}

// 0x0043694C: Stack switch invocation and restoration
void override_sub_0043694C(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  const uint32_t v0 = GPR_U32(ctx, 2);
  NFSMW_LOG(
      "[nfsmw-stack] sub_0043694C enter: v0=0x%08X ra=0x%08X sp=0x%08X\n", v0,
      ra, sp);

  ::sub_0043693C_0x43693c(rdram, ctx, runtime);

  NFSMW_LOG(
      "[nfsmw-stack] sub_0043694C leave: pc=0x%08X ra=0x%08X sp=0x%08X\n",
      ctx->pc, getRegU32(ctx, 31), getRegU32(ctx, 29));
}

// 0x00436978: Memory card / mcserv init
void override_sub_00436978(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  std::printf("[nfsmw-mc] sub_00436978 enter: ra=0x%08X sp=0x%08X\n", ra, sp);
  std::fflush(stdout);

  ::sub_00436978_0x436978(rdram, ctx, runtime);

  std::printf("[nfsmw-mc] sub_00436978 leave: pc=0x%08X ra=0x%08X sp=0x%08X\n",
              ctx->pc, getRegU32(ctx, 31), getRegU32(ctx, 29));
  std::fflush(stdout);

  if (ctx->pc == 0u) {
    std::printf("[nfsmw-mc] sub_00436978 returned pc=0! Restoring ra=0x%08X\n",
                ra);
    std::fflush(stdout);
    ctx->pc = ra;
  }
}

// 0x0043E128: Memory card manager / async worker
void override_sub_0043E128(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  std::printf("[nfsmw-mc] sub_0043E128 ENTER: ra=0x%08X sp=0x%08X\n", ra, sp);
  std::fflush(stdout);

  ::sub_0043E128_0x43e128(rdram, ctx, runtime);

  std::printf("[nfsmw-mc] sub_0043E128 DONE: pc=0x%08X ra=0x%08X sp=0x%08X "
              "(orig_ra=0x%08X)\n",
              ctx->pc, getRegU32(ctx, 31), getRegU32(ctx, 29), ra);
  std::fflush(stdout);

  if (ctx->pc == 0u) {
    std::printf(
        "[nfsmw-mc] sub_0043E128 returned pc=0! Recovering to ra=0x%08X\n", ra);
    ctx->pc = ra;
  }
}

// 0x002A3C70: Small block allocator free (protect against null/invalid ptr
// writes to 0x00000000)
void override_sub_002A3C70(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a1 = GPR_U32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  if (a1 == 0u || !isValidGuestPtr(a1)) {
    ctx->pc = ra;
    return;
  }
  ::sub_002A3C70_0x2a3c70(rdram, ctx, runtime);
}

// 0x00327D50: Small block vs Heap allocation bridge (missing entry point in
// funcmap)
void override_sub_00327D50(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a1 = GPR_U32(ctx, 5);
  const uint32_t a2 = GPR_U32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  if (a1 == 0u || !isValidGuestPtr(a1)) {
    ctx->pc = ra;
    return;
  }
  if (a2 < 1025u) {
    SET_GPR_U64(ctx, 2, 1);
    setRegU32(ctx, 4, 0x005738B8u);
    ctx->pc = 0x2A3C70u;
    override_sub_002A3C70(rdram, ctx, runtime);
  } else {
    SET_GPR_U64(ctx, 2, 0);
    setRegU32(ctx, 4, a1);
    ctx->pc = 0x162500u;
    override_sub_00162500(rdram, ctx, runtime);
  }
}

// 0x004902D0: INTC Timer 0 Alarm Callback Dispatcher
void override_sub_004902D0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_timerCount = 0;
  if (s_timerCount < 5) {
    std::printf("[nfsmw-timer] sub_004902D0 count=%u! Table at 0x005A7038:\n",
                s_timerCount);
    for (uint32_t i = 0; i < 8; ++i) {
      uint32_t entry = readGuest32(rdram, 0x005A7038u + i * 4);
      std::printf("  [%u] = 0x%08X\n", i, entry);
    }
    std::fflush(stdout);
  }
  ++s_timerCount;
  for (uint32_t i = 0; i < 8; ++i) {
    uint32_t entry = readGuest32(rdram, 0x005A7038u + i * 4);
    if (entry != 0 && (entry < 0x00100000u || entry >= 0x00600000u)) {
      std::printf(
          "[nfsmw-timer] WARNING: clearing invalid callback [%u] = 0x%08X\n", i,
          entry);
      writeGuest32(rdram, 0x005A7038u + i * 4, 0);
    }
  }
  ::sub_004902D0_0x4902d0(rdram, ctx, runtime);
}

// 0x004A8558: CRT exit(code)
void override_sub_004A8558(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t code = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  std::printf(
      "[nfsmw-exit] *** exit(code=%u) CALLED! *** ra=0x%08X sp=0x%08X\n", code,
      ra, sp);
  if (isValidGuestPtr(sp)) {
    std::printf("[nfsmw-exit] Stack frames:\n");
    for (uint32_t i = 0; i < 48; ++i) {
      const uint32_t val = readGuest32(rdram, sp + (i * 4u));
      if (val >= 0x00100000u && val < 0x005D0000u) {
        std::printf("  [sp+0x%03X] = 0x%08X\n", i * 4, val);
      }
    }
  }
  std::fflush(stdout);
  ::sub_004A8558_0x4a8558(rdram, ctx, runtime);
}

// 0x002DC658: Lua panic/throw
void override_sub_002DC658(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t luaState = getRegU32(ctx, 4);
  const uint32_t errCode = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  std::printf(
      "[nfsmw-lua] *** luaD_throw: state=0x%08X errCode=%d ra=0x%08X ***\n",
      luaState, errCode, ra);
  std::fflush(stdout);
  ::sub_002DC658_0x2dc658(rdram, ctx, runtime);
}

// 0x00313650: EA Engine main(argc, argv)
void override_sub_00313650(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  // Enforce clean argc / argv and zero at 0x005B9F80 and 0x00573BE4
  uint32_t zero = 0;
  std::memcpy(rdram + 0x005B9F80u, &zero, 4);
  writeGuest32(rdram, 0x00573BE4u, 0u);
  setRegU32(ctx, 4, 0u);
  const uint32_t argv = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  std::printf(
      "[nfsmw-main] sub_00313650 (main) ENTER: argc=0 argv=0x%08X ra=0x%08X\n",
      argv, ra);
  std::fflush(stdout);
  ::sub_00313650_0x313650(rdram, ctx, runtime);
  std::printf("[nfsmw-main] sub_00313650 (main) RETURNED: v0=0x%08X pc=0x%08X "
              "ra=0x%08X\n",
              getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 31));
  std::fflush(stdout);
}

// 0x0017C738: Subsystem Init helper (final call inside sub_00312D78)
void override_sub_0017C738(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t sp = getRegU32(ctx, 29);
  const uint32_t ra = getRegU32(ctx, 31);

  ::sub_0017C738_0x17c738(rdram, ctx, runtime);

  // When returning to sub_00312D78 at 0x00312FA8:
  if (ra == 0x00312FA8u) {
    // sub_00312D78 stack frame is at sp (0x01FFF130), where its saved $ra is at
    // sp + 0x20
    const uint32_t currentSavedRa = readGuest32(rdram, sp + 0x20u);
    if (currentSavedRa == 0x437F0000u || !isValidGuestCodePtr(currentSavedRa)) {
      std::printf(
          "[nfsmw-init] sub_0017C738: detected corrupted return addr in "
          "sub_00312D78 stack (sp+0x20=0x%08X) -> restoring 0x003136A4\n",
          currentSavedRa);
      writeGuest32(rdram, sp + 0x20u, 0x003136A4u);
      writeGuest32(rdram, sp + 0x24u, 0u);
      std::fflush(stdout);
    }
  }
}

// 0x00312D78: InitEngine / Game systems
void override_sub_00312D78(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  setRegU32(ctx, 4, 0u); // argc = 0
  setRegU32(ctx, 5, 0u); // argv = NULL
  const uint32_t entryRa = getRegU32(ctx, 31);
  const uint32_t entrySp = getRegU32(ctx, 29);
  std::printf(
      "[nfsmw-init] sub_00312D78 (InitEngine) ENTER: ra=0x%08X sp=0x%08X\n",
      entryRa, entrySp);
  std::fflush(stdout);
  ::sub_00312D78_0x312d78(rdram, ctx, runtime);
  std::printf("[nfsmw-init] sub_00312D78 (InitEngine) FINISHED: v0=0x%08X "
              "pc=0x%08X ra=0x%08X\n",
              getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 31));
  const uint32_t safeRa =
      (isValidGuestCodePtr(entryRa) && runtime->hasFunction(entryRa))
          ? entryRa
          : 0x003136A4u;
  if (ctx->pc == 0 || ctx->pc == 0x437F0000u || !isValidGuestCodePtr(ctx->pc)) {
    std::printf("[nfsmw-init] sub_00312D78: fixing corrupted return pc=0x%08X "
                "-> 0x%08X (sp=0x%08X -> 0x%08X)\n",
                ctx->pc, safeRa, getRegU32(ctx, 29), entrySp);
    ctx->pc = safeRa;
    setRegU32(ctx, 31, safeRa);
  }
  if (getRegU32(ctx, 29) != entrySp) {
    setRegU32(ctx, 29, entrySp);
  }
  std::fflush(stdout);
}

// 0x0031BC20: Event/Message Queue Dispatcher
void override_sub_0031BC20(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_dispCount = 0;
  s_dispCount++;
  uint32_t qHead = readGuest32(rdram, 0x00574278u);
  uint32_t qCount = readGuest32(rdram, 0x0057426Cu);

  // Sanitize corrupted circular queue head pointer or underflowed/overflowed
  // count
  if (qHead == 0x78005742u ||
      (qHead != 0x00574278u && (qHead < 0x00100000u || qHead >= 0x08000000u)) ||
      qCount > 10000u) {
    std::printf("[nfsmw-queue] Sanitize corrupted queue: head=0x%08X count=%u "
                "-> resetting to empty (0x00574278)\n",
                qHead, qCount);
    std::fflush(stdout);
    writeGuest32(rdram, 0x00574278u, 0x00574278u);
    writeGuest32(rdram, 0x0057427Cu, 0x00574278u);
    writeGuest32(rdram, 0x0057426Cu, 0u);
    qHead = 0x00574278u;
    qCount = 0u;
  }

  if (s_dispCount <= 10 || (s_dispCount % 100) == 0 || qHead != 0x00574278u) {
    std::printf("[nfsmw-queue] sub_0031BC20 ENTER #%u: head=0x%08X count=%u "
                "ra=0x%08X\n",
                s_dispCount, qHead, qCount, getRegU32(ctx, 31));
    std::fflush(stdout);
  }
  ::sub_0031BC20_0x31bc20(rdram, ctx, runtime);
  const uint32_t qHeadAfter = readGuest32(rdram, 0x00574278u);
  const uint32_t qCountAfter = readGuest32(rdram, 0x0057426Cu);
  if (s_dispCount <= 10 || (s_dispCount % 100) == 0 || qHead != 0x00574278u) {
    std::printf(
        "[nfsmw-queue] sub_0031BC20 EXIT #%u: head=0x%08X count=%u pc=0x%08X\n",
        s_dispCount, qHeadAfter, qCountAfter, ctx->pc);
    std::fflush(stdout);
  }
}

// Helper: pump pending file/async queue (0x00574278) via sub_0031BDA4 before
// marking tasks complete.
static void pumpAsyncFileQueue(uint8_t *rdram, R5900Context *ctx,
                               PS2Runtime *runtime, const char *callerTag) {
  const uint64_t savedA0 = GPR_U64(ctx, 4);
  const uint64_t savedA1 = GPR_U64(ctx, 5);
  const uint64_t savedA2 = GPR_U64(ctx, 6);
  const uint64_t savedA3 = GPR_U64(ctx, 7);
  const uint32_t savedRa = getRegU32(ctx, 31);
  const uint32_t savedPc = ctx->pc;
  const uint32_t zdirBefore = readGuest32(rdram, 0x00574238u);

  for (uint32_t iter = 0; iter < 256u; ++iter) {
    const uint32_t qHead = readGuest32(rdram, 0x00574278u);
    const uint32_t qCount = readGuest32(rdram, 0x0057426Cu);
    if (qCount == 0u || qHead == 0x00574278u || !isValidGuestPtr(qHead)) {
      break;
    }
    const uint32_t prevHead = qHead;
    const uint32_t prevCount = qCount;
    const uint32_t sentinelRa = 0x000FFFFCu;
    setRegU32(ctx, 31, sentinelRa);
    setRegS32(ctx, 2, 0x00570000);
    ctx->pc = 0x0031BDA0u;
    uint32_t steps = 0;
    while (ctx->pc != sentinelRa && steps++ < 4096u) {
      if (!runtime->hasFunction(ctx->pc)) {
        break;
      }
      PS2Runtime::RecompiledFunction fn = runtime->lookupFunction(ctx->pc);
      if (!fn) {
        break;
      }
      fn(rdram, ctx, runtime);
    }
    if (readGuest32(rdram, 0x00574278u) == prevHead &&
        readGuest32(rdram, 0x0057426Cu) == prevCount) {
      break;
    }
  }

  const uint32_t zdirAfter = readGuest32(rdram, 0x00574238u);
  if (zdirBefore != 0u && zdirAfter == 0u) {
    std::printf(
        "[nfsmw-diag] 0x00574238 turned 0 during pumpAsyncFileQueue(%s)\n",
        callerTag);
    std::fflush(stdout);
  }

  setRegU64(ctx, 4, savedA0);
  setRegU64(ctx, 5, savedA1);
  setRegU64(ctx, 6, savedA2);
  setRegU64(ctx, 7, savedA3);
  setRegU32(ctx, 31, savedRa);
  ctx->pc = savedPc;
}

// 0x0031B6D8: Event Queue Node Process Helper (takes $a0 = node/descriptor
// pointer)
void override_sub_0031B6D8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_b6d8Count = 0;
  s_b6d8Count++;
  const uint32_t nodePtr = getRegU32(ctx, 4);
  const uint32_t qCount = readGuest32(rdram, 0x0057426Cu);

  if (nodePtr == 0x78005742u || nodePtr < 0x00100000u ||
      nodePtr >= 0x08000000u) {
    std::printf(
        "[nfsmw-queue] B6D8 #%u: ABORT invalid a0=0x%08X count=%u ra=0x%08X\n",
        s_b6d8Count, nodePtr, qCount, getRegU32(ctx, 31));
    std::fflush(stdout);
    setRegU32(ctx, 2, 0u);
    ctx->pc = getRegU32(ctx, 31);
    return;
  }

  const uint32_t cb = readGuest32(rdram, nodePtr + 24);
  const uint32_t arg = readGuest32(rdram, nodePtr + 28);
  if (s_b6d8Count <= 30 || (s_b6d8Count % 500) == 0) {
    std::printf("[nfsmw-queue] B6D8 #%u: node=0x%08X cb=0x%08X arg=0x%08X "
                "count=%u ra=0x%08X zdirHead=0x%08X\n",
                s_b6d8Count, nodePtr, cb, arg, qCount, getRegU32(ctx, 31),
                readGuest32(rdram, 0x00574238u));
    std::fflush(stdout);
  }
  ::sub_0031B6D8_0x31b6d8(rdram, ctx, runtime);
}

// 0x0031C000: Check async task completion status
void override_sub_0031C000(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t taskPtr = getRegU32(ctx, 4);
  static uint32_t s_checkCount = 0;
  s_checkCount++;

  pumpAsyncFileQueue(rdram, ctx, runtime, "31C000");

  uint32_t rem = 0;
  if (taskPtr != 0 && isValidGuestPtr(taskPtr)) {
    rem = readGuest32(rdram, taskPtr + 32);
  } else {
    rem = readGuest32(rdram, 0x0057426Cu);
  }

  if (s_checkCount <= 15 || (s_checkCount % 100) == 0) {
    std::printf("[nfsmw-task] sub_0031C000 #%u: task=0x%08X rem=%u "
                "zdirHead=0x%08X ra=0x%08X\n",
                s_checkCount, taskPtr, rem, readGuest32(rdram, 0x00574238u),
                getRegU32(ctx, 31));
    std::fflush(stdout);
  }

  // After pumping pending queue callbacks cleanly, clear stalled remainder so
  // WaitForTask won't spin.
  if (taskPtr != 0 && isValidGuestPtr(taskPtr)) {
    writeGuest32(rdram, taskPtr + 32, 0u);
  } else if (rem > 0u) {
    writeGuest32(rdram, 0x0057426Cu, 0u);
    writeGuest32(rdram, 0x00574278u, 0x00574278u);
    writeGuest32(rdram, 0x0057427Cu, 0x00574278u);
  }

  setRegU32(ctx, 2, 1u);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0031BDD8: WaitForAllPendingEvents
void override_sub_0031BDD8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_waitAllCount = 0;
  s_waitAllCount++;
  std::printf("[nfsmw-task] sub_0031BDD8 (WaitForAllPendingEvents) #%u ENTER: "
              "qCount=%u zdirHead=0x%08X ra=0x%08X\n",
              s_waitAllCount, readGuest32(rdram, 0x0057426Cu),
              readGuest32(rdram, 0x00574238u), getRegU32(ctx, 31));
  std::fflush(stdout);

  pumpAsyncFileQueue(rdram, ctx, runtime, "31BDD8");

  if (readGuest32(rdram, 0x0057426Cu) != 0u) {
    writeGuest32(rdram, 0x0057426Cu, 0u);
    writeGuest32(rdram, 0x00574278u, 0x00574278u);
    writeGuest32(rdram, 0x0057427Cu, 0x00574278u);
  }
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0031BEF0: GetFileSize diagnostic wrapper (catches -1 / 0xFFFFFFFF or 0
// lookups)
void override_sub_0031BEF0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t hash = getRegU32(ctx, 4);
  ::sub_0031BEF0_0x31bef0(rdram, ctx, runtime);
  const uint32_t ret = getRegU32(ctx, 2);
  if (ret == 0xFFFFFFFFu || ret == 0u || hash == 0x14C5A53Du ||
      hash == 0x199C049Bu) {
    static uint32_t s_missCount = 0;
    if (++s_missCount <= 40) {
      std::printf("[nfsmw-vfs] GetFileSize #%u: hash=0x%08X -> ret=%d (0x%08X) "
                  "(zdirHead=0x%08X)\n",
                  s_missCount, hash, static_cast<int32_t>(ret), ret,
                  readGuest32(rdram, 0x00574238u));
      std::fflush(stdout);
    }
  }
}

// 0x0031ACD0: ZDIR archive manager init diagnostic wrapper
void override_sub_0031ACD0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  std::printf("[nfsmw-vfs] sub_0031ACD0 ENTER: a0=0x%08X a1=0x%08X ra=0x%08X "
              "objHead=0x%08X zdirMgr=0x%08X\n",
              a0, a1, ra, readGuest32(rdram, 0x00574248u),
              readGuest32(rdram, 0x00574254u));
  std::fflush(stdout);
  ::sub_0031ACD0_0x31acd0(rdram, ctx, runtime);
  std::printf("[nfsmw-vfs] sub_0031ACD0 DONE: v0=0x%08X zdirMgr=0x%08X "
              "objHead=0x%08X\n",
              getRegU32(ctx, 2), readGuest32(rdram, 0x00574254u),
              readGuest32(rdram, 0x00574248u));
  std::fflush(stdout);
}

// 0x0031B088: Load ZDIR.BIN & open ZZDATA*.BIN diagnostic wrapper
void override_sub_0031B088(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t selfPtr = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t a2 = getRegU32(ctx, 6);
  std::printf("[nfsmw-vfs] sub_0031B088 ENTER: self=0x%08X a1=0x%08X a2=0x%08X "
              "ra=0x%08X\n",
              selfPtr, a1, a2, getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_0031B088_0x31b088(rdram, ctx, runtime);
  const uint32_t v0 = getRegU32(ctx, 2);
  const uint32_t cnt =
      isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x18u) : 0u;
  const uint32_t fd0 =
      isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x79Cu) : 0u;
  const uint32_t fd1 =
      isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x7A0u) : 0u;
  const uint32_t fd2 =
      isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x7A4u) : 0u;
  const uint32_t fd3 =
      isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x7A8u) : 0u;
  std::printf("[nfsmw-vfs] sub_0031B088 DONE: v0=%u self=0x%08X entries=%u "
              "zzFds=[0x%X,0x%X,0x%X,0x%X]\n",
              v0, selfPtr, cnt, fd0, fd1, fd2, fd3);
  std::fflush(stdout);
}

static std::string readZdirPath(const uint8_t *rdram, uint32_t ptr) {
  if (!isValidGuestPtr(ptr))
    return "<invalid>";
  const size_t maxLen = std::min<size_t>(160u, getGuestMaxRemainingBytes(ptr));
  const char *p = reinterpret_cast<const char *>(getGuestPtr(rdram, ptr));
  return std::string(p, ::strnlen(p, maxLen));
}

// 0x0031ADE0: ZDirMgr::Open diagnostic wrapper
void override_sub_0031ADE0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_openCalls = 0;
  const uint32_t callIdx = s_openCalls++;
  const bool diag = std::getenv("NFSMW_DIAG") != nullptr;
  const uint32_t selfPtr = getRegU32(ctx, 4);
  const uint32_t pathPtr = getRegU32(ctx, 5);
  const uint32_t flags = getRegU32(ctx, 6);
  const uint32_t outSlot = getRegU32(ctx, 7);
  if (diag && callIdx < 24u) {
    const std::string pathStr = readZdirPath(rdram, pathPtr);
    const uint32_t entriesPtr =
        isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x14u) : 0u;
    const uint32_t count =
        isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x18u) : 0u;
    const uint32_t f1C =
        isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x1Cu) : 0u;
    const uint32_t f20 =
        isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x20u) : 0u;
    const uint32_t fd0 =
        isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x79Cu) : 0u;
    const uint32_t fd1 =
        isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x7A0u) : 0u;
    const uint32_t fd2 =
        isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x7A4u) : 0u;
    const uint32_t fd3 =
        isValidGuestPtr(selfPtr) ? readGuest32(rdram, selfPtr + 0x7A8u) : 0u;
    const uint32_t e0Hash = (isValidGuestPtr(entriesPtr) && count > 0u)
                                ? readGuest32(rdram, entriesPtr)
                                : 0u;
    const uint32_t e0Arc = (isValidGuestPtr(entriesPtr) && count > 0u)
                               ? readGuest32(rdram, entriesPtr + 4u)
                               : 0u;
    std::printf("[nfsmw-zdir] Open#%u ENTER: self=0x%08X path='%s' flags=0x%X "
                "outSlot=0x%08X entries=0x%08X count=%u f1C=%u f20=%u "
                "zzFds=[0x%X,0x%X,0x%X,0x%X] e0=(0x%08X,%u)\n",
                callIdx, selfPtr, pathStr.c_str(), flags, outSlot, entriesPtr,
                count, f1C, f20, fd0, fd1, fd2, fd3, e0Hash, e0Arc);
    std::fflush(stdout);
  }
  ::sub_0031ADE0_0x31ade0(rdram, ctx, runtime);
  if (diag && callIdx < 24u) {
    std::printf("[nfsmw-zdir] Open#%u DONE: v0=%d (0x%08X)\n", callIdx,
                static_cast<int32_t>(getRegU32(ctx, 2)), getRegU32(ctx, 2));
    std::fflush(stdout);
  }
}

// 0x0031B220: ZDirMgr::FindEntry diagnostic wrapper
void override_sub_0031B220(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_findCalls = 0;
  static uint32_t s_qgFindCalls = 0;
  const uint32_t callIdx = s_findCalls++;
  const bool diag = std::getenv("NFSMW_DIAG") != nullptr;
  const uint32_t selfPtr = getRegU32(ctx, 4);
  const uint32_t pathPtr = getRegU32(ctx, 5);
  std::string pathStr;
  const bool logQg = g_inQuickGame && (s_qgFindCalls < 40u);
  if ((diag && callIdx < 24u) || logQg) {
    pathStr = readZdirPath(rdram, pathPtr);
    if (logQg) {
      ++s_qgFindCalls;
      std::printf("[nfsmw-vfs] QG FindEntry #%u: ptr=0x%08X len=%zu '%s'\n",
                  s_qgFindCalls, pathPtr, pathStr.size(), pathStr.c_str());
      std::fflush(stdout);
    }
  }
  ::sub_0031B220_0x31b220(rdram, ctx, runtime);
  if (diag && callIdx < 24u) {
    const uint32_t res = getRegU32(ctx, 2);
    const uint32_t rHash = isValidGuestPtr(res) ? readGuest32(rdram, res) : 0u;
    const uint32_t rArc =
        isValidGuestPtr(res) ? readGuest32(rdram, res + 4u) : 0u;
    const uint32_t rOff =
        isValidGuestPtr(res) ? readGuest32(rdram, res + 8u) : 0u;
    const uint32_t rSize =
        isValidGuestPtr(res) ? readGuest32(rdram, res + 12u) : 0u;
    std::printf("[nfsmw-zdir] FindEntry#%u: self=0x%08X path='%s' -> 0x%08X "
                "(hash=0x%08X arc=%u off=0x%X size=%u)\n",
                callIdx, selfPtr, pathStr.c_str(), res, rHash, rArc, rOff,
                rSize);
    std::fflush(stdout);
  }
}

// 0x0048FBF8: RealFile exists check diagnostic wrapper
void override_sub_0048FBF8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t namePtr = getRegU32(ctx, 4);
  std::string fname = "<invalid>";
  if (isValidGuestPtr(namePtr)) {
    const size_t maxLen =
        std::min<size_t>(128u, getGuestMaxRemainingBytes(namePtr));
    const char *p = reinterpret_cast<const char *>(getGuestPtr(rdram, namePtr));
    size_t len = 0;
    while (len < maxLen && p[len] != '\0')
      ++len;
    fname.assign(p, len);
  }
  ::sub_0048FBF8_0x48fbf8(rdram, ctx, runtime);
  const uint32_t ret = getRegU32(ctx, 2);
  if (fname.find("ZZDATA") != std::string::npos ||
      fname.find("ZDIR") != std::string::npos ||
      fname.find("IRX") != std::string::npos) {
    std::printf("[nfsmw-vfs] RealFile_Exists('%s') -> %u (0x%08X)\n",
                fname.c_str(), ret, ret);
    std::fflush(stdout);
  }
}

// Watchpoints to find what zeroes zdirHead (0x00574238) inside PUMP #3
void override_sub_0015E200(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t before = readGuest32(rdram, 0x00574238u);
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t a2 = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  ::sub_0015E200_0x15e200(rdram, ctx, runtime);
  const uint32_t after = readGuest32(rdram, 0x00574238u);
  if (before != 0u && after == 0u) {
    std::printf("[nfsmw-watch] zdirHead ZEROED inside sub_0015E200! dst=0x%08X "
                "src=0x%08X len=0x%X ra=0x%08X\n",
                a0, a1, a2, ra);
    std::fflush(stdout);
  }
}

void override_sub_0031A0E0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t before = readGuest32(rdram, 0x00574238u);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t c421c = readGuest32(rdram, 0x0057421Cu);
  const uint32_t q4220 = readGuest32(rdram, 0x00574220u);
  const uint32_t q4224 = readGuest32(rdram, 0x00574224u);
  const uint32_t q4228 = readGuest32(rdram, 0x00574228u);
  const uint32_t q422c = readGuest32(rdram, 0x0057422Cu);
  uint32_t cb2c = 0, cb30 = 0, cb34 = 0, cb38 = 0, st40 = 0;
  if (q4228 >= 0x00100000u && q4228 < 0x08000000u) {
    cb2c = readGuest32(rdram, q4228 + 0x2Cu);
    cb30 = readGuest32(rdram, q4228 + 0x30u);
    cb34 = readGuest32(rdram, q4228 + 0x34u);
    cb38 = readGuest32(rdram, q4228 + 0x38u);
    st40 = readGuest32(rdram, q4228 + 0x40u);
  }
  ::sub_0031A0E0_0x31a0e0(rdram, ctx, runtime);
  const uint32_t after = readGuest32(rdram, 0x00574238u);
  if (before != 0u && after == 0u) {
    std::printf("[nfsmw-watch] zdirHead ZEROED inside sub_0031A0E0! ra=0x%08X "
                "421C=%u 4220=0x%08X 4224=0x%08X s0=0x%08X 422C=0x%08X "
                "(s0+2C=0x%08X +30=0x%08X +34=0x%08X +38=0x%08X +40=0x%08X) "
                "after:421C=%u 4228=0x%08X\n",
                ra, c421c, q4220, q4224, q4228, q422c, cb2c, cb30, cb34, cb38,
                st40, readGuest32(rdram, 0x0057421Cu),
                readGuest32(rdram, 0x00574228u));
    std::fflush(stdout);
  }
}

void override_sub_0031A2B0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t before = readGuest32(rdram, 0x00574238u);
  const uint32_t ra = getRegU32(ctx, 31);
  ::sub_0031A2B0_0x31a2b0(rdram, ctx, runtime);
  const uint32_t after = readGuest32(rdram, 0x00574238u);
  if (before != 0u && after == 0u) {
    std::printf(
        "[nfsmw-watch] zdirHead ZEROED inside sub_0031A2B0! ra=0x%08X\n", ra);
    std::fflush(stdout);
  }
}

// 0x003146C0: Decrement refcount/field at +0x2C (unsplit leaf inside
// sub_003145D8)
void override_sub_003146C0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t obj = getRegU32(ctx, 4);
  int32_t val = -1;
  if (isValidGuestPtr(obj)) {
    val = static_cast<int32_t>(readGuest32(rdram, obj + 0x2Cu)) - 1;
    writeGuest32(rdram, obj + 0x2Cu, static_cast<uint32_t>(val));
  }
  setRegS32(ctx, 2, val);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x00316760: Tail-call thunk: sub_00316770(0x00573E28)
void override_sub_00316760(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  setRegU32(ctx, 4, 0x00573E28u);
  ctx->pc = 0x00316770u;
  ::sub_00316770_0x316770(rdram, ctx, runtime);
}

// 0x00327DB0: Tail-call thunk: j sub_00316298
void override_sub_00327DB0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  ctx->pc = 0x00316298u;
  ::sub_00316298_0x316298(rdram, ctx, runtime);
}

void override_sub_0048C818(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (!isDiagEnabled()) {
    ::sub_0048C818_0x48c818(rdram, ctx, runtime);
    return;
  }
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t pool = readGuest32(rdram, 0x005CBDDCu);
  const bool poolOk = isValidGuestPtr(pool);
  const uint32_t pHead = poolOk ? readGuest32(rdram, pool + 0u) : 0u;
  const uint32_t pTail = poolOk ? readGuest32(rdram, pool + 4u) : 0u;
  const uint32_t pCount = poolOk ? readGuest32(rdram, pool + 8u) : 0u;
  const uint32_t pHeadNext =
      isValidGuestPtr(pHead) ? readGuest32(rdram, pHead) : 0u;
  ::sub_0048C818_0x48c818(rdram, ctx, runtime);
  const uint32_t ret = getRegU32(ctx, 2);
  if (ret == 0u || a0 == 0x48u) {
    const uint32_t aHead = poolOk ? readGuest32(rdram, pool + 0u) : 0u;
    const uint32_t aTail = poolOk ? readGuest32(rdram, pool + 4u) : 0u;
    const uint32_t aCount = poolOk ? readGuest32(rdram, pool + 8u) : 0u;
    NFSMW_LOG("[nfsmw-vfs] sub_0048C818(size=0x%X) -> 0x%08X (pool=0x%08X "
              "before[head=0x%08X(*=0x%08X) tail=0x%08X cnt=%u] "
              "after[head=0x%08X tail=0x%08X cnt=%u] ra=0x%08X)\n",
              a0, ret, pool, pHead, pHeadNext, pTail, pCount, aHead, aTail,
              aCount, ra);
  }
}

void override_sub_0048D638(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (!isDiagEnabled()) {
    ::sub_0048D638_0x48d638(rdram, ctx, runtime);
    return;
  }
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t pool = readGuest32(rdram, 0x005CBDDCu);
  const bool poolOk = isValidGuestPtr(pool);
  const uint32_t bHead = poolOk ? readGuest32(rdram, pool + 0u) : 0u;
  const uint32_t bTail = poolOk ? readGuest32(rdram, pool + 4u) : 0u;
  const uint32_t bCount = poolOk ? readGuest32(rdram, pool + 8u) : 0u;
  ::sub_0048D638_0x48d638(rdram, ctx, runtime);
  const uint32_t ret = getRegU32(ctx, 2);
  const uint32_t aHead = poolOk ? readGuest32(rdram, pool + 0u) : 0u;
  const uint32_t aTail = poolOk ? readGuest32(rdram, pool + 4u) : 0u;
  const uint32_t aCount = poolOk ? readGuest32(rdram, pool + 8u) : 0u;
  static uint32_t sLog = 0u;
  if (sLog++ < 16u || aHead != bHead || aTail != bTail || aCount != bCount) {
    NFSMW_LOG("[nfsmw-vfs] sub_0048D638(h=0x%08X) -> %d (pool "
              "before[0x%08X,0x%08X,%u] after[0x%08X,0x%08X,%u] ra=0x%08X)\n",
              a0, static_cast<int32_t>(ret), bHead, bTail, bCount, aHead,
              aTail, aCount, ra);
  }
}

void override_sub_0048D7F8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (isDiagEnabled()) {
    static uint32_t sLog = 0u;
    if (sLog++ < 16u) {
      NFSMW_LOG("[nfsmw-vfs] sub_0048D7F8 ENTER(h=0x%08X ra=0x%08X sp=0x%08X)\n",
                getRegU32(ctx, 4), getRegU32(ctx, 31), getRegU32(ctx, 29));
    }
  }
  ::sub_0048D7F8_0x48d7f8(rdram, ctx, runtime);
}

void override_sub_0048D820(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (isDiagEnabled()) {
    const uint32_t a0 = getRegU32(ctx, 4);
    const uint32_t a1 = getRegU32(ctx, 5);
    const uint32_t a2 = getRegU32(ctx, 6);
    const uint32_t ra = getRegU32(ctx, 31);
    const uint32_t dev = readGuest32(rdram, 0x005CBDDCu);
    const uint32_t slots =
        isValidGuestPtr(dev) ? readGuest32(rdram, dev + 0x74u) : 0u;
    const uint32_t slot =
        isValidGuestPtr(slots) ? (slots + (a0 & 0xFFu) * 0x74u) : 0u;
    const uint32_t slotAct =
        isValidGuestPtr(slot) ? readGuest32(rdram, slot + 4u) : 0u;
    const uint32_t slotCur =
        isValidGuestPtr(slot) ? readGuest32(rdram, slot + 0xCu) : 0u;
    const uint32_t rdram4 = readGuest32(rdram, 4u);
    static uint32_t sLog = 0u;
    if (sLog++ < 16u) {
      NFSMW_LOG("[nfsmw-vfs] sub_0048D820 ENTER(h=0x%08X cb=0x%08X a2=0x%08X "
                "slot=0x%08X act=%u cur=0x%08X r4=0x%08X ra=0x%08X)\n",
                a0, a1, a2, slot, slotAct, slotCur, rdram4, ra);
    }
  }
  ::sub_0048D820_0x48d820(rdram, ctx, runtime);
}

void override_sub_0048CDD8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t a2 = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  ::sub_0048CDD8_0x48cdd8(rdram, ctx, runtime);
  if (isDiagEnabled()) {
    static uint32_t sLog = 0u;
    if (sLog++ < 16u) {
      const uint32_t ret = getRegU32(ctx, 2);
      const uint32_t st = isValidGuestPtr(a2) ? readGuest32(rdram, a2) : 0xDEADu;
      const uint32_t ret4 = isValidGuestPtr(ret) ? readGuest32(rdram, ret + 4u)
                                                 : readGuest32(rdram, 4u);
      NFSMW_LOG("[nfsmw-vfs] sub_0048CDD8(slot=0x%08X h=0x%08X stPtr=0x%08X "
                "ra=0x%08X) -> node=0x%08X st=%d n+4=0x%08X\n",
                a0, a1, a2, ra, ret, static_cast<int32_t>(st), ret4);
    }
  }
}

void override_sub_0048D9B8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  ::sub_0048D9B8_0x48d9b8(rdram, ctx, runtime);
  if (isDiagEnabled()) {
    static uint32_t sLog = 0u;
    if (sLog++ < 16u) {
      const uint32_t ret = getRegU32(ctx, 2);
      const uint32_t v0PtrVal =
          isValidGuestPtr(ret) ? readGuest32(rdram, ret) : 0xDEAD0000u;
      NFSMW_LOG("[nfsmw-vfs] sub_0048D9B8(a0=0x%08X ra=0x%08X) -> 0x%08X "
                "(*ret=0x%08X)\n",
                a0, ra, ret, v0PtrVal);
    }
  }
}

void override_sub_0048D720(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t pool = readGuest32(rdram, 0x005CBDDCu);
  const bool poolOk = isValidGuestPtr(pool);
  const uint32_t slots = poolOk ? readGuest32(rdram, pool + 0x74u) : 0u;
  const uint32_t slotIdx = a0 & 0xFFu;
  const uint32_t slot = isValidGuestPtr(slots) ? (slots + slotIdx * 0x74u) : 0u;
  const uint32_t qHead =
      isValidGuestPtr(slot) ? readGuest32(rdram, slot + 0x1Cu) : 0u;
  const uint32_t qTail =
      isValidGuestPtr(slot) ? readGuest32(rdram, slot + 0x20u) : 0u;
  const uint32_t qCnt =
      isValidGuestPtr(slot) ? readGuest32(rdram, slot + 0x24u) : 0u;
  bool foundInDone = false;
  for (uint32_t cur = qHead, step = 0; isValidGuestPtr(cur) && step < 256u;
       ++step) {
    if (readGuest32(rdram, cur + 4u) == a0) {
      foundInDone = true;
      break;
    }
    cur = readGuest32(rdram, cur + 0u);
  }
  if (a0 == 0u || !foundInDone) {
    NFSMW_LOG(
        "[nfsmw-vfs] sub_0048D720 GUARD: skipping invalid/missing handle "
        "h=0x%08X (slot=0x%08X qHead=0x%08X qCnt=%u ra=0x%08X)\n",
        a0, slot, qHead, qCnt, ra);
    setReturnS32(ctx, 0);
    ctx->pc = ra;
    return;
  }
  if (!isDiagEnabled()) {
    ::sub_0048D720_0x48d720(rdram, ctx, runtime);
    return;
  }
  const uint32_t bHead = poolOk ? readGuest32(rdram, pool + 0u) : 0u;
  const uint32_t bTail = poolOk ? readGuest32(rdram, pool + 4u) : 0u;
  const uint32_t bCount = poolOk ? readGuest32(rdram, pool + 8u) : 0u;
  ::sub_0048D720_0x48d720(rdram, ctx, runtime);
  const uint32_t ret = getRegU32(ctx, 2);
  const uint32_t aHead = poolOk ? readGuest32(rdram, pool + 0u) : 0u;
  const uint32_t aTail = poolOk ? readGuest32(rdram, pool + 4u) : 0u;
  const uint32_t aCount = poolOk ? readGuest32(rdram, pool + 8u) : 0u;
  const uint32_t aQHead =
      isValidGuestPtr(slot) ? readGuest32(rdram, slot + 0x1Cu) : 0u;
  static uint32_t sLog = 0u;
  if (sLog++ < 16u || aHead != bHead || aTail != bTail || aCount != bCount) {
    NFSMW_LOG("[nfsmw-vfs] sub_0048D720(h=0x%08X) -> %d "
              "(pool[0x%08X,0x%08X,%u]->[0x%08X,0x%08X,%u] "
              "doneQ:0x%08X->0x%08X tail=0x%08X cnt=%u ra=0x%08X)\n",
              a0, static_cast<int32_t>(ret), bHead, bTail, bCount, aHead,
              aTail, aCount, qHead, aQHead, qTail, qCnt, ra);
  }
}

void override_sub_0048C490(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t a2 = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  ::sub_0048C490_0x48c490(rdram, ctx, runtime);
  if (isDiagEnabled()) {
    static uint32_t sLog = 0u;
    if (sLog++ < 16u) {
      NFSMW_LOG("[nfsmw-vfs] sub_0048C490(q=0x%08X, key=0x%08X, opt=%u) -> "
                "0x%08X (ra=0x%08X)\n",
                a0, a1, a2, getRegU32(ctx, 2), ra);
    }
  }
}

void override_sub_0048E8C8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (!isDiagEnabled()) {
    ::sub_0048E8C8_0x48e8c8(rdram, ctx, runtime);
    return;
  }
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t f8 = isValidGuestPtr(a0) ? readGuest32(rdram, a0 + 8u) : 0u;
  const uint32_t f10 = isValidGuestPtr(a0) ? readGuest32(rdram, a0 + 16u) : 0u;
  const uint32_t f30 = isValidGuestPtr(a0) ? readGuest32(rdram, a0 + 48u) : 0u;
  ::sub_0048E8C8_0x48e8c8(rdram, ctx, runtime);
  const uint32_t ret = getRegU32(ctx, 2);
  static uint32_t sLog = 0u;
  if (sLog++ < 16u) {
    NFSMW_LOG("[nfsmw-vfs] sub_0048E8C8(obj=0x%08X f8=%u fd=%d buf=0x%08X) "
              "-> 0x%08X (ra=0x%08X)\n",
              a0, f8, static_cast<int32_t>(f10), f30, ret, ra);
  }
}

// 0x00242C58: Embedded thunk inside sub_00242B88 ($a0 = $a1; j 0x00294B58)
void override_sub_00242C58(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  setRegU64(ctx, 4, GPR_U64(ctx, 5));
  ctx->pc = 0x00294B58u;
  ::sub_00294B58_0x294b58(rdram, ctx, runtime);
}

// 0x001FD9F8: Device/Type size lookup (switch jump table replacement)
void override_sub_001FD9F8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);

  uint32_t ret = 0u;
  switch (a0) {
  case 0:
  case 27:
  case 36:
  case 44:
  case 48:
    ret = 32u;
    break;
  case 1:
  case 49:
    ret = 24u;
    break;
  case 2:
  case 10:
  case 50:
  case 58:
    ret = 16u;
    break;
  case 19:
    ret = 8u;
    break;
  case 20:
    ret = 4u;
    break;
  default:
    ret = 0u;
    break;
  }

  setReturnU32(ctx, ret);
  ctx->pc = ra;
}

// 0x00296480: Controller/Device/View update
void override_sub_00296480(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t saved_ra = getRegU32(ctx, 31);
  const uint32_t saved_sp = getRegU32(ctx, 29);
  const uint32_t obj = getRegU32(ctx, 4); // a0 -> s2

  if (obj == 0u || !isValidGuestPtr(obj)) {
    ctx->pc = saved_ra;
    return;
  }

  const uint32_t a2_ptr = readGuest32(rdram, obj + 0x118u);
  if (a2_ptr == 0u || !isValidGuestPtr(a2_ptr)) {
    writeGuest32(rdram, obj + 4u, 0u);
    writeGuest32(rdram, obj + 0x5264u, 0u);
    writeGuest32(rdram, obj + 0xE0u, 0u);
  } else {
    const uint32_t vtable = readGuest32(rdram, a2_ptr);
    if (vtable == 0u || !isValidGuestPtr(vtable)) {
      writeGuest32(rdram, obj + 4u, 0u);
      writeGuest32(rdram, obj + 0x5264u, 0u);
      writeGuest32(rdram, obj + 0xE0u, 0u);
    } else {
      auto checkCallback = [&](uint32_t offset) -> bool {
        const uint32_t fn = readGuest32(rdram, vtable + offset);
        return (fn != 0u && isValidGuestCodePtr(fn) &&
                runtime->hasFunction(fn));
      };

      if (!checkCallback(0x94u)) {
        writeGuest32(rdram, obj + 4u, 0u);
      }
      if (!checkCallback(0xC4u) || !checkCallback(0xCCu)) {
        writeGuest32(rdram, obj + 0x5264u, 0u);
      }
      if (!checkCallback(0x8Cu)) {
        writeGuest32(rdram, obj + 0xE0u, 0u);
      }
    }
  }

  ::sub_00296480_0x296480(rdram, ctx, runtime);

  if (ctx->pc < 0x00100000u || ctx->pc >= 0x00540000u) {
    ctx->pc = saved_ra;
    setRegU32(ctx, 29, saved_sp);
  }
}

// 0x002436D8: Device controller tick dispatch (tail-calls sub_00296480)
void override_sub_002436D8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t saved_ra = getRegU32(ctx, 31);
  const uint32_t saved_sp = getRegU32(ctx, 29);
  const uint32_t a0 = getRegU32(ctx, 4);

  if (a0 != 0u && isValidGuestPtr(a0)) {
    const uint32_t obj = readGuest32(rdram, a0);
    if (obj != 0u && isValidGuestPtr(obj)) {
      const uint32_t a2_ptr = readGuest32(rdram, obj + 0x118u);
      if (a2_ptr == 0u || !isValidGuestPtr(a2_ptr)) {
        writeGuest32(rdram, obj + 4u, 0u);
        writeGuest32(rdram, obj + 0x5264u, 0u);
        writeGuest32(rdram, obj + 0xE0u, 0u);
      }
    }
  }

  ::sub_002436D8_0x2436d8(rdram, ctx, runtime);

  if (ctx->pc < 0x00100000u || ctx->pc >= 0x00540000u) {
    ctx->pc = saved_ra;
    setRegU32(ctx, 29, saved_sp);
  }
}

// 0x00243730: Device controller tick dispatch alternate (tail-calls
// sub_00296480)
void override_sub_00243730(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t saved_ra = getRegU32(ctx, 31);
  const uint32_t saved_sp = getRegU32(ctx, 29);
  const uint32_t a0 = getRegU32(ctx, 4);

  if (a0 != 0u && isValidGuestPtr(a0)) {
    const uint32_t obj = readGuest32(rdram, a0);
    if (obj != 0u && isValidGuestPtr(obj)) {
      const uint32_t a2_ptr = readGuest32(rdram, obj + 0x118u);
      if (a2_ptr == 0u || !isValidGuestPtr(a2_ptr)) {
        writeGuest32(rdram, obj + 4u, 0u);
        writeGuest32(rdram, obj + 0x5264u, 0u);
        writeGuest32(rdram, obj + 0xE0u, 0u);
      }
    }
  }

  ::sub_00243730_0x243730(rdram, ctx, runtime);

  if (ctx->pc < 0x00100000u || ctx->pc >= 0x00540000u) {
    ctx->pc = saved_ra;
    setRegU32(ctx, 29, saved_sp);
  }
}

// 0x01000000: Stub for unmapped guest call target
void override_stub_01000000(uint8_t *rdram, R5900Context *ctx,
                            PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  ctx->pc = ra;
}

// NFSMW-Port: 0x00203118, 0x002031F0, 0x002032F0, 0x001FC5E8, 0x001FC550,
// 0x001FC608, 0x001FCF10, 0x00205B78, 0x00204368 run natively in C++

// 0x00155FF0: Attribute / Chunk Vault Parser
void override_sub_00155FF0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t s1 = getRegU32(ctx, 4);       // a0
  const uint32_t a1 = getRegU32(ctx, 5);       // a1
  const uint32_t a2 = getRegU32(ctx, 6);       // a2
  const uint32_t bufStart = getRegU32(ctx, 7); // a3
  uint32_t bufLen = getRegU32(ctx, 8);         // t0
  const uint32_t ra = getRegU32(ctx, 31);

  static uint32_t s_ff0Count = 0;
  s_ff0Count++;
  if (s_ff0Count <= 20 || (s_ff0Count % 100) == 0) {
    NFSMW_LOG("[nfsmw-chunks] sub_00155FF0 #%u ENTER: s1=0x%08X a1=0x%08X "
              "a2=0x%08X buf=0x%08X len=%u ra=0x%08X\n",
              s_ff0Count, s1, a1, a2, bufStart, bufLen, ra);
  }

  if (bufStart != 0 && isValidGuestPtr(bufStart) && bufLen > 0) {
    uint32_t cur = bufStart;
    const uint32_t end = bufStart + bufLen;
    int count = 0;
    while (cur + 8 <= end) {
      const uint32_t tag = readGuest32(rdram, cur);
      const uint32_t sz = readGuest32(rdram, cur + 4);

      // If zero padding or invalid size reached, clamp buffer length to end of
      // valid chunks
      if (sz < 8 || cur + sz > end) {
        if (tag == 0 || sz == 0) {
          NFSMW_LOG("[nfsmw-chunks] sub_00155FF0 #%u: End of chunks / "
                    "zero-padding at 0x%08X (clamping len from %u to %u)\n",
                    s_ff0Count, cur, bufLen, cur - bufStart);
          bufLen = cur - bufStart;
          setRegU32(ctx, 8, bufLen); // Update $t0
        }
        break;
      }
      cur += sz;
      count++;
    }
  }

  ::sub_00155FF0_0x155ff0(rdram, ctx, runtime);

  if (s_ff0Count <= 20 || (s_ff0Count % 100) == 0) {
    NFSMW_LOG("[nfsmw-chunks] sub_00155FF0 #%u DONE: v0=0x%08X pc=0x%08X\n",
              s_ff0Count, getRegU32(ctx, 2), ctx->pc);
  }
}

// 0x001504F8: HashTable / Bucket Manager
void override_sub_001504F8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t a2 = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  static uint32_t s_hCount = 0;
  s_hCount++;
  NFSMW_LOG("[nfsmw-hash] sub_001504F8 #%u ENTER: a0=0x%08X a1=0x%08X a2=%u "
            "ra=0x%08X\n",
            s_hCount, a0, a1, a2, ra);

  if (a2 == 0 || (a0 == 0 && a1 == 0)) {
    NFSMW_LOG("[nfsmw-hash] sub_001504F8 #%u bypassed (a2=0 or null "
              "table/buffer): a0=0x%08X a1=0x%08X a2=%u (ra=0x%08X)\n",
              s_hCount, a0, a1, a2, ra);
    setRegU32(ctx, 2, 0u);
    ctx->pc = ra;
    return;
  }

  if (a0 != 0 && isValidGuestPtr(a0)) {
    const uint32_t s0 = readGuest32(rdram, a0 + 8);
    if (s0 != 0 && isValidGuestPtr(s0)) {
      const uint32_t curBuf = readGuest32(rdram, s0 + 0x1C);
      const uint32_t curCap = readGuest32(rdram, s0 + 0x20);
      NFSMW_LOG("[nfsmw-hash]   s0=0x%08X curBuf=0x%08X curCap=%u\n", s0,
                curBuf, curCap);
    }
  }

  ::sub_001504F8_0x1504f8(rdram, ctx, runtime);

  NFSMW_LOG("[nfsmw-hash] sub_001504F8 #%u DONE: v0=0x%08X pc=0x%08X\n",
            s_hCount, getRegU32(ctx, 2), ctx->pc);
}

// 0x00385FF0: EA Engine CommandLine / System Init
void override_sub_00385FF0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  // Enforce clean argc = 0 so engine does not iterate uninitialized argv
  setRegU32(ctx, 4, 0u);
  setRegU32(ctx, 5, 0u);
  std::printf(
      "[nfsmw-init] sub_00385FF0 (CommandLine/System Init) ENTER: ra=0x%08X\n",
      getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_00385FF0_0x385ff0(rdram, ctx, runtime);
  std::printf("[nfsmw-init] sub_00385FF0 (CommandLine/System Init) DONE: "
              "v0=0x%08X pc=0x%08X\n",
              getRegU32(ctx, 2), ctx->pc);
  std::fflush(stdout);
}

// 0x00386910: Process IRX Modules Bundle
void override_sub_00386910(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t buf = GPR_U32(ctx, 4);  // a0
  const uint32_t size = GPR_U32(ctx, 5); // a1
  const uint32_t ra = getRegU32(ctx, 31);
  std::printf("[nfsmw-irx] sub_00386910 (Load IRX Bundle) ENTER: buf=0x%08X "
              "size=%u ra=0x%08X\n",
              buf, size, ra);
  // On native PC port, IRX modules are PS2 IOP hardware binaries.
  // We do not run IOP hardware or load IRX modules onto PC, so we immediately
  // return success (1)!
  setReturnS32(ctx, 1);
  ctx->pc = ra;
  std::printf("[nfsmw-irx] sub_00386910 bypassed -> returning 1 (success)\n");
  std::fflush(stdout);
}

// 0x00317560: Load GLOBAL\GLOBALA.BUN
void override_sub_00317560(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf(
      "[nfsmw-bundle] sub_00317560 (Load GLOBALA.BUN) ENTER: ra=0x%08X\n",
      getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_00317560_0x317560(rdram, ctx, runtime);
  std::printf(
      "[nfsmw-bundle] sub_00317560 (Load GLOBALA.BUN) DONE: v0=0x%08X\n",
      getRegU32(ctx, 2));
  std::fflush(stdout);
}

// 0x00317598: Scene and render setup (calls 0x20B2E8)
void override_sub_00317598(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t saved_ra = getRegU32(ctx, 31);
  const uint32_t saved_sp = getRegU32(ctx, 29);
  std::printf("[nfsmw-scene] sub_00317598 (SceneSetup & Render) ENTER: "
              "ra=0x%08X sp=0x%08X\n",
              saved_ra, saved_sp);
  std::fflush(stdout);

  ::sub_00317598_0x317598(rdram, ctx, runtime);

  const uint32_t final_ra = getRegU32(ctx, 31);
  const uint32_t final_sp = getRegU32(ctx, 29);
  std::printf("[nfsmw-scene] sub_00317598 (SceneSetup & Render) DONE: "
              "v0=0x%08X pc=0x%08X ra=0x%08X (saved_ra=0x%08X) sp=0x%08X\n",
              getRegU32(ctx, 2), ctx->pc, final_ra, saved_ra, final_sp);
  std::fflush(stdout);

  if (ctx->pc == 0 || final_ra == 0) {
    std::printf(
        "[nfsmw-scene] sub_00317598: fixing up return pc to saved_ra=0x%08X\n",
        saved_ra);
    std::fflush(stdout);
    ctx->pc = saved_ra;
    setRegU32(ctx, 31, saved_ra);
    setRegU32(ctx, 29, saved_sp);
  }
}

// 0x00317160: Scene step coordinator
void override_sub_00317160(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);

  if (!isValidGuestPtr(a0)) {
    // Null or invalid bundle/table pointer: cannot search scene in null bundle
    NFSMW_LOG("[nfsmw-scene] sub_00317160: a0=0x%08X invalid/null -> returning "
              "0xFFFFFFFF\n",
              a0);
    setReturnU32(ctx, 0xFFFFFFFFu); // -1: not found
    ctx->pc = ra;
    return;
  }

  ::sub_00317160_0x317160(rdram, ctx, runtime);
}

// 0x00153A58: Attrib/Object Table Sorter & Initializer
void override_sub_00153A58(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t initFlag = readGuest32(rdram, 0x005386A4u);
  const uint32_t ra = getRegU32(ctx, 31);
  if (initFlag != 0u) {
    setReturnU32(ctx, initFlag);
    ctx->pc = ra;
    return;
  }

  const uint32_t a3 = readGuest32(rdram, 0x00573D7Cu);
  if (!isValidGuestPtr(a3)) {
    std::printf("[nfsmw-attrib] sub_00153A58 bypassed: 0x00573D7C is "
                "null/invalid (0x%08X, ra=0x%08X)\n",
                a3, ra);
    std::fflush(stdout);
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }

  ::sub_00153A58_0x153a58(rdram, ctx, runtime);
}

// 0x003D3020: Global entity/object list iterator (guards against uninitialized
// circular sentinel loop)
void override_sub_003D3020(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t head = 0x0058B4F8u;
  uint32_t cur = readGuest32(rdram, head);
  const uint32_t ra = getRegU32(ctx, 31);
  if (cur == 0u || cur == 0xEEEEEEEEu || cur == head) {
    writeGuest32(rdram, head, head);
    writeGuest32(rdram, head + 4u, head);
    ctx->pc = ra;
    return;
  }

  ::sub_003D3020_0x3d3020(rdram, ctx, runtime);
}

// 0x003D2FC0: Global entity/object list search (guards against uninitialized
// circular sentinel loop)
void override_sub_003D2FC0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t head = 0x0058B4F8u;
  uint32_t cur = readGuest32(rdram, head);
  const uint32_t ra = getRegU32(ctx, 31);
  if (cur == 0u || cur == 0xEEEEEEEEu || cur == head) {
    writeGuest32(rdram, head, head);
    writeGuest32(rdram, head + 4u, head);
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }

  ::sub_003D2FC0_0x3d2fc0(rdram, ctx, runtime);
}

// 0x003D3180: Unsplit function inside sub_003D3128 (registers 0x00034201 chunk
// at 0x0058B510/0x0058B514)
void override_sub_003D3180(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (!isValidGuestPtr(a0) || readGuest32(rdram, a0) != 0x00034201u) {
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }
  const uint32_t byteSize = readGuest32(rdram, a0 + 4u);
  const uint32_t count = byteSize / 0x120u;
  writeGuest32(rdram, 0x0058B510u, a0 + 8u);
  writeGuest32(rdram, 0x0058B514u, count);
  setReturnU32(ctx, 1u);
  ctx->pc = ra;
}

// 0x003D32C8: Unsplit unloader inside sub_003D3128 (clears
// 0x0058B510/0x0058B514 for 0x00034201 chunk)
void override_sub_003D32C8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (!isValidGuestPtr(a0) || readGuest32(rdram, a0) != 0x00034201u) {
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }
  writeGuest32(rdram, 0x0058B510u, 0u);
  writeGuest32(rdram, 0x0058B514u, 0u);
  setReturnU32(ctx, 1u);
  ctx->pc = ra;
}

// 0x00337B88..0x00337D00: Fixup/relocate resource pack (funcmap split across
// branch delay slot at 0x00337B94)
void override_sub_00337B88(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t t0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (!isValidGuestPtr(t0)) {
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }

  const uint32_t t2 = t0 + 16u;
  if (readGuest32(rdram, t0 + 8u) == 0u) {
    const int32_t t1 = static_cast<int32_t>(readGuest32(rdram, t0 + 4u));
    const uint32_t entryTable = t2 + static_cast<uint32_t>(t1) * 48u;
    const int32_t t3 =
        isValidGuestPtr(entryTable)
            ? static_cast<int32_t>(readGuest32(rdram, entryTable))
            : 0;
    if (t3 > 0) {
      uint32_t v1 = entryTable + 16u;
      for (int32_t i = 0; i < t3; ++i) {
        if (!isValidGuestPtr(v1 + 12u)) {
          break;
        }
        const uint32_t v0 = v1 + 16u;
        const int32_t a2 = static_cast<int32_t>(readGuest32(rdram, v1));
        writeGuest32(rdram, v1 + 12u, v0);
        v1 = v0 + static_cast<uint32_t>(a2 << 4);
      }
    }
    writeGuest32(rdram, t0 + 8u, 1u);
  }

  const int32_t t1 = static_cast<int32_t>(readGuest32(rdram, t0 + 4u));
  const uint32_t entryTable = t2 + static_cast<uint32_t>(t1) * 48u;
  const int32_t count =
      isValidGuestPtr(entryTable)
          ? static_cast<int32_t>(readGuest32(rdram, entryTable))
          : 0;
  if (count > 0) {
    uint32_t cur = entryTable + 16u;
    for (int32_t i = 0; i < count; ++i) {
      if (!isValidGuestPtr(cur + 12u)) {
        break;
      }
      const uint32_t n = readGuest32(rdram, cur);
      const uint32_t dataPtr = cur + 16u;
      writeGuest32(rdram, cur + 12u, dataPtr);
      cur = dataPtr + (n << 4);
    }
  }
  if (t1 > 0) {
    uint32_t backPtr = t2 + 0x2Cu;
    for (int32_t i = 0; i < t1; ++i) {
      if (!isValidGuestPtr(backPtr)) {
        break;
      }
      writeGuest32(rdram, backPtr, t0);
      backPtr += 0x30u;
    }
  }
  setReturnU32(ctx, (t1 > 0) ? 0u : 1u);
  ctx->pc = ra;
}

// 0x001F5CD0: Task/timer manager loop (guards against uninitialized circular
// sentinel loop at 0x00544D38)
void override_sub_001F5CD0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t head = 0x00544D38u;
  uint32_t cur = readGuest32(rdram, head);
  if (cur == 0u || cur == 0xEEEEEEEEu) {
    writeGuest32(rdram, 0x00544D38u, 0x00544D38u);
    writeGuest32(rdram, 0x00544D3Cu, 0x00544D38u);
  }
  ::sub_001F5CD0_0x1f5cd0(rdram, ctx, runtime);
}

// 0x0015C1B8: Global task/callback list iterator (guards against uninitialized
// circular sentinel loop)
void override_sub_0015C1B8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t head = 0x00538728u;
  uint32_t cur = readGuest32(rdram, head);
  const uint32_t ra = getRegU32(ctx, 31);
  if (cur == 0u || cur == 0xEEEEEEEEu || cur == head) {
    writeGuest32(rdram, head, head);
    writeGuest32(rdram, head + 4u, head);
    ctx->pc = ra;
    return;
  }

  ::sub_0015C1B8_0x15c1b8(rdram, ctx, runtime);
}

// 0x0015BF18: Global task/callback list find (guards against uninitialized
// circular sentinel loop)
void override_sub_0015BF18(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t head = 0x00538728u;
  uint32_t cur = readGuest32(rdram, head);
  const uint32_t ra = getRegU32(ctx, 31);
  if (cur == 0u || cur == 0xEEEEEEEEu || cur == head) {
    writeGuest32(rdram, head, head);
    writeGuest32(rdram, head + 4u, head);
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }

  ::sub_0015BF18_0x15bf18(rdram, ctx, runtime);
}

// 0x004907C4: DelayThread (Sony PS2 SDK) -> execute recompiled SetAlarm +
// SleepThread
void override_sub_004907C4(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  uint32_t clk = getRegU32(ctx, 6);
  if (clk == 0u) {
    clk = 2000u;
    setRegU32(ctx, 6, clk);
  }
  setRegU32(ctx, 3, 1000u);
  ::sub_004907B8_0x4907b8(rdram, ctx, runtime);
}

// 0x001F1AF0: Container search (guards against uninitialized circular sentinel
// loop at a0 + 0x18)
void override_sub_001F1AF0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  if (a0 != 0u && isValidGuestPtr(a0)) {
    const uint32_t head = a0 + 0x18u;
    const uint32_t cur = readGuest32(rdram, head);
    if (cur == 0u || cur == 0xEEEEEEEEu || cur == head) {
      writeGuest32(rdram, head, head);
      writeGuest32(rdram, head + 4u, head);
      setReturnU32(ctx, 0u);
      ctx->pc = getRegU32(ctx, 31);
      return;
    }
  }
  ::sub_001F1AF0_0x1f1af0(rdram, ctx, runtime);
}

// 0x001F1B88: Container search (guards against uninitialized circular sentinel
// loop at a0 + 0x18)
void override_sub_001F1B88(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  if (a0 != 0u && isValidGuestPtr(a0)) {
    const uint32_t head = a0 + 0x18u;
    const uint32_t cur = readGuest32(rdram, head);
    if (cur == 0u || cur == 0xEEEEEEEEu || cur == head) {
      writeGuest32(rdram, head, head);
      writeGuest32(rdram, head + 4u, head);
      setReturnU32(ctx, 0u);
      ctx->pc = getRegU32(ctx, 31);
      return;
    }
  }
  ::sub_001F1B88_0x1f1b88(rdram, ctx, runtime);
}

// 0x003DF668: Main task / event dispatcher (guards against uninitialized or
// broken list sentinels)
void override_sub_003DF668(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t head18 = 0x00594318u;
  const uint32_t head10 = 0x00594310u;

  uint32_t s2 = readGuest32(rdram, head18);
  if (s2 == 0u || !isValidGuestPtr(s2)) {
    writeGuest32(rdram, head18, head18);
    writeGuest32(rdram, head18 + 4u, head18);
    s2 = head18;
  }
  uint32_t s1_head = readGuest32(rdram, head10);
  if (s1_head == 0u || !isValidGuestPtr(s1_head)) {
    writeGuest32(rdram, head10, head10);
    writeGuest32(rdram, head10 + 4u, head10);
    s1_head = head10;
  }

  const uint32_t ra = getRegU32(ctx, 31);
  if (s2 == head18) {
    writeGuest32(rdram, 0x00594320u, head18);
    ctx->pc = ra;
    return;
  }

  static uint32_t s_eventDispatches = 0;
  if (++s_eventDispatches % 120 == 1) {
    std::printf("[nfsmw-event] sub_003DF668 dispatching queue: head18=0x%08X "
                "head10=0x%08X (call #%u)\n",
                s2, s1_head, s_eventDispatches);
    std::fflush(stdout);
  }

  const uint32_t sp = getRegU32(ctx, 29);
  const uint32_t listA = sp;
  const uint32_t listB = sp + 16u;
  writeGuest32(rdram, listA, listA);
  writeGuest32(rdram, listA + 4u, listA);
  writeGuest32(rdram, listB, listB);
  writeGuest32(rdram, listB + 4u, listB);
  writeGuest32(rdram, 0x00594320u, sp);

  int eventCount = 0;
  while (s2 != head18 && s2 >= 0x100000u && isValidGuestPtr(s2) &&
         ++eventCount < 128) {
    const uint32_t s6_next = readGuest32(rdram, s2);
    const uint32_t s3_flags = readGuest32(rdram, s2 + 12u);
    writeGuest32(rdram, 0x00594324u, s2);

    uint32_t s1 = readGuest32(rdram, head10);
    int listenerCount = 0;
    while (s1 != head10 && s1 >= 0x100000u && isValidGuestPtr(s1) &&
           ++listenerCount < 128) {
      const uint32_t listenerMask = readGuest32(rdram, s1 + 12u);
      if ((s3_flags & listenerMask) != 0u) {
        const uint32_t handler = readGuest32(rdram, s1 + 8u);
        if (handler >= 0x100000u && isValidGuestPtr(handler) &&
            runtime->hasFunction(handler)) {
          setRegU32(ctx, 4, s2); // a0 = s2
          setRegU32(ctx, 31, 0x3DF70Cu);
          ctx->pc = handler;
          runtime->lookupFunction(handler)(rdram, ctx, runtime);
        }
      }
      const uint32_t nextListener = readGuest32(rdram, s1);
      if (nextListener == 0u || !isValidGuestPtr(nextListener)) {
        break;
      }
      s1 = nextListener;
    }

    // Unlink s2
    const uint32_t next = readGuest32(rdram, s2);
    const uint32_t prev = readGuest32(rdram, s2 + 4u);
    const uint32_t v1 = readGuest32(rdram, s2 + 8u);
    if (prev >= 0x100000u && isValidGuestPtr(prev))
      writeGuest32(rdram, prev, next);
    if (next >= 0x100000u && isValidGuestPtr(next))
      writeGuest32(rdram, next + 4u, prev);
    writeGuest32(rdram, 0x00594324u, 0u);

    if (v1 != 0u) {
      // insert into listB
      const uint32_t v0 = readGuest32(rdram, listB + 4u);
      if (v0 >= 0x100000u && isValidGuestPtr(v0)) {
        writeGuest32(rdram, v0, s2);
        writeGuest32(rdram, listB + 4u, s2);
        writeGuest32(rdram, s2 + 4u, v0);
        writeGuest32(rdram, s2, listB);
      }
    }

    if (s6_next == 0u || !isValidGuestPtr(s6_next)) {
      break;
    }
    s2 = s6_next;
  }

  writeGuest32(rdram, 0x00594320u, head18);
  ctx->pc = ra;
}

// 0x00300CD0: Command buffer dispatcher (guards against null method pointers in
// descriptors)
void override_sub_00300CD0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t s0 = 0x00570000u;
  const uint32_t bufBase = readGuest32(rdram, s0 + 0x2584u);
  uint32_t cur = readGuest32(rdram, s0 + 0x258Cu);
  uint32_t end = readGuest32(rdram, s0 + 0x2588u);

  const uint32_t ra = getRegU32(ctx, 31);

  if (bufBase == 0u || !isValidGuestPtr(bufBase) || cur == 0u || end == 0u) {
    ctx->pc = ra;
    return;
  }

  static uint32_t s_cmdBufferCalls = 0;
  if (++s_cmdBufferCalls % 120 == 1 && cur < end) {
    std::printf("[nfsmw-cmd] sub_00300CD0 dispatching cmds: cur=0x%08X "
                "end=0x%08X (call #%u)\n",
                cur, end, s_cmdBufferCalls);
    std::fflush(stdout);
  }

  int cmdCount = 0;
  while (cur < end && isValidGuestPtr(cur) && ++cmdCount < 256) {
    writeGuest32(rdram, s0 + 0x2594u, cur);
    const uint32_t v0 = readGuest32(rdram, cur + 4u);
    if (v0 != 0u && isValidGuestPtr(v0)) {
      const int16_t a0_off = static_cast<int16_t>(readGuest16(rdram, v0 + 8u));
      const uint32_t v1_fn = readGuest32(rdram, v0 + 12u);
      if (v1_fn >= 0x100000u && isValidGuestPtr(v1_fn) &&
          runtime->hasFunction(v1_fn)) {
        setRegU32(ctx, 4, cur + a0_off);
        setRegU32(ctx, 5, 3u);
        setRegU32(ctx, 31, 0x300D1Cu);
        ctx->pc = v1_fn;
        runtime->lookupFunction(v1_fn)(rdram, ctx, runtime);
      } else {
        // Invalid/null method pointer, cannot execute
        break;
      }
    }
    writeGuest32(rdram, s0 + 0x2594u, 0u);

    const uint32_t newCur = readGuest32(rdram, s0 + 0x258Cu);
    if (newCur <= cur) {
      break;
    }
    cur = newCur;
  }

  writeGuest32(rdram, s0 + 0x2594u, 0u);
  writeGuest32(rdram, s0 + 0x258Cu, bufBase);
  writeGuest32(rdram, s0 + 0x2588u, bufBase);

  ctx->pc = ra;
}

// 0x003002F0: Object sub-system initialization & list reset
void override_sub_003002F0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);

  if (isValidGuestPtr(a0)) {
    writeGuest32(rdram, a0 + 4u, 0u);
    writeGuest32(rdram, a0 + 8u, 0xFFFFFFFFu); // v1 = -1
    writeGuest32(rdram, a0 + 0x0Cu, 0u);       // head = 0 (delay slot 0x30030C)
  }

  uint32_t a1 = 0u;
  if (isValidGuestPtr(a0)) {
    a1 = readGuest32(rdram, a0 + 0x274u);
  }

  setRegU32(ctx, 2, a0 + 4u);     // v0 = a0 + 4
  setRegU32(ctx, 3, 0xFFFFFFFFu); // v1 = -1
  setRegU32(ctx, 5, a1);          // a1

  if (a1 == 0u || !isValidGuestPtr(a1)) {
    if (isValidGuestPtr(a0)) {
      writeGuest32(rdram, a0 + 0x0Cu, 0u);
    }
    ctx->pc = ra;
    return;
  }

  const uint32_t headNode = readGuest32(rdram, a1 + 4u);
  if (headNode == 0u || !isValidGuestPtr(headNode)) {
    if (isValidGuestPtr(a0)) {
      writeGuest32(rdram, a0 + 0x0Cu, 0u);
    }
    ctx->pc = ra;
    return;
  }

  uint32_t cur = readGuest32(rdram, headNode);
  const float minusOne = -1.0f;
  uint32_t minusOneBits;
  std::memcpy(&minusOneBits, &minusOne, sizeof(minusOneBits));

  int count = 0;
  while (cur != headNode && cur != 0u && isValidGuestPtr(cur) &&
         count++ < 1000) {
    writeGuest32(rdram, cur + 0x1Cu, minusOneBits);
    writeGuest32(rdram, cur + 0x20u, minusOneBits);
    cur = readGuest32(rdram, cur);
  }

  ctx->pc = ra;
}

// 0x00300300: List node field reset (guards against invalid links and infinite
// spin)
void override_sub_00300300(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t v0 = getRegU32(ctx, 2);
  const uint32_t v1 = getRegU32(ctx, 3);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);

  if (isValidGuestPtr(v0)) {
    writeGuest32(rdram, v0 + 4u, v1);
    writeGuest32(rdram, v0 + 8u, 0u); // head = 0 (delay slot 0x30030C)
  }

  if (a1 == 0u || !isValidGuestPtr(a1)) {
    if (isValidGuestPtr(v0)) {
      writeGuest32(rdram, v0 + 8u, 0u);
    }
    ctx->pc = ra;
    return;
  }

  const uint32_t headNode = readGuest32(rdram, a1 + 4u);
  if (headNode == 0u || !isValidGuestPtr(headNode)) {
    if (isValidGuestPtr(v0)) {
      writeGuest32(rdram, v0 + 8u, 0u);
    }
    ctx->pc = ra;
    return;
  }

  uint32_t cur = readGuest32(rdram, headNode);
  const float minusOne = -1.0f;
  uint32_t minusOneBits;
  std::memcpy(&minusOneBits, &minusOne, sizeof(minusOneBits));

  int count = 0;
  while (cur != headNode && cur != 0u && isValidGuestPtr(cur) &&
         count++ < 1000) {
    writeGuest32(rdram, cur + 0x1Cu, minusOneBits);
    writeGuest32(rdram, cur + 0x20u, minusOneBits);
    cur = readGuest32(rdram, cur);
  }

  ctx->pc = ra;
}

// 0x00156470: Attrib/Vault container accessor (guards against unsigned loop
// underflow)
void override_sub_00156470(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  if (a0 == 0u) {
    if (a1 != 0u) {
      writeGuest32(rdram, a1, 0u);
    }
    setRegU32(ctx, 3, 0u); // v1 = 0
    setRegU32(ctx, 2, 0u); // v0 = 0
    ctx->pc = ra;
    NFSMW_LOG(
        "[nfsmw-vault] sub_00156470: a0 is NULL -> rem=0 v0=0 (ra=0x%08X)\n",
        ra);
    return;
  }

  const uint32_t count = readGuest32(rdram, a0 + 20);
  const uint32_t table = readGuest32(rdram, a0 + 16);
  const int32_t rem = (int32_t)count - 1;
  const uint32_t safeRem = (rem > 0) ? (uint32_t)rem : 0u;

  if (a1 != 0u) {
    writeGuest32(rdram, a1, safeRem);
  }
  setRegU32(ctx, 3, safeRem);    // v1 = rem
  setRegU32(ctx, 2, table + 4u); // v0 = table + 4
  ctx->pc = ra;

  static uint32_t s_6470Count = 0;
  if (++s_6470Count <= 5 || (s_6470Count % 500) == 0) {
    NFSMW_LOG("[nfsmw-vault] sub_00156470 #%u: a0=0x%08X a1=0x%08X count=%u -> "
              "rem=%u (ra=0x%08X)\n",
              s_6470Count, a0, a1, count, safeRem, ra);
  }
}

// 0x001564F0: Attrib/Vault block commit/destructor (guards against NULL block
// pointer)
void override_sub_001564F0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t sp = getRegU32(ctx, 29);
  if (a0 == 0u) {
    NFSMW_LOG("[nfsmw-attrib] sub_001564F0 bypassed: a0 is null (ra=0x%08X "
              "sp=0x%08X)\n",
              ra, sp);
    ctx->pc = ra;
    return;
  }
  ::sub_001564F0_0x1564f0(rdram, ctx, runtime);
}

// 0x00317420: LoadGlobalAChunks
void override_sub_00317420(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  std::printf(
      "[nfsmw-bundle] sub_00317420 (LoadGlobalAChunks) ENTER: ra=0x%08X\n",
      getRegU32(ctx, 31));
  std::fflush(stdout);
  ::sub_00317420_0x317420(rdram, ctx, runtime);
  std::printf(
      "[nfsmw-bundle] sub_00317420 (LoadGlobalAChunks) DONE: v0=0x%08X\n",
      getRegU32(ctx, 2));
  std::fflush(stdout);
}

// 0x002B3AA8: GRaceDatabase::StoreRaceList
void override_sub_002B3AA8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  std::printf(
      "[nfsmw-race] StoreRaceList ENTER: a0=0x%08X a1=0x%08X (%s) ra=0x%08X\n",
      a0, a1, a1 != 0u ? "POPULATE" : "COUNT", ra);
  std::fflush(stdout);
  ::sub_002B3AA8_0x2b3aa8(rdram, ctx, runtime);
  std::printf(
      "[nfsmw-race] StoreRaceList DONE: count=%u pc=0x%08X (orig_ra=0x%08X)\n",
      getRegU32(ctx, 2), ctx->pc, ra);
  std::fflush(stdout);
}

// 0x002BB200: GManager::FindVaultContaining(GManager* this, uint32_t
// collectionKey) Pure lookup function. Indexes all collections across loaded
// vaults once to eliminate O(N*E) linear scan bottleneck.
void override_sub_002BB200(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);

  static std::unordered_map<uint32_t, uint32_t> s_collectionToVault;
  static uint32_t s_lastVaultCount = 0;
  static uint64_t s_hits = 0;
  static uint64_t s_misses = 0;

  const uint32_t numVaults =
      isValidGuestPtr(a0) ? readGuest32(rdram, a0 + 0x38u) : 0u;
  const uint32_t vaultArray =
      isValidGuestPtr(a0) ? readGuest32(rdram, a0 + 0x3cu) : 0u;

  if (numVaults > 0 && numVaults != s_lastVaultCount &&
      isValidGuestPtr(vaultArray)) {
    s_collectionToVault.clear();
    for (uint32_t v = 0; v < numVaults; ++v) {
      const uint32_t gVault = vaultArray + v * 64u;
      const uint32_t attribVault = readGuest32(rdram, gVault);
      if (!isValidGuestPtr(attribVault))
        continue;

      const uint32_t totalExports = readGuest32(rdram, attribVault + 0x34u);
      const uint32_t exportTable = readGuest32(rdram, attribVault + 0x2cu);
      if (!isValidGuestPtr(exportTable) || totalExports > 100000u)
        continue;

      for (uint32_t e = 0; e < totalExports; ++e) {
        const uint32_t data = readGuest32(rdram, exportTable + e * 16u);
        if (!isValidGuestPtr(data))
          continue;
        const uint32_t key = readGuest32(rdram, data + 0x20u);
        if (key != 0u) {
          s_collectionToVault[key] = gVault;
        }
      }
    }
    s_lastVaultCount = numVaults;
    std::printf("[nfsmw-vault] FindVaultContaining: indexed %zu collections "
                "across %u vaults\n",
                s_collectionToVault.size(), numVaults);
    std::fflush(stdout);
  }

  auto it = s_collectionToVault.find(a1);
  if (it != s_collectionToVault.end()) {
    ++s_hits;
    setReturnU32(ctx, it->second);
    ctx->pc = ra;
    return;
  }

  ++s_misses;
  ::sub_002BB200_0x2bb200(rdram, ctx, runtime);
  if (ctx->pc == ra) {
    const uint32_t foundVault = getRegU32(ctx, 2);
    if (foundVault != 0u) {
      s_collectionToVault[a1] = foundVault;
    }
  }
}

// 0x0031A570: Wait for async streamer/loader tasks
void override_sub_0031A570(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_streamWaitCount = 0;
  s_streamWaitCount++;
  const uint32_t saved_ra = getRegU32(ctx, 31);
  const uint32_t saved_sp = getRegU32(ctx, 29);
  std::printf("[nfsmw-stream] sub_0031A570 (WaitForStreamTasks) #%u ENTER: "
              "ra=0x%08X sp=0x%08X\n",
              s_streamWaitCount, saved_ra, saved_sp);
  std::fflush(stdout);

  int pumpIterations = 0;
  const int maxPumps = 20000;
  while (pumpIterations < maxPumps) {
    // Check if done via sub_0031A540
    setRegU32(ctx, 31, 0x0031A5A0u);
    setRegU32(ctx, 29, saved_sp);
    ::sub_0031A540_0x31a540(rdram, ctx, runtime);
    if (getRegU32(ctx, 2) == 0) {
      break; // All stream tasks done!
    }

    // Pump tasks via sub_0031A518
    setRegU32(ctx, 31, 0x0031A590u);
    setRegU32(ctx, 29, saved_sp);
    ::sub_0031A518_0x31a518(rdram, ctx, runtime);
    pumpIterations++;
  }

  std::printf("[nfsmw-stream] sub_0031A570 DONE after %d pumps\n",
              pumpIterations);
  std::fflush(stdout);

  setRegU32(ctx, 2, 0);
  setRegU32(ctx, 29, saved_sp);
  setRegU32(ctx, 31, saved_ra);
  ctx->pc = saved_ra;
}

void override_sub_00314838(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime);

// 0x00314978: Wait for all async loader tasks
void override_sub_00314978(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_waitCount = 0;
  s_waitCount++;
  const uint32_t saved_ra = getRegU32(ctx, 31);
  const uint32_t saved_sp = getRegU32(ctx, 29);
  const uint32_t c1_init = readGuest32(rdram, 0x00573C78u);
  const uint32_t c2_init = readGuest32(rdram, 0x00573C7Cu);
  const uint32_t head = readGuest32(rdram, 0x00573D70u);
  NFSMW_LOG("[nfsmw-loader] sub_00314978 (WaitForAsyncTasks) #%u ENTER: "
            "ra=0x%08X sp=0x%08X c1=%u c2=%u head=0x%08X\n",
            s_waitCount, saved_ra, saved_sp, c1_init, c2_init, head);

  int pumpIterations = 0;
  const int maxPumps = 20000;
  while (pumpIterations < maxPumps) {
    const uint32_t c1 = readGuest32(rdram, 0x00573C78u);
    const uint32_t c2 = readGuest32(rdram, 0x00573C7Cu);
    if (c1 == 0 && c2 == 0) {
      break;
    }

    setRegU32(ctx, 31, 0x00314998u);
    setRegU32(ctx, 29, saved_sp);
    override_sub_00314838(rdram, ctx, runtime);
    pumpIterations++;
  }

  const uint32_t c1_final = readGuest32(rdram, 0x00573C78u);
  const uint32_t c2_final = readGuest32(rdram, 0x00573C7Cu);
  NFSMW_LOG("[nfsmw-loader] sub_00314978 (WaitForAsyncTasks) #%u DONE after "
            "%d pumps: c1=%u c2=%u zdirHead=0x%08X\n",
            s_waitCount, pumpIterations, c1_final, c2_final,
            readGuest32(rdram, 0x00574238u));

  setRegU32(ctx, 2, 1);
  setRegU32(ctx, 29, saved_sp);
  setRegU32(ctx, 31, saved_ra);
  ctx->pc = saved_ra;
}

// 0x00314950: Check if all loader tasks finished
void override_sub_00314950(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_checkCount = 0;
  s_checkCount++;
  const uint32_t c1 = readGuest32(rdram, 0x00573C78u);
  const uint32_t c2 = readGuest32(rdram, 0x00573C7Cu);
  ::sub_00314950_0x314950(rdram, ctx, runtime);
  const uint32_t ret = getRegU32(ctx, 2);
  if (s_checkCount <= 10 || (s_checkCount % 200) == 0 || ret != 0) {
    NFSMW_LOG(
        "[nfsmw-loader] sub_00314950 CHECK #%u: c1=%u c2=%u -> ret=%u\n",
        s_checkCount, c1, c2, ret);
  }
}

// 0x00314838: Pump / poll loader tasks
void override_sub_00314838(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_pumpCount = 0;
  s_pumpCount++;
  const uint32_t c1 = readGuest32(rdram, 0x00573C78u);
  const uint32_t c2 = readGuest32(rdram, 0x00573C7Cu);
  uint32_t head = readGuest32(rdram, 0x00573D70u);

  // Sanitize corrupted loader queue head pointer
  if (head == 0x5000A122u ||
      (head != 0x00573D70u && (head < 0x00100000u || head >= 0x08000000u))) {
    NFSMW_LOG("[nfsmw-loader] Sanitize corrupted loader head: 0x%08X -> "
              "reset to empty (0x00573D70)\n",
              head);
    writeGuest32(rdram, 0x00573D70u, 0x00573D70u);
    writeGuest32(rdram, 0x00573D74u, 0x00573D70u);
    head = 0x00573D70u;
  }

  if (isDiagEnabled() && (s_pumpCount <= 10 || (s_pumpCount % 200) == 0)) {
    std::printf("[nfsmw-loader] sub_00314838 PUMP #%u ENTER: c1=%u c2=%u "
                "head=0x%08X zdirHead=0x%08X\n",
                s_pumpCount, c1, c2, head, readGuest32(rdram, 0x00574238u));
    if (c1 > 0) {
      const uint32_t show = (c1 < 8u) ? c1 : 8u;
      for (uint32_t i = 0; i < show; ++i) {
        const uint32_t w0 = readGuest32(rdram, 0x005746C8u + i * 8u);
        const uint32_t w1 = readGuest32(rdram, 0x005746C8u + i * 8u + 4u);
        std::printf("  cbQueue[%u]: w0=0x%08X w1=0x%08X\n", i, w0, w1);
      }
    }
    uint32_t cur = head;
    int n = 0;
    while (cur != 0 && cur != 0x00573D70u && cur >= 0x00100000u &&
           cur < 0x08000000u && n < 8) {
      uint32_t next = readGuest32(rdram, cur + 0x00);
      uint32_t flags = readGuest32(rdram, cur + 0x10);
      uint32_t pend = readGuest32(rdram, cur + 0x2C);
      uint32_t status = readGuest32(rdram, cur + 0x30);
      uint32_t cb = readGuest32(rdram, cur + 0x34);
      uint32_t h1 = readGuest32(rdram, cur + 0x3C);
      uint32_t h2 = readGuest32(rdram, cur + 0x40);
      std::printf("  node[%d] @0x%08X: next=0x%08X flags=0x%X pend=%u "
                  "status=%u cb=0x%08X h1=0x%08X h2=0x%08X\n",
                  n, cur, next, flags, pend, status, cb, h1, h2);
      cur = next;
      n++;
    }
    std::fflush(stdout);
  }
  ::sub_00314838_0x314838(rdram, ctx, runtime);
  if (isDiagEnabled()) {
    const uint32_t c1_after = readGuest32(rdram, 0x00573C78u);
    const uint32_t c2_after = readGuest32(rdram, 0x00573C7Cu);
    if (s_pumpCount <= 10 || (s_pumpCount % 200) == 0 || c1_after != c1 ||
        c2_after != c2) {
      NFSMW_LOG("[nfsmw-loader] sub_00314838 PUMP #%u DONE: c1=%u->%u "
                "c2=%u->%u zdirHead=0x%08X pc=0x%08X\n",
                s_pumpCount, c1, c1_after, c2, c2_after,
                readGuest32(rdram, 0x00574238u), ctx->pc);
    }
  }
}

// 0x003140D8: Decompressor / dispatcher for bundle chunk
void override_sub_003140D8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (isDiagEnabled()) {
    const uint32_t a0 = getRegU32(ctx, 4);
    const uint32_t a1 = getRegU32(ctx, 5);
    const uint32_t a2 = getRegU32(ctx, 6);
    const uint32_t a3 = getRegU32(ctx, 7);
    const uint32_t ra = getRegU32(ctx, 31);
    const uint32_t bufPtr = isValidGuestPtr(a0) ? readGuest32(rdram, a0) : 0u;
    const uint32_t bufSize = isValidGuestPtr(a1) ? readGuest32(rdram, a1) : 0u;
    const uint32_t magic0 =
        (bufPtr && isValidGuestPtr(bufPtr)) ? readGuest32(rdram, bufPtr) : 0u;
    const uint32_t magic1 = (bufPtr && isValidGuestPtr(bufPtr + 4u))
                                ? readGuest32(rdram, bufPtr + 4u)
                                : 0u;
    const char *tagName =
        isValidGuestPtr(a3)
            ? reinterpret_cast<const char *>(getGuestPtr(rdram, a3))
            : "";
    NFSMW_LOG(
        "[nfsmw-loader] sub_003140D8 ENTER: a0=0x%08X a1=0x%08X a2=0x%08X "
        "a3=0x%08X('%s') buf=0x%08X sz=%u m=[0x%08X,0x%08X] ra=0x%08X\n",
        a0, a1, a2, a3, tagName ? tagName : "", bufPtr, bufSize, magic0, magic1,
        ra);
  }
  static const bool s_perf = isPerfEnabled();
  {
    EeScopedTimer _tm(s_eePerf.decompUs, s_perf);
    ::sub_003140D8_0x3140d8(rdram, ctx, runtime);
  }
  if (isDiagEnabled()) {
    NFSMW_LOG("[nfsmw-loader] sub_003140D8 DONE: v0=0x%08X pc=0x%08X\n",
              getRegU32(ctx, 2), ctx->pc);
  }
}

// 0x00314468: Enqueue file read for loader task
void override_sub_00314468(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (isDiagEnabled()) {
    const uint32_t task = getRegU32(ctx, 4);
    const uint32_t cb = getRegU32(ctx, 5);
    const uint32_t ra = getRegU32(ctx, 31);
    const uint32_t buf =
        isValidGuestPtr(task) ? readGuest32(rdram, task + 0x3C) : 0u;
    const uint32_t sz =
        isValidGuestPtr(task) ? readGuest32(rdram, task + 0x40) : 0u;
    const uint32_t hash =
        isValidGuestPtr(task) ? readGuest32(rdram, task + 0x1C) : 0u;
    const uint32_t namePtr =
        isValidGuestPtr(task) ? readGuest32(rdram, task + 0x0C) : 0u;
    const char *nameStr =
        (namePtr && isValidGuestPtr(namePtr))
            ? reinterpret_cast<const char *>(getGuestPtr(rdram, namePtr))
            : "<null>";
    NFSMW_LOG("[nfsmw-loader] sub_00314468 ENTER: task=0x%08X name='%s' "
              "hash=0x%08X buf=0x%08X sz=%u cb=0x%08X ra=0x%08X\n",
              task, nameStr ? nameStr : "<null>", hash, buf, sz, cb, ra);
  }
  ::sub_00314468_0x314468(rdram, ctx, runtime);
}

// 0x003145D8: Process loader task
void override_sub_003145D8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_procCount = 0;
  s_procCount++;
  const uint32_t task = getRegU32(ctx, 4);
  if (isDiagEnabled()) {
    const uint32_t flags = readGuest32(rdram, task + 0x10);
    const uint32_t pend = readGuest32(rdram, task + 0x2C);
    const uint32_t status = readGuest32(rdram, task + 0x30);
    const uint32_t cb = readGuest32(rdram, task + 0x34);
    const uint32_t zdirBefore = readGuest32(rdram, 0x00574238u);
    NFSMW_LOG("[nfsmw-loader] sub_003145D8 PROCESS #%u ENTER: task=0x%08X "
              "flags=0x%X pend=%u status=%u cb=0x%08X zdirHead=0x%08X\n",
              s_procCount, task, flags, pend, status, cb, zdirBefore);
  }
  static const bool s_perf = isPerfEnabled();
  {
    EeScopedTimer _tm(s_eePerf.loadProcUs, s_perf);
    ::sub_003145D8_0x3145d8(rdram, ctx, runtime);
  }
  if (isDiagEnabled()) {
    const uint32_t newStatus = readGuest32(rdram, task + 0x30);
    const uint32_t zdirAfter = readGuest32(rdram, 0x00574238u);
    NFSMW_LOG("[nfsmw-loader] sub_003145D8 PROCESS #%u DONE: v0=0x%08X "
              "pc=0x%08X newStatus=%u zdirHead=0x%08X\n",
              s_procCount, getRegU32(ctx, 2), ctx->pc, newStatus, zdirAfter);
  }
}

// ==============================================================================
// CRT Static Global Constructors Runner (__do_global_ctors_aux)
// Runs all 48 C++ static constructors in exact reverse order (48 down to 1)
// ==============================================================================
void executeGlobalConstructors(uint8_t *rdram, R5900Context *ctx,
                               PS2Runtime *runtime) {
  static bool s_alreadyRun = false;
  if (s_alreadyRun)
    return;
  s_alreadyRun = true;

  std::printf("[nfsmw-crt] Executing 48 C++ global constructors in exact order "
              "(48 down to 1)...\n");
  std::fflush(stdout);

  const uint32_t savedSp = getRegU32(ctx, 29);
  const uint32_t callRa = 0x004B97DCu;

  auto runDirect = [&](uint32_t pc,
                       void (*fn)(uint8_t *, R5900Context *, PS2Runtime *)) {
    std::printf("[nfsmw-crt] ctor 0x%08X\n", pc);
    std::fflush(stdout);
    setRegU32(ctx, 31, callRa);
    ctx->pc = pc;
    fn(rdram, ctx, runtime);
    uint32_t trampolineSteps = 0;
    while (!runtime->isStopRequested() && ctx->pc != 0u && ctx->pc != callRa &&
           runtime->hasFunction(ctx->pc) && ++trampolineSteps < 100000u) {
      runtime->lookupFunction(ctx->pc)(rdram, ctx, runtime);
    }
    setRegU32(ctx, 29, savedSp);
  };

  // [48] 0x004BE960 (__register_frame_info)
  {
    const uint32_t a0 = 0x005ABED4u;
    const uint32_t a1 = 0x005D6450u;
    const uint32_t head = readGuest32(rdram, 0x005D5F48u);
    writeGuest32(rdram, a1 + 0x0Cu, a0);
    writeGuest32(rdram, a1 + 0x14u, head);
    writeGuest32(rdram, 0x005D5F48u, a1);
    writeGuest32(rdram, a1 + 0x08u, a0);
    writeGuest32(rdram, a1 + 0x04u, 0u);
    writeGuest32(rdram, a1 + 0x00u, 0u);
    writeGuest32(rdram, a1 + 0x10u, 0u);
  }

  // [47] 0x004BE940
  runDirect(0x004BE940u, ::sub_004BE940_0x4be940);
  // [46] 0x00492398
  runDirect(0x00492398u, ::sub_00492398_0x492398);
  // [45] 0x0048FF98
  runDirect(0x0048FF98u, ::sub_0048FF98_0x48ff98);
  // [44] 0x0048F990
  runDirect(0x0048F990u, ::sub_0048F990_0x48f990);
  // [43] 0x0048EFB0
  runDirect(0x0048EFB0u, ::sub_0048EFB0_0x48efb0);
  // [42] 0x0048EE78
  runDirect(0x0048EE78u, ::sub_0048EE78_0x48ee78);
  // [41] 0x0048BE98
  runDirect(0x0048BE98u, ::sub_0048BE98_0x48be98);
  // [40] 0x00488B48
  runDirect(0x00488B48u, ::sub_00488B48_0x488b48);
  // [39] 0x0046C0B0
  runDirect(0x0046C0B0u, ::sub_0046C0B0_0x46c0b0);
  // [38] 0x0045F5F0
  runDirect(0x0045F5F0u, ::sub_0045F5F0_0x45f5f0);
  // [37] 0x0045A048
  runDirect(0x0045A048u, ::sub_0045A048_0x45a048);
  // [36] 0x0044FC68
  runDirect(0x0044FC68u, ::sub_0044FC68_0x44fc68);
  // [35] 0x0044DF88
  runDirect(0x0044DF88u, ::sub_0044DF88_0x44df88);
  // [34] 0x0044B7D0
  runDirect(0x0044B7D0u, ::sub_0044B7D0_0x44b7d0);
  // [33] 0x00532720
  runDirect(0x00532720u, ::sub_00532720_0x532720);
  // [32] 0x00510680
  runDirect(0x00510680u, ::sub_00510680_0x510680);
  // [31] 0x00434160
  runDirect(0x00434160u, ::sub_00434160_0x434160);
  // [30] 0x0040D3F0
  runDirect(0x0040D3F0u, ::sub_0040D3F0_0x40d3f0);

  // [29] 0x003E0FB0 (prelude: lui $t2, 0x59)
  SET_GPR_S32(ctx, 10, static_cast<int32_t>(0x00590000u));
  runDirect(0x003E0FB0u, ::sub_003E0FB0_0x3e0fb0);

  // [28] 0x003CF0E8 (prelude: f0=0x80000000, v0=0x5B0000, f1=0x7E800000)
  {
    uint32_t b0 = 0x80000000u, b1 = 0x7E800000u;
    std::memcpy(&ctx->f[0], &b0, 4);
    std::memcpy(&ctx->f[1], &b1, 4);
    SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x005B0000u));
    runDirect(0x003CF0E8u, ::sub_003CF0E8_0x3cf0e8);
  }

  // [27] 0x003A5070
  runDirect(0x003A5070u, ::sub_003A5070_0x3a5070);

  // [26] 0x0038FF38 (float NaN/infinity init)
  writeGuest32(rdram, 0x005B3008u, 0x00800000u);
  writeGuest32(rdram, 0x005B3004u, 0x7E800000u);

  // [25] 0x0038F818 (prelude: lui $a2, 0x58)
  SET_GPR_S32(ctx, 6, static_cast<int32_t>(0x00580000u));
  runDirect(0x0038F818u, ::sub_0038F818_0x38f818);

  // [24] 0x0037CEF0 (prelude: f1=0x80000000)
  {
    uint32_t b1 = 0x80000000u;
    std::memcpy(&ctx->f[1], &b1, 4);
    runDirect(0x0037CEF0u, ::sub_0037CEF0_0x37cef0);
  }

  // [23] 0x00345C58
  runDirect(0x00345C58u, ::sub_00345C58_0x345c58);

  // [22] 0x00328738 (float NaN/infinity init)
  writeGuest32(rdram, 0x005B0D54u, 0x00800000u);
  writeGuest32(rdram, 0x005B0D50u, 0x7E800000u);

  // [21] 0x00328708 (float NaN/infinity init)
  writeGuest32(rdram, 0x005B0D4Cu, 0x00800000u);
  writeGuest32(rdram, 0x005B0D48u, 0x7E800000u);

  // [20] 0x00327348 (prelude: f0=0x80000000)
  {
    uint32_t b0 = 0x80000000u;
    std::memcpy(&ctx->f[0], &b0, 4);
    runDirect(0x00327348u, ::sub_00327348_0x327348);
  }

  // [19] 0x00309C20 (prelude: f1=0x80000000)
  {
    uint32_t b1 = 0x80000000u;
    std::memcpy(&ctx->f[1], &b1, 4);
    runDirect(0x00309C20u, ::sub_00309C20_0x309c20);
  }

  // [18] 0x002E7550 (float NaN/infinity init)
  writeGuest32(rdram, 0x005AE010u, 0x00800000u);
  writeGuest32(rdram, 0x005AE00Cu, 0x7E800000u);

  // [17] 0x002CDF38
  runDirect(0x002CDF38u, ::sub_002CDF38_0x2cdf38);

  // [16] 0x002A9D68 (float NaN/infinity init)
  writeGuest32(rdram, 0x005ADD84u, 0x00800000u);
  writeGuest32(rdram, 0x005ADD80u, 0x7E800000u);

  // [15] 0x002A91B8
  runDirect(0x002A91B8u, ::sub_002A91B8_0x2a91b8);

  // [14] 0x002A0E50 (prelude: lui $v0, 0x5B)
  SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x005B0000u));
  runDirect(0x002A0E50u, ::sub_002A0E50_0x2a0e50);

  // [13] 0x0028B3F8 (prelude: f0=0x80000000)
  {
    uint32_t b0 = 0x80000000u;
    std::memcpy(&ctx->f[0], &b0, 4);
    runDirect(0x0028B3F8u, ::sub_0028B3F8_0x28b3f8);
  }

  // [12] 0x0024E0E0 (prelude: f0=0x80000000, v0=0x5B0000, f1=0x7E800000,
  // v1=0x5B0000)
  {
    uint32_t b0 = 0x80000000u, b1 = 0x7E800000u;
    std::memcpy(&ctx->f[0], &b0, 4);
    std::memcpy(&ctx->f[1], &b1, 4);
    SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x005B0000u));
    SET_GPR_S32(ctx, 3, static_cast<int32_t>(0x005B0000u));
    runDirect(0x0024E0E0u, ::sub_0024E0E0_0x24e0e0);
  }

  // [11] 0x00223700 (prelude: lui $a2, 0x54)
  SET_GPR_S32(ctx, 6, static_cast<int32_t>(0x00540000u));
  runDirect(0x00223700u, ::sub_00223700_0x223700);

  // [10] 0x001ED8B8 (prelude: lui $v0, 0x54)
  SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x00540000u));
  runDirect(0x001ED8B8u, ::sub_001ED8B8_0x1ed8b8);

  // [09] 0x001C2080 (prelude: f1=0x00800000)
  {
    uint32_t b1 = 0x00800000u;
    std::memcpy(&ctx->f[1], &b1, 4);
    runDirect(0x001C2080u, ::sub_001C2080_0x1c2080);
    writeGuest32(rdram, 0x0053F8E0u, 0x004CFDE0u);
  }

  // [08] 0x001A03F0
  runDirect(0x001A03F0u, ::sub_001A03F0_0x1a03f0);

  // [07] 0x00188E98 (self-referencing list head setup)
  {
    const uint32_t ptr = 0x005AC6E8u;
    writeGuest32(rdram, ptr, ptr);
    writeGuest32(rdram, ptr + 4u, ptr);
    writeGuest32(rdram, 0x005AC6F4u, 0x80000000u);
    writeGuest32(rdram, 0x005AC6F0u, 0x7E800000u);
  }

  // [06] 0x00182D48 (float NaN/infinity init)
  writeGuest32(rdram, 0x005AC6E0u, 0x00800000u);
  writeGuest32(rdram, 0x005AC6DCu, 0x7E800000u);

  // [05] 0x0017F828 (prelude: f0=0x7E800000, v0=0x5B0000, f1=0x80000000)
  {
    uint32_t b0 = 0x7E800000u, b1 = 0x80000000u;
    std::memcpy(&ctx->f[0], &b0, 4);
    std::memcpy(&ctx->f[1], &b1, 4);
    SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x005B0000u));
    runDirect(0x0017F828u, ::sub_0017F828_0x17f828);
  }

  // [04] 0x00164BB8 (CRITICAL: RealFile DeviceDriver Setup!)
  {
    SET_GPR_S32(ctx, 8, static_cast<int32_t>(0x00540000u));
    uint32_t b1 = 0x7E800000u;
    std::memcpy(&ctx->f[1], &b1, 4);
    runDirect(0x00164BB8u, ::sub_00164BB8_0x164bb8);
    std::printf("[nfsmw-crt] Constructor #4 done: DeviceDriver at 0x005396E0 "
                "configured, 0x53BF54=0x%08X\n",
                readGuest32(rdram, 0x0053BF54u));
    std::fflush(stdout);
  }

  // [03] 0x00158600 (prelude: f1=0x80000000)
  {
    uint32_t b1 = 0x80000000u;
    std::memcpy(&ctx->f[1], &b1, 4);
    runDirect(0x00158600u, ::sub_00158600_0x158600);
  }

  // [02] 0x0014F320 (prelude: lui $a2, 0x53)
  SET_GPR_S32(ctx, 6, static_cast<int32_t>(0x00530000u));
  runDirect(0x0014F320u, ::sub_0014F320_0x14f320);

  // [01] 0x0013BE90
  runDirect(0x0013BE90u, ::sub_0013BE90_0x13be90);

  std::printf(
      "[nfsmw-crt] All 48 C++ global constructors executed successfully!\n");
  std::fflush(stdout);
}

// 0x004B9750: Entry bridge for sub_004B9754
void override_sub_004B9750(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t returnRa = getRegU32(ctx, 31);
  executeGlobalConstructors(rdram, ctx, runtime);
  setRegU32(ctx, 31, returnRa);
  ctx->pc = returnRa;
}

// 0x004B9800: One-time CRT initialization helper called by main()
void override_sub_004B9800(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t returnRa = getRegU32(ctx, 31);
  uint32_t flag = 0;
  std::memcpy(&flag, rdram + 0x005D5EF8u, 4);
  if (flag == 0) {
    flag = 1;
    std::memcpy(rdram + 0x005D5EF8u, &flag, 4);
    executeGlobalConstructors(rdram, ctx, runtime);
  }
  setRegU32(ctx, 31, returnRa);
  ctx->pc = returnRa;
}

// 0x0048C898: RealFile VFS open wrapper
void override_sub_0048C898(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (isDiagEnabled()) {
    const uint32_t fileObj = getRegU32(ctx, 4);
    const uint32_t namePtr = getRegU32(ctx, 5);
    const uint32_t ra = getRegU32(ctx, 31);
    const char *name =
        isValidGuestPtr(namePtr)
            ? reinterpret_cast<const char *>(getGuestPtr(rdram, namePtr))
            : "<null>";
    NFSMW_LOG("[nfsmw-vfs] sub_0048C898 ENTER: open fileObj=0x%08X "
              "namePtr=0x%08X name='%s' (ra=0x%08X)\n",
              fileObj, namePtr, name, ra);
  }

  ::sub_0048C898_0x48c898(rdram, ctx, runtime);

  if (isDiagEnabled()) {
    const uint32_t pool = readGuest32(rdram, 0x005CBDDCu);
    const uint32_t aHead =
        isValidGuestPtr(pool) ? readGuest32(rdram, pool + 0u) : 0u;
    const uint32_t aTail =
        isValidGuestPtr(pool) ? readGuest32(rdram, pool + 4u) : 0u;
    const uint32_t aCount =
        isValidGuestPtr(pool) ? readGuest32(rdram, pool + 8u) : 0u;
    NFSMW_LOG("[nfsmw-vfs] sub_0048C898 EXIT: v0=0x%08X pc=0x%08X ra=0x%08X "
              "pool[0x%08X,0x%08X,%u]\n",
              getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 31), aHead, aTail,
              aCount);
  }
}

// 0x00495AE0: FlushCache / SyncDCache no-op on coherent PC host
void override_sub_00495AE0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  ctx->pc = getRegU32(ctx, 31);
}

// 0x004953E0: SetAlarm / iSetAlarm wrapper
void override_sub_004953E0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t ticks = getRegU32(ctx, 4);
  const uint32_t cb = getRegU32(ctx, 5);
  const uint32_t arg = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  uint32_t ov = 0u;
  const bool hadOv = runtime->findEeSyscallOverride(0xFCu, ov);
  const bool hasCb = runtime->hasFunction(cb);
  // Sony libkernel alarm patcher installs an un-recompiled KSEG0 handler via
  // SetSyscall(0xFC..0xFF). If that handler isn't a registered recompiled
  // function, drop the override so PS2Recomp handles SetAlarm natively.
  if (hadOv && !runtime->hasFunction(ov)) {
    runtime->setEeSyscallOverride(rdram, 0xFCu, 0u);
    runtime->setEeSyscallOverride(rdram, static_cast<uint32_t>(-0xFD), 0u);
    runtime->setEeSyscallOverride(rdram, 0xFEu, 0u);
    runtime->setEeSyscallOverride(rdram, static_cast<uint32_t>(-0xFF), 0u);
  }
  ::sub_004953E0_0x4953e0(rdram, ctx, runtime);
  if (std::getenv("NFSMW_DIAG")) {
    static uint32_t s_log = 0;
    if (++s_log <= 30) {
      std::printf("[nfsmw-alarm] SetAlarm(ticks=%u, cb=0x%08X [has=%d], "
                  "arg=0x%08X, hadOv=%d ov=0x%08X) -> %d (ra=0x%08X)\n",
                  ticks, cb, hasCb ? 1 : 0, arg, hadOv ? 1 : 0, ov,
                  static_cast<int32_t>(getRegU32(ctx, 2)), ra);
      std::fflush(stdout);
    }
  }
}

// 0x00490750: DelayThread alarm callback (NFSMW_DIAG diagnostic hook)
void override_sub_00490750(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t alarmId = getRegU32(ctx, 4);
  const uint32_t ticks = getRegU32(ctx, 5);
  const uint32_t argTid = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    static uint32_t s_log = 0;
    if (++s_log <= 30) {
      std::printf("[nfsmw-alarm] cb 0x00490750 ENTER(id=%u, ticks=%u, "
                  "tid=0x%08X, ra=0x%08X)\n",
                  alarmId, ticks, argTid, ra);
      std::fflush(stdout);
    }
  }
  ::sub_00490750_0x490750(rdram, ctx, runtime);
  if (std::getenv("NFSMW_DIAG")) {
    static uint32_t s_exitLog = 0;
    if (++s_exitLog <= 30) {
      std::printf("[nfsmw-alarm] cb 0x00490750 EXIT pc=0x%08X v0=%d\n", ctx->pc,
                  static_cast<int32_t>(getRegU32(ctx, 2)));
      std::fflush(stdout);
    }
  }
}

// 0x0048C468: Empty RealFile leaf callback (jr $ra; nop)
void override_sub_0048C468(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0028E248: FECustomizationRecord slot zeroing helper: memset(dest=$a0, 0,
// 0x1C)
void override_sub_0028E248(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t dest = getRegU32(ctx, 4);
  if (uint8_t *dstHost = resolveGuestRange(rdram, dest, 0x1Cu, true)) {
    std::memset(dstHost, 0, 0x1Cu);
  }
  setRegU32(ctx, 2, dest);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x001C6370: CSIS Memory Free method wrapper
void override_sub_001C6370(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t pool = readGuest32(rdram, 0x00541418u);
  if (!isValidGuestPtr(pool)) {
    ctx->pc = getRegU32(ctx, 31);
    return;
  }
  setRegU32(ctx, 4, pool);
  SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x00540000u));
  ctx->pc = 0x0015FE88u;
  ::sub_0015FE88_0x15fe88(rdram, ctx, runtime);
}

// 0x001A9F58, 0x001A9F60, 0x001A98D8, 0x001A9CC8: Empty no-op methods (jr $ra)
void override_sub_001A9F58(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  ctx->pc = getRegU32(ctx, 31);
}

// 0x001AA318, 0x001A9CE0: Zero-returning methods (jr $ra; move $v0, $zero)
void override_sub_001AA318(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  setRegU32(ctx, 2, 0u);
  ctx->pc = getRegU32(ctx, 31);
}

// Sanitize circular doubly-linked free-list at pool + 4 before allocator/free walks
static void sanitizePoolFreeList(uint8_t *rdram, uint32_t pool) {
  if (!isValidGuestPtr(pool)) {
    return;
  }
  const uint32_t sentinel = pool + 4u;
  const uint32_t head = readGuest32(rdram, sentinel);
  if (head == 0u || !isValidGuestPtr(head)) {
    writeGuest32(rdram, sentinel, sentinel);
    writeGuest32(rdram, sentinel + 4u, sentinel);
    return;
  }
  uint32_t prev = sentinel;
  uint32_t curr = head;
  constexpr uint32_t kMaxWalk = 65536u;
  for (uint32_t step = 0u; curr != sentinel && step < kMaxWalk; ++step) {
    if (!isValidGuestPtr(curr)) {
      writeGuest32(rdram, prev, sentinel);
      writeGuest32(rdram, sentinel + 4u, prev);
      return;
    }
    const uint32_t currPrev = readGuest32(rdram, curr + 4u);
    if (currPrev == 0u || !isValidGuestPtr(currPrev)) {
      writeGuest32(rdram, curr + 4u, prev);
    }
    const uint32_t next = readGuest32(rdram, curr);
    if (next == 0u || next == curr || !isValidGuestPtr(next) ||
        step + 1u == kMaxWalk) {
      writeGuest32(rdram, curr, sentinel);
      writeGuest32(rdram, sentinel + 4u, curr);
      return;
    }
    prev = curr;
    curr = next;
  }
}

// 0x00161058: Pool free with free-list integrity guard and debug fill bounds check
void override_sub_00161058(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  switch (ctx->pc) {
  case 0x0016108Cu:
    goto label_16108c;
  case 0x001610B4u:
    goto label_1610b4;
  case 0x001611BCu:
    goto label_1611bc;
  case 0x001611D0u:
    goto label_1611d0;
  default:
    break;
  }

  {
    const uint32_t sp = getRegU32(ctx, 29) - 0x50u;
    setRegU32(ctx, 29, sp);
    writeGuest64(rdram, sp + 0x20u, GPR_U64(ctx, 18)); // $s2
    writeGuest64(rdram, sp + 0x10u, GPR_U64(ctx, 17)); // $s1
    const uint32_t a1 = getRegU32(ctx, 5);
    const uint32_t a2 = getRegU32(ctx, 6);
    setRegU64(ctx, 18, a1);                            // $s2 = block
    writeGuest64(rdram, sp + 0x00u, GPR_U64(ctx, 16)); // $s0
    setRegU64(ctx, 17, a2);                            // $s1 = size
    writeGuest64(rdram, sp + 0x40u, GPR_U64(ctx, 31)); // $ra
    const uint32_t a0 = getRegU32(ctx, 4);
    setRegU64(ctx, 16, a0);                            // $s0 = pool
    writeGuest64(rdram, sp + 0x30u, GPR_U64(ctx, 19)); // $s3

    if (a2 == 0u) {
      const uint64_t ret_ra = readGuest64(rdram, sp + 0x40u);
      setRegU64(ctx, 31, ret_ra);
      setRegU64(ctx, 19, readGuest64(rdram, sp + 0x30u));
      setRegU64(ctx, 18, readGuest64(rdram, sp + 0x20u));
      setRegU64(ctx, 17, readGuest64(rdram, sp + 0x10u));
      setRegU64(ctx, 16, readGuest64(rdram, sp + 0x00u));
      setRegU32(ctx, 29, sp + 0x50u);
      ctx->pc = static_cast<uint32_t>(ret_ra);
      return;
    }

    const uint32_t s3 = a0 + 0x40u;
    setRegU64(ctx, 19, s3);
    setRegU64(ctx, 4, s3);
    setRegU32(ctx, 31, 0x0016108Cu);
    ctx->pc = 0x0015B758u;
    if (!runtime->dispatchGuestBranch(rdram, ctx, 0x0015B758u, 0x00161084u,
                                      0x0016108Cu,
                                      PS2Runtime::GuestBranchKind::DirectCall,
                                      "JAL")) {
      return;
    }
  }

label_16108c:
  {
    const uint32_t s0 = getRegU32(ctx, 16);
    sanitizePoolFreeList(rdram, s0);
    if (readGuest32(rdram, 0x005396B0u) != 0u &&
        readGuest32(rdram, s0 + 0x3Cu) != 0u) {
      setRegU64(ctx, 4, GPR_U64(ctx, 16));
      setRegU64(ctx, 5, GPR_U64(ctx, 18));
      setRegU64(ctx, 6, GPR_U64(ctx, 17));
      setRegU32(ctx, 31, 0x001610B4u);
      ctx->pc = 0x00161C18u;
      if (!runtime->dispatchGuestBranch(rdram, ctx, 0x00161C18u, 0x001610ACu,
                                        0x001610B4u,
                                        PS2Runtime::GuestBranchKind::DirectCall,
                                        "JAL")) {
        return;
      }
    }
  }

label_1610b4:
  {
    const uint32_t s0 = getRegU32(ctx, 16);
    const uint32_t s1 = getRegU32(ctx, 17);
    const uint32_t s2 = getRegU32(ctx, 18);
    const uint32_t s3 = getRegU32(ctx, 19);
    const uint32_t sentinel = s0 + 4u;

    uint32_t v1 = s2;
    uint32_t a1 = readGuest32(rdram, sentinel);
    writeGuest32(rdram, v1 + 12u, 0x44443333u);
    writeGuest32(rdram, v1 + 8u, s1);

    uint32_t t1 = readGuest32(rdram, s0 + 0x38u);
    const uint32_t a2 = s1;
    v1 += 0x10u;

    if (a1 != sentinel && !(v1 < a1)) {
      a1 = readGuest32(rdram, a1);
      for (uint32_t step = 0u;
           a1 != sentinel && !(s2 < a1) && step < 65536u; ++step) {
        const uint32_t next = readGuest32(rdram, a1);
        if (next == 0u || next == a1 || !isValidGuestPtr(next)) {
          a1 = sentinel;
          break;
        }
        a1 = next;
      }
    }

    uint32_t v0 = readGuest32(rdram, a1 + 4u);
    uint32_t t0 = s2 + a2;
    uint32_t a0 = t0;
    const uint32_t a3 = v1;

    writeGuest32(rdram, v0, s2);
    writeGuest32(rdram, a1 + 4u, s2);
    writeGuest32(rdram, s2 + 4u, v0);
    writeGuest32(rdram, s2, a1);

    if (t0 == a1) {
      const uint32_t nextPrev = readGuest32(rdram, a0 + 4u);
      t0 += 0x10u;
      const uint32_t nextSize = readGuest32(rdram, a0 + 8u);
      const uint32_t nextNext = readGuest32(rdram, a0);
      writeGuest32(rdram, nextPrev, nextNext);
      writeGuest32(rdram, nextNext + 4u, nextPrev);
      writeGuest32(rdram, s2 + 8u, a2 + nextSize);
    }

    a0 = readGuest32(rdram, s2 + 4u);
    const uint32_t prevSize = readGuest32(rdram, a0 + 8u);
    if (a0 + prevSize == s2) {
      const uint32_t curSize = readGuest32(rdram, s2 + 8u);
      const uint32_t curNext = readGuest32(rdram, s2);
      writeGuest32(rdram, a0, curNext);
      writeGuest32(rdram, curNext + 4u, a0);
      writeGuest32(rdram, a0 + 8u, prevSize + curSize);
    }

    if (t1 != 0u) {
      const uint32_t fillSize = t0 - a3;
      if (fillSize > 0u && fillSize <= 0x01000000u && isValidGuestPtr(a3)) {
        const bool useCountFill = (readGuest32(rdram, 0x005396A8u) != 0u);
        setRegU64(ctx, 4, a3);
        setRegU64(ctx, 5, useCountFill ? (ctx->cop0_count & 0xFFu) : 0xEEu);
        setRegU64(ctx, 6, fillSize);
        const uint32_t retPc = useCountFill ? 0x001611BCu : 0x001611D0u;
        const uint32_t callPc = useCountFill ? 0x001611B4u : 0x001611C8u;
        setRegU32(ctx, 31, retPc);
        ctx->pc = 0x0015E070u;
        if (!runtime->dispatchGuestBranch(rdram, ctx, 0x0015E070u, callPc, retPc,
                                          PS2Runtime::GuestBranchKind::DirectCall,
                                          "JAL")) {
          return;
        }
      }
    }
    setRegU64(ctx, 4, s3);
  }
  goto label_1611d4;

label_1611bc:
label_1611d0:
  setRegU64(ctx, 4, GPR_U64(ctx, 19));

label_1611d4:
  {
    const uint32_t sp = getRegU32(ctx, 29);
    const uint64_t ret_ra = readGuest64(rdram, sp + 0x40u);
    setRegU64(ctx, 31, ret_ra);
    setRegU64(ctx, 19, readGuest64(rdram, sp + 0x30u));
    setRegU64(ctx, 18, readGuest64(rdram, sp + 0x20u));
    setRegU64(ctx, 17, readGuest64(rdram, sp + 0x10u));
    setRegU64(ctx, 16, readGuest64(rdram, sp + 0x00u));
    setRegU32(ctx, 29, sp + 0x50u);
    ctx->pc = 0x0015B760u;
    override_sub_00490D38(rdram, ctx, runtime);
    return;
  }
}

// 0x00161210: Pool allocator with free-list integrity guard
void override_sub_00161210(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (ctx->pc == 0u || ctx->pc == 0x00161210u) {
    sanitizePoolFreeList(rdram, getRegU32(ctx, 4));
  } else if (ctx->pc == 0x00161274u) {
    sanitizePoolFreeList(rdram, getRegU32(ctx, 19)); // $s3 = pool
  }
  ::sub_00161210_0x161210(rdram, ctx, runtime);
}

// 0x002BAEB8: Attrib::Vault init with fast-boot hardware delay loop bypass
void override_sub_002BAEB8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  auto callDirect = [&](uint32_t target, uint32_t callPc, uint32_t retPc) -> bool {
    setRegU32(ctx, 31, retPc);
    ctx->pc = target;
    return runtime->dispatchGuestBranch(rdram, ctx, target, callPc, retPc,
                                        PS2Runtime::GuestBranchKind::DirectCall,
                                        "JAL");
  };

  switch (ctx->pc) {
  case 0x002BAEDCu:
    goto label_2baedc;
  case 0x002BAEECu:
    goto label_2baeec;
  case 0x002BAEFCu:
    goto label_2baefc;
  case 0x002BAF0Cu:
    goto label_2baf0c;
  case 0x002BAF18u:
    goto label_2baf18;
  case 0x002BAF24u:
    goto label_2baf24;
  case 0x002BAF34u:
    goto label_2baf34;
  case 0x002BAF3Cu:
    goto label_2baf3c;
  case 0x002BAF6Cu:
    goto label_2baf6c;
  case 0x002BAF7Cu:
    goto label_2baf7c;
  case 0x002BAF90u:
    goto label_2baf90;
  case 0x002BAF9Cu:
    goto label_2baf9c;
  case 0x002BAFA8u:
    goto label_2bafa8;
  case 0x002BAFB4u:
    goto label_2bafb4;
  case 0x002BAFBCu:
    goto label_2bafbc;
  case 0x002BAFC4u:
    goto label_2bafc4;
  case 0x002BAFCCu:
    goto label_2bafcc;
  case 0x002BAFD4u:
    goto label_2bafd4;
  case 0x002BAFDCu:
    goto label_2bafdc;
  case 0x002BAFE4u:
    goto label_2bafe4;
  case 0x002BAFECu:
    goto label_2bafec;
  default:
    break;
  }

  {
    const uint32_t sp = getRegU32(ctx, 29) - 0xC0u;
    setRegU32(ctx, 29, sp);
    writeGuest64(rdram, sp + 0xA0u, GPR_U64(ctx, 18)); // $s2
    writeGuest64(rdram, sp + 0x90u, GPR_U64(ctx, 17)); // $s1
    const uint32_t s2 = getRegU32(ctx, 4);
    setRegU64(ctx, 18, s2);                            // $s2 = a0
    writeGuest64(rdram, sp + 0x80u, GPR_U64(ctx, 16)); // $s0
    writeGuest64(rdram, sp + 0xB0u, GPR_U64(ctx, 31)); // $ra
    setRegU64(ctx, 4, sp);
    setRegU64(ctx, 5, readGuest32(rdram, s2 + 0x30u));
    if (!callDirect(0x00162C20u, 0x002BAED4u, 0x002BAEDCu)) {
      return;
    }
  }
label_2baedc:
  setRegU64(ctx, 4, getRegU32(ctx, 29));
  setRegU64(ctx, 5, 0x004E4F20u);
  if (!callDirect(0x00163528u, 0x002BAEE4u, 0x002BAEECu)) {
    return;
  }
label_2baeec:
  setRegU64(ctx, 4, getRegU32(ctx, 2));
  setRegU64(ctx, 5, 0x004E4F28u);
  if (!callDirect(0x00162C20u, 0x002BAEF4u, 0x002BAEFCu)) {
    return;
  }
label_2baefc:
  setRegU64(ctx, 4, getRegU32(ctx, 29));
  setRegU64(ctx, 5, 0u);
  setRegU64(ctx, 6, 0u);
  if (!callDirect(0x0031C048u, 0x002BAF04u, 0x002BAF0Cu)) {
    return;
  }
label_2baf0c:
  setRegU64(ctx, 17, getRegU32(ctx, 2)); // $s1 = $v0
  setRegU64(ctx, 4, getRegU32(ctx, 17));
  if (!callDirect(0x0031F8A8u, 0x002BAF10u, 0x002BAF18u)) {
    return;
  }
label_2baf18:
  setRegU64(ctx, 4, readGuest32(rdram, getRegU32(ctx, 17) + 8u));
  setRegU64(ctx, 5, 0x1040u);
  if (!callDirect(0x00162230u, 0x002BAF1Cu, 0x002BAF24u)) {
    return;
  }
label_2baf24:
  setRegU64(ctx, 16, getRegU32(ctx, 2)); // $s0 = $v0
  setRegU64(ctx, 4, getRegU32(ctx, 17));
  setRegU64(ctx, 5, getRegU32(ctx, 16));
  if (!callDirect(0x0031F9C0u, 0x002BAF2Cu, 0x002BAF34u)) {
    return;
  }
label_2baf34:
  setRegU64(ctx, 4, getRegU32(ctx, 17));
  if (!callDirect(0x00162500u, 0x002BAF34u, 0x002BAF3Cu)) {
    return;
  }
label_2baf3c:
  // NFSMW-Port: Store vault header pointer ($s0 -> 0x44($s2)) and skip nop delay loop
  writeGuest32(rdram, getRegU32(ctx, 18) + 0x44u, getRegU32(ctx, 16));
  setRegU64(ctx, 4, readGuest32(rdram, getRegU32(ctx, 18) + 0x6Cu));
  if (!callDirect(0x001507E8u, 0x002BAF64u, 0x002BAF6Cu)) {
    return;
  }
label_2baf6c:
  setRegU64(ctx, 16, SLL32(getRegU32(ctx, 2), 14)); // $s0 = $v0 << 14
  setRegU64(ctx, 4, getRegU32(ctx, 16));
  setRegU64(ctx, 5, 0x40u);
  if (!callDirect(0x00162230u, 0x002BAF74u, 0x002BAF7Cu)) {
    return;
  }
label_2baf7c:
  {
    const uint32_t s2 = getRegU32(ctx, 18);
    const uint32_t v0 = getRegU32(ctx, 2);
    writeGuest32(rdram, s2 + 0x80u, v0);
    setRegU64(ctx, 4, readGuest32(rdram, s2 + 0x6Cu));
    setRegU64(ctx, 5, v0);
    setRegU64(ctx, 6, getRegU32(ctx, 16));
    if (!callDirect(0x001504F8u, 0x002BAF88u, 0x002BAF90u)) {
      return;
    }
  }
label_2baf90:
  setRegU64(ctx, 4, getRegU32(ctx, 18));
  setRegU64(ctx, 5, readGuest32(rdram, getRegU32(ctx, 18) + 0x44u));
  if (!callDirect(0x002BB088u, 0x002BAF94u, 0x002BAF9Cu)) {
    return;
  }
label_2baf9c:
  setRegU64(ctx, 4, getRegU32(ctx, 18));
  setRegU64(ctx, 5, readGuest32(rdram, getRegU32(ctx, 18) + 0x44u));
  if (!callDirect(0x002BB4E8u, 0x002BAFA0u, 0x002BAFA8u)) {
    return;
  }
label_2bafa8:
  setRegU64(ctx, 4, getRegU32(ctx, 18));
  setRegU64(ctx, 5, readGuest32(rdram, getRegU32(ctx, 18) + 0x44u));
  if (!callDirect(0x002BB520u, 0x002BAFACu, 0x002BAFB4u)) {
    return;
  }
label_2bafb4:
  setRegU64(ctx, 4, getRegU32(ctx, 18));
  if (!callDirect(0x002BB5F0u, 0x002BAFB4u, 0x002BAFBCu)) {
    return;
  }
label_2bafbc:
  setRegU64(ctx, 4, getRegU32(ctx, 18));
  if (!callDirect(0x002BB950u, 0x002BAFBCu, 0x002BAFC4u)) {
    return;
  }
label_2bafc4:
  setRegU64(ctx, 4, getRegU32(ctx, 18));
  if (!callDirect(0x002C19A8u, 0x002BAFC4u, 0x002BAFCCu)) {
    return;
  }
label_2bafcc:
  setRegU64(ctx, 4, getRegU32(ctx, 18));
  if (!callDirect(0x002C1DC0u, 0x002BAFCCu, 0x002BAFD4u)) {
    return;
  }
label_2bafd4:
  setRegU64(ctx, 4, getRegU32(ctx, 18));
  if (!callDirect(0x002C0AF0u, 0x002BAFD4u, 0x002BAFDCu)) {
    return;
  }
label_2bafdc:
  setRegU64(ctx, 4, getRegU32(ctx, 18));
  if (!callDirect(0x002C0D20u, 0x002BAFDCu, 0x002BAFE4u)) {
    return;
  }
label_2bafe4:
  setRegU64(ctx, 4, getRegU32(ctx, 18));
  if (!callDirect(0x002C0EC0u, 0x002BAFE4u, 0x002BAFECu)) {
    return;
  }
label_2bafec:
  {
    const uint32_t sp = getRegU32(ctx, 29);
    const uint64_t ret_ra = readGuest64(rdram, sp + 0xB0u);
    setRegU64(ctx, 31, ret_ra);
    setRegU64(ctx, 18, readGuest64(rdram, sp + 0xA0u));
    setRegU64(ctx, 17, readGuest64(rdram, sp + 0x90u));
    setRegU64(ctx, 16, readGuest64(rdram, sp + 0x80u));
    setRegU32(ctx, 29, sp + 0xC0u);
    ctx->pc = static_cast<uint32_t>(ret_ra);
  }
}

// 0x0015A760: Event notification with poisoned/dead observer callback guard
void override_sub_0015A760(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  switch (ctx->pc) {
  case 0x0015A7A0u:
    goto label_15a7a0;
  case 0x0015A7ACu:
    goto label_15a7ac;
  case 0x0015A7E4u:
    goto label_15a7e4;
  default:
    break;
  }

  {
    const uint32_t sp = getRegU32(ctx, 29) - 0x50u;
    setRegU32(ctx, 29, sp);
    writeGuest64(rdram, sp + 0x10u, GPR_U64(ctx, 17)); // $s1
    writeGuest64(rdram, sp + 0x40u, GPR_U64(ctx, 31)); // $ra
    const uint32_t s1 = getRegU32(ctx, 4);
    setRegU64(ctx, 17, s1);                            // $s1 = a0
    writeGuest64(rdram, sp + 0x30u, GPR_U64(ctx, 19)); // $s3
    writeGuest64(rdram, sp + 0x20u, GPR_U64(ctx, 18)); // $s2
    writeGuest64(rdram, sp + 0x00u, GPR_U64(ctx, 16)); // $s0

    if (readGuest16(rdram, s1 + 4u) != 0u) {
      const uint64_t ret_ra = readGuest64(rdram, sp + 0x40u);
      setRegU64(ctx, 31, ret_ra);
      setRegU64(ctx, 19, readGuest64(rdram, sp + 0x30u));
      setRegU64(ctx, 18, readGuest64(rdram, sp + 0x20u));
      setRegU64(ctx, 17, readGuest64(rdram, sp + 0x10u));
      setRegU64(ctx, 16, readGuest64(rdram, sp + 0x00u));
      setRegU32(ctx, 29, sp + 0x50u);
      ctx->pc = static_cast<uint32_t>(ret_ra);
      return;
    }

    const uint16_t flags6 = readGuest16(rdram, s1 + 6u);
    setRegU64(ctx, 4, readGuest32(rdram, 0x00538694u));
    setRegU64(ctx, 5, flags6 & 0x7FFFu);
    setRegU64(ctx, 18, 0u); // $s2 = 0
    setRegU32(ctx, 31, 0x0015A7A0u);
    ctx->pc = 0x00153DB8u;
    if (!runtime->dispatchGuestBranch(rdram, ctx, 0x00153DB8u, 0x0015A798u,
                                      0x0015A7A0u,
                                      PS2Runtime::GuestBranchKind::DirectCall,
                                      "JAL")) {
      return;
    }
  }

label_15a7a0:
  setRegU64(ctx, 19, readGuest32(rdram, getRegU32(ctx, 2) + 0x10u)); // $s3
  setRegU64(ctx, 4, GPR_U64(ctx, 17));
  setRegU32(ctx, 31, 0x0015A7ACu);
  ctx->pc = 0x0015AB30u;
  if (!runtime->dispatchGuestBranch(rdram, ctx, 0x0015AB30u, 0x0015A7A4u,
                                    0x0015A7ACu,
                                    PS2Runtime::GuestBranchKind::DirectCall,
                                    "JAL")) {
    return;
  }

label_15a7ac:
  {
    const uint32_t s1 = getRegU32(ctx, 17);
    const uint32_t v0 = getRegU32(ctx, 2) + 8u;
    setRegU64(ctx, 2, v0);
    setRegU64(ctx, 16, s1 + v0); // $s0 = s1 + v0 + 8
    const uint16_t count = readGuest16(rdram, s1 + 2u);
    if (count == 0u) {
      goto label_15a7f4;
    }
  }

  for (;;) {
    {
      const uint32_t s3 = getRegU32(ctx, 19);
      const uint32_t s2 = getRegU32(ctx, 18) + 1u;
      const uint32_t s0 = getRegU32(ctx, 16);
      setRegU64(ctx, 18, s2);
      setRegU64(ctx, 16, s0 + 4u);

      if (isValidGuestPtr(s3)) {
        const uint32_t vtable = readGuest32(rdram, s3);
        if (isValidGuestPtr(vtable)) {
          const uint32_t jumpTarget = readGuest32(rdram, vtable + 0x24u);
          if (jumpTarget >= 0x00100000u && jumpTarget < 0x02000000u &&
              jumpTarget != 0x22222222u && runtime->hasFunction(jumpTarget)) {
            const int32_t thisAdj =
                static_cast<int16_t>(readGuest16(rdram, vtable + 0x20u));
            setRegU64(ctx, 5, readGuest32(rdram, s0));
            setRegU64(ctx, 4, s3 + static_cast<uint32_t>(thisAdj));
            setRegU32(ctx, 31, 0x0015A7E4u);
            ctx->pc = jumpTarget;
            if (!runtime->dispatchGuestBranch(
                    rdram, ctx, jumpTarget, 0x0015A7DCu, 0x0015A7E4u,
                    PS2Runtime::GuestBranchKind::IndirectCall, "JALR")) {
              return;
            }
          }
        }
      }
    }

  label_15a7e4:
    const uint32_t s1 = getRegU32(ctx, 17);
    const uint32_t s2 = getRegU32(ctx, 18);
    const uint16_t count = readGuest16(rdram, s1 + 2u);
    if (s2 >= count) {
      break;
    }
  }

label_15a7f4:
  {
    const uint32_t sp = getRegU32(ctx, 29);
    const uint64_t ret_ra = readGuest64(rdram, sp + 0x40u);
    setRegU64(ctx, 31, ret_ra);
    setRegU64(ctx, 19, readGuest64(rdram, sp + 0x30u));
    setRegU64(ctx, 18, readGuest64(rdram, sp + 0x20u));
    setRegU64(ctx, 17, readGuest64(rdram, sp + 0x10u));
    setRegU64(ctx, 16, readGuest64(rdram, sp + 0x00u));
    setRegU32(ctx, 29, sp + 0x50u);
    ctx->pc = static_cast<uint32_t>(ret_ra);
  }
}

// 0x00160FA0: Inline pool helper from sub_00160E98 tail -> sub_00161058
void override_sub_00160FA0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a2 = getRegU32(ctx, 6);
  setRegU32(ctx, 2, a0);  // v0 = a0
  setRegU32(ctx, 12, a2); // t0 = a2
  uint32_t v1 = readGuest32(rdram, a0 + 0x24u);
  uint32_t a3 = readGuest32(rdram, a0);
  setRegU32(ctx, 7, a3); // a3 = *a0
  v1 += a2;
  setRegU32(ctx, 3, v1); // v1 = v1 + t0
  writeGuest32(rdram, a0 + 0x24u, v1);
  ctx->pc = 0x00161058u;
  override_sub_00161058(rdram, ctx, runtime);
}

// 0x00162AA8: Memory pool manager init bridge (sub_00162AA8 -> sub_00161F70 ->
// sub_00160E98 -> 0x00160FA0)
void override_sub_00162AA8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  ::sub_00162AA8_0x162aa8(rdram, ctx, runtime);
  if (ctx->pc == 0x00160FA0u) {
    override_sub_00160FA0(rdram, ctx, runtime);
  }
  if (ctx->pc == 0x00162AECu) {
    // Epilogue of sub_00162AA8:
    const uint32_t s0 = getRegU32(ctx, 16);
    const uint32_t v1 = readGuest32(rdram, s0 - 0x68F8u);
    setRegU32(ctx, 3, v1);
    setRegU32(ctx, 2, 0x00540000u);
    const uint32_t sp = getRegU32(ctx, 29);
    const uint64_t ret_ra = readGuest64(rdram, sp + 0x20u);
    const uint64_t ret_s1 = readGuest64(rdram, sp + 0x10u);
    const uint64_t ret_s0 = readGuest64(rdram, sp + 0x00u);
    setRegU64(ctx, 31, ret_ra);
    setRegU64(ctx, 17, ret_s1);
    setRegU64(ctx, 16, ret_s0);
    writeGuest32(rdram, 0x005396F8u, v1);
    setRegU32(ctx, 29, sp + 0x30u);
    ctx->pc = static_cast<uint32_t>(ret_ra);
  }
}

// 0x00161F70: Pool allocator initialization wrapper
void override_sub_00161F70(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t saved_ra = getRegU32(ctx, 31);
  ::sub_00161F70_0x161f70(rdram, ctx, runtime);
  if (ctx->pc == 0x00160FA0u) {
    override_sub_00160FA0(rdram, ctx, runtime);
  }
  if (ctx->pc == 0u || ctx->pc == 0x00160FA0u || ctx->pc == 0x00161058u) {
    ctx->pc = saved_ra;
  }
}

// 0x00293370: Linked list insertion helper (mid-function tail jump destination)
void override_sub_00293370(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  const uint32_t a2 = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);

  if (a2 != 0u) {
    if (a1 == 0u) {
      const uint32_t v0 = readGuest32(rdram, a0 + 4u);
      writeGuest32(rdram, a2, v0); // node->next = v0 (ALWAYS written)
      if (v0 != 0u) {
        writeGuest32(rdram, v0 + 4u, a2);
      }
      writeGuest32(rdram, a2 + 4u, 0u);
      writeGuest32(rdram, a0 + 4u, a2);
    } else {
      const uint32_t v0 = readGuest32(rdram, a1);
      writeGuest32(rdram, a2, v0); // node->next = v0 (ALWAYS written)
      if (v0 != 0u) {
        writeGuest32(rdram, v0 + 4u, a2);
      }
      writeGuest32(rdram, a2 + 4u, a1);
      writeGuest32(rdram, a1, a2);
    }

    const uint32_t v0_8 = readGuest32(rdram, a0 + 8u);
    if (v0_8 == a1) {
      writeGuest32(rdram, a0 + 8u, a2);
    }

    const uint32_t count = readGuest32(rdram, a0) + 1u;
    writeGuest32(rdram, a0, count);
  }

  ctx->pc = ra;
}

// 0x0029C1A8: Priority-sorted linked list insertion (tail jump to 0x00293370)
void override_sub_0029C1A8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);       // list
  const uint32_t a1 = getRegU32(ctx, 5);       // node
  uint32_t curr = readGuest32(rdram, a0 + 8u); // list->tail
  const uint32_t node = a1;

  if (curr != 0u) {
    const int32_t nodePrio =
        static_cast<int32_t>(readGuest32(rdram, node + 0x28u));
    int32_t currPrio = static_cast<int32_t>(readGuest32(rdram, curr + 0x28u));
    while (curr != 0u && nodePrio < currPrio) {
      curr = readGuest32(rdram, curr + 4u); // curr->prev
      if (curr != 0u) {
        currPrio = static_cast<int32_t>(readGuest32(rdram, curr + 0x28u));
      }
    }
  }

  setRegU32(ctx, 4, a0);
  setRegU32(ctx, 5, curr);
  setRegU32(ctx, 6, node);
  override_sub_00293370(rdram, ctx, runtime);
}

// 0x002A1FF8: Tail jump to 0x00293370 (insert node into tail)
void override_sub_002A1FF8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t a1 = getRegU32(ctx, 5);
  setRegU32(ctx, 6, a1);                          // a2 = a1
  setRegU32(ctx, 5, readGuest32(rdram, a0 + 8u)); // a1 = a0->tail
  override_sub_00293370(rdram, ctx, runtime);
}

// 0x002A2008: Tail jump to 0x00293370 (insert node into head)
void override_sub_002A2008(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a1 = getRegU32(ctx, 5);
  setRegU32(ctx, 6, a1); // a2 = a1
  setRegU32(ctx, 5, 0u); // a1 = 0
  override_sub_00293370(rdram, ctx, runtime);
}

// 0x00243B90: System/Service init step
void override_sub_00243B90(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t orig_ra = getRegU32(ctx, 31);
  const uint32_t orig_sp = getRegU32(ctx, 29);
  std::printf("[nfsmw-init] sub_00243B90 ENTER: ra=0x%08X sp=0x%08X\n", orig_ra,
              orig_sp);
  std::fflush(stdout);
  ::sub_00243B90_0x243b90(rdram, ctx, runtime);
  std::printf("[nfsmw-init] sub_00243B90 DONE: v0=0x%08X pc=0x%08X ra=0x%08X "
              "(orig_ra=0x%08X)\n",
              getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 31), orig_ra);
  std::fflush(stdout);

  // Always cleanly return to caller ra and restore caller sp!
  ctx->pc = orig_ra;
  setRegU32(ctx, 31, orig_ra);
  setRegU32(ctx, 29, orig_sp);
}

// 0x0027B520: Filter collection nodes by tag and dispatch func_27B470
void override_sub_0027B520(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_b520Count = 0;
  ++s_b520Count;
  const uint32_t head = getRegU32(ctx, 4);
  const uint32_t filterTag = getRegU32(ctx, 5);
  const uint32_t callerRa = getRegU32(ctx, 31);
  const uint32_t savedSp = getRegU32(ctx, 29);

  if (head == 0 || head >= 0x08000000u) {
    setReturnU32(ctx, 0u);
    ctx->pc = callerRa;
    return;
  }

  const uint32_t firstNode = readGuest32(rdram, head);
  if (firstNode == 0 || firstNode == head) {
    if (s_b520Count <= 10) {
      std::printf("[nfsmw-coll] sub_0027B520 #%u: empty list (first=0x%08X) -> "
                  "returning 0\n",
                  s_b520Count, firstNode);
      std::fflush(stdout);
    }
    setReturnU32(ctx, 0u);
    ctx->pc = callerRa;
    return;
  }

  // Collect matching nodes (up to 32):
  uint32_t matches[32];
  uint32_t matchCount = 0;
  uint32_t curr = firstNode;
  uint32_t steps = 0;

  const uint32_t specialTag = 0x9803F6E2u; // (lui 0x9803, ori 0xF6E2)

  while (curr != 0 && curr != head && steps < 1000) {
    ++steps;
    const uint32_t pSub = readGuest32(rdram, curr + 28); // lw $a1, 0x1C($v1)
    if (pSub != 0) {
      if (matchCount < 32) {
        if (filterTag != specialTag) {
          matches[matchCount++] = curr;
        } else {
          // lw $v0, 0x34($a1)
          const uint32_t flag = readGuest32(rdram, pSub + 52);
          if (flag != 0) {
            matches[matchCount++] = curr;
          }
        }
      }
    }
    curr = readGuest32(rdram, curr); // next node at offset 0
  }

  // For each matching node, dispatch func_27B470(curr, filterTag, 0, 0):
  for (uint32_t i = 0; i < matchCount; ++i) {
    const uint32_t node = matches[i];
    const uint32_t pSub = readGuest32(rdram, node + 28);
    if (pSub != 0) {
      setRegU32(ctx, 4, node);
      setRegU32(ctx, 5, filterTag);
      setRegU32(ctx, 6, 0u);
      setRegU32(ctx, 7, 0u);
      setRegU32(ctx, 31, 0x0027B5BCu);
      ::sub_0027B470_0x27b470(rdram, ctx, runtime);
    }
  }

  if (s_b520Count <= 10) {
    std::printf(
        "[nfsmw-coll] sub_0027B520 #%u DONE: head=0x%08X matches=%u steps=%u\n",
        s_b520Count, head, matchCount, steps);
    std::fflush(stdout);
  }

  setRegU32(ctx, 29, savedSp);
  setRegU32(ctx, 31, callerRa);
  setReturnU32(ctx, matchCount);
  ctx->pc = callerRa;
}

void override_sub_0027BBC8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  setRegU32(ctx, 5, 0xD0678849u);
  override_sub_0027B520(rdram, ctx, runtime);
}

void override_sub_0027BBD8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  setRegU32(ctx, 5, 0xC98356BAu);
  override_sub_0027B520(rdram, ctx, runtime);
}

// 0x0027B988: Resource Dictionary Lookup (Find node by name/path in bucket $a0)
void override_sub_0027B988(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_b988Count = 0;
  ++s_b988Count;
  const uint32_t head = getRegU32(ctx, 4);
  const uint32_t namePtr = getRegU32(ctx, 5);
  const uint32_t callerRa = getRegU32(ctx, 31);
  const uint32_t savedSp = getRegU32(ctx, 29);

  if (s_b988Count <= 10 || s_b988Count % 100 == 0) {
    std::printf("[nfsmw-dict] sub_0027B988 #%u ENTER: head=0x%08X "
                "namePtr=0x%08X ra=0x%08X sp=0x%08X\n",
                s_b988Count, head, namePtr, callerRa, savedSp);
    std::fflush(stdout);
  }

  if (head == 0 || head >= 0x08000000u) {
    setReturnU32(ctx, 0u);
    ctx->pc = callerRa;
    return;
  }

  const uint32_t firstNode = readGuest32(rdram, head);
  if (firstNode == 0 || firstNode == head) {
    if (s_b988Count <= 10) {
      std::printf("[nfsmw-dict] sub_0027B988 #%u: empty list (first=0x%08X) -> "
                  "returning 0\n",
                  s_b988Count, firstNode);
      std::fflush(stdout);
    }
    setReturnU32(ctx, 0u);
    ctx->pc = callerRa;
    return;
  }

  // 1. Get string start (sub_0027B7C0 takes $a1 in ctx->r[5], returns str in
  // $v0)
  setRegU32(ctx, 5, namePtr);
  setRegU32(ctx, 31, 0x0027B9ACu);
  ::sub_0027B7C0_0x27b7c0(rdram, ctx, runtime);
  const uint32_t strPtr = getRegU32(ctx, 2);

  // 2. Hash string (sub_002935D0 takes $a0 in ctx->r[4], returns hash in $v0)
  setRegU32(ctx, 4, strPtr);
  setRegU32(ctx, 31, 0x0027B9B4u);
  ::sub_002935D0_0x2935d0(rdram, ctx, runtime);
  const uint32_t targetHash = getRegU32(ctx, 2);

  // 3. Search circular doubly-linked list
  uint32_t curr = firstNode;
  uint32_t foundNode = 0;
  uint32_t steps = 0;

  while (curr != 0 && curr != head && steps < 1000) {
    ++steps;
    // Call sub_0027B3D8($a0 = curr) to get node hash:
    setRegU32(ctx, 4, curr);
    setRegU32(ctx, 31, 0x0027B9D0u);
    ::sub_0027B3D8_0x27b3d8(rdram, ctx, runtime);
    const uint32_t nodeHash = getRegU32(ctx, 2);

    if (nodeHash == targetHash) {
      foundNode = curr;
      break;
    }
    curr = readGuest32(rdram, curr); // next node at offset 0
  }

  if (foundNode != 0) {
    // Unlink foundNode:
    const uint32_t v1 = readGuest32(rdram, foundNode + 0);
    const uint32_t a0_prev = readGuest32(rdram, foundNode + 4);
    if (a0_prev != 0 && a0_prev < 0x08000000u) {
      writeGuest32(rdram, a0_prev + 0, v1);
    }
    if (v1 != 0 && v1 < 0x08000000u) {
      writeGuest32(rdram, v1 + 4, a0_prev);
    }

    // Insert foundNode at front of head:
    const uint32_t a1_first = readGuest32(rdram, head + 0);
    writeGuest32(rdram, head + 0, foundNode);
    if (a1_first != 0 && a1_first < 0x08000000u) {
      writeGuest32(rdram, a1_first + 4, foundNode);
    }
    writeGuest32(rdram, foundNode + 4, head);
    writeGuest32(rdram, foundNode + 0, a1_first);

    if (s_b988Count <= 10) {
      std::printf("[nfsmw-dict] sub_0027B988 #%u: FOUND node=0x%08X "
                  "(hash=0x%08X, steps=%u)\n",
                  s_b988Count, foundNode, targetHash, steps);
      std::fflush(stdout);
    }
    setReturnU32(ctx, foundNode);
  } else {
    if (s_b988Count <= 10) {
      std::printf("[nfsmw-dict] sub_0027B988 #%u: NOT FOUND (hash=0x%08X, "
                  "steps=%u, lastCurr=0x%08X)\n",
                  s_b988Count, targetHash, steps, curr);
      std::fflush(stdout);
    }
    setReturnU32(ctx, 0u);
  }

  setRegU32(ctx, 29, savedSp);
  setRegU32(ctx, 31, callerRa);
  ctx->pc = callerRa;
}

// 0x00317EF8: Scene and render coordinator
void override_sub_00317EF8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t saved_ra = getRegU32(ctx, 31);
  const uint32_t saved_sp = getRegU32(ctx, 29);
  std::printf("[nfsmw-scene] sub_00317EF8 ENTER: ra=0x%08X sp=0x%08X\n",
              saved_ra, saved_sp);
  std::fflush(stdout);
  ::sub_00317EF8_0x317ef8(rdram, ctx, runtime);
  while (ctx->pc == 0x00293370u) {
    override_sub_00293370(rdram, ctx, runtime);
    if (ctx->pc == 0x0024361Cu) {
      ::sub_00243560_0x243560(rdram, ctx, runtime);
    }
    if (ctx->pc == 0x00317F3Cu) {
      ::sub_00317EF8_0x317ef8(rdram, ctx, runtime);
    }
  }
  std::printf("[nfsmw-scene] sub_00317EF8 DONE: v0=0x%08X pc=0x%08X ra=0x%08X "
              "sp=0x%08X\n",
              getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 31),
              getRegU32(ctx, 29));
  std::fflush(stdout);
  if (ctx->pc != saved_ra) {
    std::printf("[nfsmw-scene] sub_00317EF8: fixing return pc from 0x%08X to "
                "saved_ra=0x%08X\n",
                ctx->pc, saved_ra);
    std::fflush(stdout);
    ctx->pc = saved_ra;
    setRegU32(ctx, 31, saved_ra);
    setRegU32(ctx, 29, saved_sp);
  }
}

// 0x00205E90: View Pass Scene Renderer / Geometry Submit
void override_sub_00205E90(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t saved_ra = getRegU32(ctx, 31);
  const uint32_t saved_sp = getRegU32(ctx, 29);

  ::sub_00205E90_0x205e90(rdram, ctx, runtime);

  // Check if function yielded due to eeCheckpointDue()
  if (ctx->pc >= 0x00205E90u && ctx->pc < 0x002060C0u) {
    return;
  }

  // If sub_00205E90 returned to an invalid address (data address >= 0x00500000
  // or < 0x00100000):
  if (ctx->pc < 0x00100000u || ctx->pc >= 0x00500000u) {
    std::printf("[nfsmw-render] sub_00205E90 returned to bad pc=0x%08X! "
                "Recovering to saved_ra=0x%08X (sp=0x%08X -> 0x%08X)\n",
                ctx->pc, saved_ra, getRegU32(ctx, 29), saved_sp);
    std::fflush(stdout);
    ctx->pc = saved_ra;
    setRegU32(ctx, 29, saved_sp);
    setRegU32(ctx, 31, saved_ra);
  } else if (ctx->pc == saved_ra && getRegU32(ctx, 29) != saved_sp) {
    std::printf("[nfsmw-render] Warning: sub_00205E90 unrestored sp=0x%08X -> "
                "fixing to saved_sp=0x%08X\n",
                getRegU32(ctx, 29), saved_sp);
    std::fflush(stdout);
    setRegU32(ctx, 29, saved_sp);
  }
}

// 0x0020B2E8: Main Render Dispatcher (24 view passes)
void override_sub_0020B2E8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  static uint32_t s_renderCount = 0;
  ++s_renderCount;
  const uint32_t saved_ra = getRegU32(ctx, 31);
  const uint32_t saved_sp = getRegU32(ctx, 29);
  s_currentRenderRa = saved_ra;
  s_currentRenderSp = saved_sp - 0xB40u;
  if ((s_renderCount <= 10) || (s_renderCount % 60 == 0)) {
    NFSMW_LOG("[nfsmw-render] sub_0020B2E8 (Render Dispatcher) #%u ENTER: "
              "ra=0x%08X sp=0x%08X\n",
              s_renderCount, saved_ra, saved_sp);
  }

  static const bool s_perf = isPerfEnabled();
  static auto s_winStart = std::chrono::steady_clock::now();
  static auto s_lastExit = s_winStart;
  static uint64_t s_winRenderUs = 0;
  static uint64_t s_winOutsideUs = 0;
  static uint32_t s_winFrames = 0;
  const auto _t0 = s_perf ? std::chrono::steady_clock::now()
                          : std::chrono::steady_clock::time_point{};
  if (s_perf && s_winFrames > 0) {
    s_winOutsideUs += static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(_t0 - s_lastExit)
            .count());
  }
  if (readGuest32(rdram, 0x00573E50u) == 6u) {
    static uint32_t s_fs6RenderOnce = 0u;
    if (s_fs6RenderOnce < 3u) {
      ++s_fs6RenderOnce;
      const uint8_t v8 = rdram[0x00548738u];
      const uint32_t v60 = readGuest32(rdram, 0x00548790u);
      const uint32_t v60_8 = isValidGuestPtr(v60) ? readGuest32(rdram, v60 + 8u) : 0u;
      std::printf("[nfsmw-hud] eDisplayFrame(fs=6) #%u: view8=%u view60=0x%08X view60_8=0x%08X cfeng=0x%08X\n",
                  s_fs6RenderOnce, static_cast<unsigned>(v8), v60, v60_8,
                  readGuest32(rdram, 0x0056DF20u));
      std::fflush(stdout);
    }
  }
  ::sub_0020B2E8_0x20b2e8(rdram, ctx, runtime);
  if (s_perf) {
    const auto _t1 = std::chrono::steady_clock::now();
    s_lastExit = _t1;
    const uint64_t _us = static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(_t1 - _t0)
            .count());
    s_winRenderUs += _us;
    s_eePerf.render3dUs += _us;
    ++s_winFrames;
    const auto _winUs =
        std::chrono::duration_cast<std::chrono::microseconds>(_t1 - s_winStart)
            .count();
    if (_winUs >= 1000000) {
      const double sec = _winUs / 1000000.0;
      std::printf("[perf:ee] %.1f FPS (%u f in %.2f s): render=%.2f ms/f, "
                  "outside=%.2f ms/f (last=%.2f ms)\n",
                  s_winFrames / sec, s_winFrames, sec,
                  (s_winRenderUs / 1000.0) / s_winFrames,
                  (s_winOutsideUs / 1000.0) / s_winFrames, _us / 1000.0);
      std::fflush(stdout);
      s_winStart = _t1;
      s_winRenderUs = 0;
      s_winOutsideUs = 0;
      s_winFrames = 0;
    }
  }

  // Check if function yielded due to eeCheckpointDue()
  if (ctx->pc >= 0x0020B2E8u && ctx->pc < 0x0020DCF0u) {
    return;
  }

  const uint32_t final_ra = getRegU32(ctx, 31);
  const uint32_t final_sp = getRegU32(ctx, 29);
  if ((s_renderCount <= 10) || (s_renderCount % 60 == 0)) {
    NFSMW_LOG("[nfsmw-render] sub_0020B2E8 #%u EXIT: v0=0x%08X pc=0x%08X "
              "ra=0x%08X (saved_ra=0x%08X) sp=0x%08X (saved_sp=0x%08X)\n",
              s_renderCount, getRegU32(ctx, 2), ctx->pc, final_ra, saved_ra,
              final_sp, saved_sp);
  }

  if (ctx->pc < 0x00100000u || ctx->pc >= 0x00500000u) {
    std::printf("[nfsmw-render] Fatal: sub_0020B2E8 bad pc=0x%08X, recovering "
                "to saved_ra=0x%08X\n",
                ctx->pc, saved_ra);
    std::fflush(stdout);
    ctx->pc = saved_ra;
    setRegU32(ctx, 31, saved_ra);
    setRegU32(ctx, 29, saved_sp);
  } else if (ctx->pc == saved_ra && getRegU32(ctx, 29) != saved_sp) {
    std::printf("[nfsmw-render] Warning: sub_0020B2E8 unrestored sp=0x%08X -> "
                "fixing to saved_sp=0x%08X\n",
                getRegU32(ctx, 29), saved_sp);
    std::fflush(stdout);
    setRegU32(ctx, 29, saved_sp);
  }
}

// 0x0015B750, 0x00164E30: Jump bridge -> MutexDelete (sub_00490C30)
void override_sub_0015B750(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  override_sub_00490C30(rdram, ctx, runtime);
}

// 0x0015B758, 0x00164E28: Jump bridge -> MutexLock (sub_00490C50)
void override_sub_0015B758(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  override_sub_00490C50(rdram, ctx, runtime);
}

// 0x0015B760, 0x00164E20: Jump bridge -> MutexUnlock (sub_00490D38)
void override_sub_0015B760(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  override_sub_00490D38(rdram, ctx, runtime);
}

// 0x00164E38: Return zero stub (jr $ra; move $v0, $zero)
void override_sub_00164E38(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  setRegU32(ctx, 2, 0u);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x00315EA8: Null-guard wrapper -> native sub_0031A908
void override_sub_00315EA8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  if (getRegU32(ctx, 4) == 0u) {
    static uint32_t sNullSkipCount = 0u;
    if (sNullSkipCount++ < 8u) {
      std::printf("[nfsmw-vfs] sub_00315EA8 skipped null node (ra=0x%08X)\n",
                  getRegU32(ctx, 31));
      std::fflush(stdout);
    }
    setReturnU32(ctx, 0u);
    ctx->pc = getRegU32(ctx, 31);
    return;
  }
  ctx->pc = 0x0031A908u;
  ::sub_0031A908_0x31a908(rdram, ctx, runtime);
}

// 0x00327CB0: Sort comparator (objA->field_0x1C >= objB->field_0x1C)
void override_sub_00327CB0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t a0 = GPR_U32(ctx, 4);
  const uint32_t a1 = GPR_U32(ctx, 5);
  const uint32_t v0 = isValidGuestPtr(a0) ? readGuest32(rdram, a0 + 0x1Cu) : 0u;
  const uint32_t v1 = isValidGuestPtr(a1) ? readGuest32(rdram, a1 + 0x1Cu) : 0u;
  const uint32_t result =
      (static_cast<int32_t>(v0) < static_cast<int32_t>(v1)) ? 0u : 1u;
  setRegU32(ctx, 2, result);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x0019E110: Virtual method in vtable 0x004CD2C0+0x74 (embedded inside
// sub_0019E058 in funcmap)
void override_sub_0019E110(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-override] sub_0019E110 (ListReset) called from ra=0x%08X\n",
        ra);
    std::fflush(stdout);
  }
  // 1. Copy 0x0053DF94 to 0x0053DF90
  const uint32_t val = readGuest32(rdram, 0x0053DF94u);
  writeGuest32(rdram, 0x0053DF90u, val);
  // 2. Clear 256 words at 0x0053DB20
  std::memset(rdram + (0x0053DB20u & 0x07FFFFFFu), 0, 256 * sizeof(uint32_t));
  // 3. Clear 26 words at 0x0053DF20
  std::memset(rdram + (0x0053DF20u & 0x07FFFFFFu), 0, 26 * sizeof(uint32_t));
  ctx->pc = ra;
}

// 0x00494110: VU0 / VPU status dispatcher (uses jump table at 0x0050C510)
void override_sub_00494110(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  repairJumpTables(rdram);
  ::sub_00494110_0x494110(rdram, ctx, runtime);
}

// 0x0038D200: Initialize streaming node header
void override_sub_0038D200(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t sp = getRegU32(ctx, 29);
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-diag] sub_0038D200 ENTRY: a0=0x%08X sp=0x%08X ra=0x%08X\n", a0,
        sp, ra);
    std::fflush(stdout);
  }
  ::sub_0038D200_0x38d200(rdram, ctx, runtime);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-diag] sub_0038D200 EXIT: pc=0x%08X sp=0x%08X ra=0x%08X\n",
        ctx->pc, getRegU32(ctx, 29), getRegU32(ctx, 31));
    std::fflush(stdout);
  }
}

// 0x0048E298: Link streaming node into device list
void override_sub_0048E298(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t a0 = getRegU32(ctx, 4);
  const uint32_t sp = getRegU32(ctx, 29);
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-diag] sub_0048E298 ENTRY: a0=0x%08X sp=0x%08X ra=0x%08X\n", a0,
        sp, ra);
    std::fflush(stdout);
  }
  ::sub_0048E298_0x48e298(rdram, ctx, runtime);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-diag] sub_0048E298 EXIT: v0=0x%08X pc=0x%08X sp=0x%08X "
                "ra=0x%08X\n",
                getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 29),
                getRegU32(ctx, 31));
    std::fflush(stdout);
  }
}

// 0x0038D1A0: Setup audio streaming device node
void override_sub_0038D1A0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t originalRa = getRegU32(ctx, 31);
  const uint32_t originalSp = getRegU32(ctx, 29);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-diag] sub_0038D1A0 ENTRY: sp=0x%08X ra=0x%08X\n",
                originalSp, originalRa);
    std::fflush(stdout);
  }

  // 1. Allocate 28-byte streaming node via MemoryPool::Allocate
  setRegU32(ctx, 4, 28u);
  setRegU32(ctx, 5, 0u);
  override_sub_00162230(rdram, ctx, runtime);
  const uint32_t node = getRegU32(ctx, 2);

  // 2. Initialize node via sub_0038D200
  setRegU32(ctx, 4, node);
  setRegU32(ctx, 31, 0x0038D1CCu);
  override_sub_0038D200(rdram, ctx, runtime);

  // 3. Store node into global 0x0057FC20
  writeGuest32(rdram, 0x0057FC20u, node);

  // 4. Link node via sub_0048E298
  setRegU32(ctx, 4, node);
  setRegU32(ctx, 31, 0x0038D1D8u);
  override_sub_0048E298(rdram, ctx, runtime);
  const uint32_t linkRes = getRegU32(ctx, 2);

  // 5. Store link result into global 0x0057FC24
  writeGuest32(rdram, 0x0057FC24u, linkRes);

  // 6. Format device path prefix "sb:\"
  const uint32_t dev = readGuest32(rdram, 0x005CBDDCu);
  if (isValidGuestPtr(dev)) {
    const uint32_t pathBuf = readGuest32(rdram, dev + 0x68u);
    const uint32_t nameBuf = readGuest32(rdram, dev + 0x64u);
    if (isValidGuestPtr(pathBuf)) {
      std::strcpy(reinterpret_cast<char *>(rdram + (pathBuf & 0x07FFFFFFu)),
                  "sb:\\");
    }
    if (isValidGuestPtr(nameBuf)) {
      writeGuest32(rdram, nameBuf, pathBuf);
    }
  }

  // 7. Clean return to caller of sub_0038D1A0 (0x00385ED8 in sub_00385E18)
  setReturnU32(ctx, 1u);
  setRegU32(ctx, 29, originalSp);
  setRegU32(ctx, 31, originalRa);
  ctx->pc = originalRa;

  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-diag] sub_0038D1A0 NATIVE SUCCESS -> returning to "
                "ra=0x%08X (sp=0x%08X)\n",
                originalRa, originalSp);
    std::fflush(stdout);
  }
}

// Bob Jenkins lookup2 (32-bit) hash calculation
inline uint32_t bStringHash32_calc(const uint8_t *k, uint32_t length,
                                   uint32_t initval = 0xABCDEF00u) {
  uint32_t a = 0x9E3779B9u;
  uint32_t b = 0x9E3779B9u;
  uint32_t c = initval;
  uint32_t len = length;

#define mix32(a, b, c)                                                         \
  {                                                                            \
    a -= b;                                                                    \
    a -= c;                                                                    \
    a ^= (c >> 13);                                                            \
    b -= c;                                                                    \
    b -= a;                                                                    \
    b ^= (a << 8);                                                             \
    c -= a;                                                                    \
    c -= b;                                                                    \
    c ^= (b >> 13);                                                            \
    a -= b;                                                                    \
    a -= c;                                                                    \
    a ^= (c >> 12);                                                            \
    b -= c;                                                                    \
    b -= a;                                                                    \
    b ^= (a << 16);                                                            \
    c -= a;                                                                    \
    c -= b;                                                                    \
    c ^= (b >> 5);                                                             \
    a -= b;                                                                    \
    a -= c;                                                                    \
    a ^= (c >> 3);                                                             \
    b -= c;                                                                    \
    b -= a;                                                                    \
    b ^= (a << 10);                                                            \
    c -= a;                                                                    \
    c -= b;                                                                    \
    c ^= (b >> 15);                                                            \
  }

  while (len >= 12u) {
    a += (static_cast<uint32_t>(k[0]) + (static_cast<uint32_t>(k[1]) << 8) +
          (static_cast<uint32_t>(k[2]) << 16) +
          (static_cast<uint32_t>(k[3]) << 24));
    b += (static_cast<uint32_t>(k[4]) + (static_cast<uint32_t>(k[5]) << 8) +
          (static_cast<uint32_t>(k[6]) << 16) +
          (static_cast<uint32_t>(k[7]) << 24));
    c += (static_cast<uint32_t>(k[8]) + (static_cast<uint32_t>(k[9]) << 8) +
          (static_cast<uint32_t>(k[10]) << 16) +
          (static_cast<uint32_t>(k[11]) << 24));
    mix32(a, b, c);
    k += 12u;
    len -= 12u;
  }

  c += length;
  switch (len) {
  case 11u:
    c += static_cast<uint32_t>(k[10]) << 24;
    [[fallthrough]];
  case 10u:
    c += static_cast<uint32_t>(k[9]) << 16;
    [[fallthrough]];
  case 9u:
    c += static_cast<uint32_t>(k[8]) << 8;
    [[fallthrough]];
  case 8u:
    b += static_cast<uint32_t>(k[7]) << 24;
    [[fallthrough]];
  case 7u:
    b += static_cast<uint32_t>(k[6]) << 16;
    [[fallthrough]];
  case 6u:
    b += static_cast<uint32_t>(k[5]) << 8;
    [[fallthrough]];
  case 5u:
    b += static_cast<uint32_t>(k[4]);
    [[fallthrough]];
  case 4u:
    a += static_cast<uint32_t>(k[3]) << 24;
    [[fallthrough]];
  case 3u:
    a += static_cast<uint32_t>(k[2]) << 16;
    [[fallthrough]];
  case 2u:
    a += static_cast<uint32_t>(k[1]) << 8;
    [[fallthrough]];
  case 1u:
    a += static_cast<uint32_t>(k[0]);
    [[fallthrough]];
  case 0u:
    break;
  }
  mix32(a, b, c);
#undef mix32
  return c;
}

// Bob Jenkins lookup8 (64-bit) hash calculation
inline uint64_t bStringHash64_calc(const uint8_t *k, uint32_t length,
                                   uint64_t seed = 0xABCDEF0011223344ULL) {
  uint64_t a = seed;
  uint64_t b = seed;
  uint64_t c = 0x9E3779B97F4A7C13ULL;
  uint32_t len = length;

#define mix64(a, b, c)                                                         \
  {                                                                            \
    a -= b;                                                                    \
    a -= c;                                                                    \
    a ^= (c >> 43);                                                            \
    b -= c;                                                                    \
    b -= a;                                                                    \
    b ^= (a << 9);                                                             \
    c -= a;                                                                    \
    c -= b;                                                                    \
    c ^= (b >> 8);                                                             \
    a -= b;                                                                    \
    a -= c;                                                                    \
    a ^= (c >> 38);                                                            \
    b -= c;                                                                    \
    b -= a;                                                                    \
    b ^= (a << 23);                                                            \
    c -= a;                                                                    \
    c -= b;                                                                    \
    c ^= (b >> 5);                                                             \
    a -= b;                                                                    \
    a -= c;                                                                    \
    a ^= (c >> 35);                                                            \
    b -= c;                                                                    \
    b -= a;                                                                    \
    b ^= (a << 49);                                                            \
    c -= a;                                                                    \
    c -= b;                                                                    \
    c ^= (b >> 11);                                                            \
    a -= b;                                                                    \
    a -= c;                                                                    \
    a ^= (c >> 12);                                                            \
    b -= c;                                                                    \
    b -= a;                                                                    \
    b ^= (a << 18);                                                            \
    c -= a;                                                                    \
    c -= b;                                                                    \
    c ^= (b >> 22);                                                            \
  }

  while (len >= 24u) {
    a += (static_cast<uint64_t>(k[0])) | (static_cast<uint64_t>(k[1]) << 8) |
         (static_cast<uint64_t>(k[2]) << 16) |
         (static_cast<uint64_t>(k[3]) << 24) |
         (static_cast<uint64_t>(k[4]) << 32) |
         (static_cast<uint64_t>(k[5]) << 40) |
         (static_cast<uint64_t>(k[6]) << 48) |
         (static_cast<uint64_t>(k[7]) << 56);
    b += (static_cast<uint64_t>(k[8])) | (static_cast<uint64_t>(k[9]) << 8) |
         (static_cast<uint64_t>(k[10]) << 16) |
         (static_cast<uint64_t>(k[11]) << 24) |
         (static_cast<uint64_t>(k[12]) << 32) |
         (static_cast<uint64_t>(k[13]) << 40) |
         (static_cast<uint64_t>(k[14]) << 48) |
         (static_cast<uint64_t>(k[15]) << 56);
    c += (static_cast<uint64_t>(k[16])) | (static_cast<uint64_t>(k[17]) << 8) |
         (static_cast<uint64_t>(k[18]) << 16) |
         (static_cast<uint64_t>(k[19]) << 24) |
         (static_cast<uint64_t>(k[20]) << 32) |
         (static_cast<uint64_t>(k[21]) << 40) |
         (static_cast<uint64_t>(k[22]) << 48) |
         (static_cast<uint64_t>(k[23]) << 56);
    mix64(a, b, c);
    k += 24u;
    len -= 24u;
  }

  c += length;
  switch (len) {
  case 23u:
    c += static_cast<uint64_t>(k[22]) << 56;
    [[fallthrough]];
  case 22u:
    c += static_cast<uint64_t>(k[21]) << 48;
    [[fallthrough]];
  case 21u:
    c += static_cast<uint64_t>(k[20]) << 40;
    [[fallthrough]];
  case 20u:
    c += static_cast<uint64_t>(k[19]) << 32;
    [[fallthrough]];
  case 19u:
    c += static_cast<uint64_t>(k[18]) << 24;
    [[fallthrough]];
  case 18u:
    c += static_cast<uint64_t>(k[17]) << 16;
    [[fallthrough]];
  case 17u:
    c += static_cast<uint64_t>(k[16]) << 8;
    [[fallthrough]];
  case 16u:
    b += static_cast<uint64_t>(k[15]) << 56;
    [[fallthrough]];
  case 15u:
    b += static_cast<uint64_t>(k[14]) << 48;
    [[fallthrough]];
  case 14u:
    b += static_cast<uint64_t>(k[13]) << 40;
    [[fallthrough]];
  case 13u:
    b += static_cast<uint64_t>(k[12]) << 32;
    [[fallthrough]];
  case 12u:
    b += static_cast<uint64_t>(k[11]) << 24;
    [[fallthrough]];
  case 11u:
    b += static_cast<uint64_t>(k[10]) << 16;
    [[fallthrough]];
  case 10u:
    b += static_cast<uint64_t>(k[9]) << 8;
    [[fallthrough]];
  case 9u:
    b += static_cast<uint64_t>(k[8]);
    [[fallthrough]];
  case 8u:
    a += static_cast<uint64_t>(k[7]) << 56;
    [[fallthrough]];
  case 7u:
    a += static_cast<uint64_t>(k[6]) << 48;
    [[fallthrough]];
  case 6u:
    a += static_cast<uint64_t>(k[5]) << 40;
    [[fallthrough]];
  case 5u:
    a += static_cast<uint64_t>(k[4]) << 32;
    [[fallthrough]];
  case 4u:
    a += static_cast<uint64_t>(k[3]) << 24;
    [[fallthrough]];
  case 3u:
    a += static_cast<uint64_t>(k[2]) << 16;
    [[fallthrough]];
  case 2u:
    a += static_cast<uint64_t>(k[1]) << 8;
    [[fallthrough]];
  case 1u:
    a += static_cast<uint64_t>(k[0]);
    [[fallthrough]];
  case 0u:
    break;
  }
  mix64(a, b, c);
#undef mix64
  return c;
}

// 0x00162B68: bStringHash (init 0xFFFFFFFFu, h = (h << 5) + h + c)
void override_sub_00162B68(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t strAddr = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  uint32_t h = 0xFFFFFFFFu;
  if (isValidGuestPtr(strAddr)) {
    const uint8_t *p =
        reinterpret_cast<const uint8_t *>(getGuestPtr(rdram, strAddr));
    const uint32_t maxLen =
        static_cast<uint32_t>(getGuestMaxRemainingBytes(strAddr));
    for (uint32_t i = 0u; i < maxLen; ++i) {
      const uint8_t c = p[i];
      if (c == 0u)
        break;
      h = (h << 5) + h + static_cast<uint32_t>(c);
    }
  }
  setReturnU32(ctx, h);
  ctx->pc = ra;
}

// 0x00162C20: bStrCpy (dst = a0, src = a1, returns dst)
void override_sub_00162C20(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t dstAddr = getRegU32(ctx, 4);
  const uint32_t srcAddr = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  if (isValidGuestPtr(dstAddr) && isValidGuestPtr(srcAddr)) {
    char *dst = reinterpret_cast<char *>(getGuestPtr(rdram, dstAddr));
    const char *src = reinterpret_cast<const char *>(getGuestPtr(rdram, srcAddr));
    const size_t maxDst = getGuestMaxRemainingBytes(dstAddr);
    const size_t maxSrc = getGuestMaxRemainingBytes(srcAddr);
    const size_t limit = (maxDst < maxSrc) ? maxDst : maxSrc;
    if (limit > 0u) {
      const size_t len = strnlen(src, limit - 1u);
      std::memcpy(dst, src, len);
      dst[len] = '\0';
    }
  }
  setReturnU32(ctx, dstAddr);
  ctx->pc = ra;
}

static void actionQueueFetchCurrentValuesImpl(uint8_t *rdram, R5900Context *ctx,
                                              PS2Runtime *runtime,
                                              uint32_t queueAddr,
                                              uint32_t devAddr) {
  auto readF32 = [&](uint32_t addr) -> float {
    uint32_t bits = readGuest32(rdram, addr);
    float f = 0.0f;
    std::memcpy(&f, &bits, sizeof(f));
    return f;
  };
  auto writeF32 = [&](uint32_t addr, float f) {
    uint32_t bits = 0u;
    std::memcpy(&bits, &f, sizeof(bits));
    writeGuest32(rdram, addr, bits);
  };

  if (!isValidGuestPtr(queueAddr + 0x274u) || !isValidGuestPtr(devAddr + 0x34u))
    return;
  const uint32_t listPtr = readGuest32(rdram, queueAddr + 0x274u);
  if (!isValidGuestPtr(listPtr + 4u))
    return;
  const uint32_t tail = readGuest32(rdram, listPtr + 4u);
  if (!isValidGuestPtr(tail))
    return;
  uint32_t node = readGuest32(rdram, tail);
  if (node == tail || !isValidGuestPtr(node))
    return;

  bool numInputsKnown = false;
  int32_t numInputs = 0;
  uint32_t devEntriesBase = 0u;

  while (node != tail && isValidGuestPtr(node)) {
    const uint32_t s1 = node + 8u;
    const int32_t inputIdx = static_cast<int32_t>(readGuest32(rdram, s1 + 0x10u));
    uint32_t entry = 0u;
    if (inputIdx >= 0) {
      if (!numInputsKnown) {
        numInputsKnown = true;
        const uint32_t vtbl = readGuest32(rdram, devAddr + 0x34u);
        if (isValidGuestPtr(vtbl + 0x34u)) {
          const int16_t adj = static_cast<int16_t>(readGuest32(rdram, vtbl + 0x30u) & 0xFFFFu);
          const uint32_t fnAddr = readGuest32(rdram, vtbl + 0x34u);
          const uint32_t savedA0 = getRegU32(ctx, 4);
          const uint32_t savedRa = getRegU32(ctx, 31);
          setRegU32(ctx, 4, static_cast<uint32_t>(static_cast<int32_t>(devAddr) + adj));
          setRegU32(ctx, 31, 0x002FFC18u);
          ctx->pc = fnAddr;
          if (runtime->dispatchGuestBranch(rdram, ctx, fnAddr, 0x002FFC10u, 0x002FFC18u,
                                           PS2Runtime::GuestBranchKind::IndirectCall, "JALR")) {
            numInputs = static_cast<int32_t>(getRegU32(ctx, 2));
          }
          setRegU32(ctx, 4, savedA0);
          setRegU32(ctx, 31, savedRa);
        }
        devEntriesBase = readGuest32(rdram, devAddr + 0x20u);
      }
      if (inputIdx < numInputs && isValidGuestPtr(devEntriesBase)) {
        entry = devEntriesBase + static_cast<uint32_t>(inputIdx) * 16u;
      }
    }

    if (entry == 0u) {
      writeGuest32(rdram, s1 + 0x14u, 0xBF800000u); // -1.0f
      writeGuest32(rdram, s1 + 0x18u, 0xBF800000u); // -1.0f
    } else {
      const uint32_t mode = readGuest32(rdram, s1 + 0x00u);
      if (mode < 5u) {
        const uint32_t valPtr = readGuest32(rdram, entry + 0x0Cu);
        if (isValidGuestPtr(valPtr)) {
          const float val = readF32(valPtr);
          if (mode == 0u) {
            const float lower = readF32(s1 + 0x04u);
            const float upper = readF32(s1 + 0x08u);
            const float range = (1.0f - upper) - lower;
            float out = 0.0f;
            if (range > 1e-6f) {
              out = (val - lower) / range;
              if (out > 1.0f) out = 1.0f;
              if (out < 0.0f) out = 0.0f;
            }
            writeF32(s1 + 0x18u, out);
          } else if (mode == 1u || mode == 2u) {
            writeF32(s1 + 0x18u, (val >= 0.5f) ? 1.0f : 0.0f);
          } else {
            const float thresh = readF32(s1 + 0x04u);
            writeF32(s1 + 0x18u, (val >= thresh) ? 1.0f : 0.0f);
          }
        }
      }
    }
    node = readGuest32(rdram, node);
  }
}

// 0x002FFBC0: ActionQueue::FetchCurrentValues
void override_sub_002FFBC0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t queueAddr = getRegU32(ctx, 4);
  const uint32_t devAddr = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  actionQueueFetchCurrentValuesImpl(rdram, ctx, runtime, queueAddr, devAddr);
  ctx->pc = ra;
}

// 0x002FFDE8: ActionQueue::IO_UpdateFromDevice
void override_sub_002FFDE8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t queueAddr = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (!isValidGuestPtr(queueAddr + 0x274u)) {
    ctx->pc = ra;
    return;
  }
  const uint32_t listPtr = readGuest32(rdram, queueAddr + 0x274u);
  const uint32_t enabled = readGuest32(rdram, queueAddr + 0x270u);
  const int32_t devIdx = static_cast<int32_t>(readGuest32(rdram, queueAddr + 0x26Cu));
  if (listPtr == 0u || enabled == 0u || devIdx < 0) {
    ctx->pc = ra;
    return;
  }

  ctx->pc = 0x00303830u;
  setRegU32(ctx, 31, 0x002FFE30u);
  if (!runtime->dispatchGuestBranch(rdram, ctx, 0x00303830u, 0x002FFE28u, 0x002FFE30u,
                                    PS2Runtime::GuestBranchKind::DirectCall, "JAL")) {
    ctx->pc = ra;
    return;
  }
  const uint32_t ioMod = getRegU32(ctx, 2);
  if (!isValidGuestPtr(ioMod + 8u + static_cast<uint32_t>(devIdx) * 4u)) {
    ctx->pc = ra;
    return;
  }
  const uint32_t devAddr = readGuest32(rdram, ioMod + 8u + static_cast<uint32_t>(devIdx) * 4u);
  if (devAddr == 0u || !isValidGuestPtr(devAddr + 0x2Cu)) {
    ctx->pc = ra;
    return;
  }

  actionQueueFetchCurrentValuesImpl(rdram, ctx, runtime, queueAddr, devAddr);

  auto readF32 = [&](uint32_t addr) -> float {
    uint32_t bits = readGuest32(rdram, addr);
    float f = 0.0f;
    std::memcpy(&f, &bits, sizeof(f));
    return f;
  };
  auto writeF32 = [&](uint32_t addr, float f) {
    uint32_t bits = 0u;
    std::memcpy(&bits, &f, sizeof(bits));
    writeGuest32(rdram, addr, bits);
  };

  if (!isValidGuestPtr(listPtr + 4u)) {
    ctx->pc = ra;
    return;
  }
  const uint32_t tail = readGuest32(rdram, listPtr + 4u);
  uint32_t node = readGuest32(rdram, tail);
  uint32_t firstNode = node;

  const uint32_t savedSp = getRegU32(ctx, 29);
  const uint32_t scratchSp = savedSp - 0x20u;

  while (node != tail && isValidGuestPtr(node)) {
    const uint32_t s0 = node + 8u;
    const float curVal = readF32(s0 + 0x18u);
    if (curVal >= 0.0f) {
      const float prevVal = readF32(s0 + 0x14u);
      float diff = curVal - prevVal;
      if (diff < 0.0f) diff = -diff;
      if (diff > 1e-6f) {
        if (readGuest32(rdram, node + 0x08u) == 0u) {
          bool suppressed = false;
          const uint32_t actionId = readGuest32(rdram, s0 + 0x0Cu);
          uint32_t p = firstNode;
          while (p != node && p != tail && isValidGuestPtr(p)) {
            if (readGuest32(rdram, p + 8u + 0x0Cu) == actionId &&
                readGuest32(rdram, p + 0x08u) == 0u &&
                curVal < readF32(p + 8u + 0x18u)) {
              suppressed = true;
              break;
            }
            p = readGuest32(rdram, p);
          }
          if (!suppressed) {
            const uint32_t mode = readGuest32(rdram, s0 + 0x00u);
            uint32_t outId = 0u;
            float outVal = 0.0f;
            if (mode == 0u) {
              outId = actionId;
              outVal = curVal;
            } else if (mode == 1u || mode == 3u) {
              if (curVal >= 0.5f && prevVal < 0.5f && prevVal >= 0.0f) {
                outId = actionId;
                outVal = curVal;
              }
            } else if (mode == 2u || mode == 4u) {
              if (curVal < 0.5f && prevVal >= 0.5f) {
                outId = actionId;
                outVal = curVal;
              }
            }
            if (outId != 0u) {
              writeGuest32(rdram, scratchSp + 0u, outId);
              writeGuest32(rdram, scratchSp + 4u, readGuest32(rdram, devAddr + 0x2Cu));
              writeF32(scratchSp + 8u, outVal);
              setRegU32(ctx, 29, scratchSp);
              setRegU32(ctx, 4, queueAddr);
              setRegU32(ctx, 5, scratchSp);
              setRegU32(ctx, 31, 0x00300048u);
              ctx->pc = 0x00300128u;
              runtime->dispatchGuestBranch(rdram, ctx, 0x00300128u, 0x00300040u, 0x00300048u,
                                           PS2Runtime::GuestBranchKind::DirectCall, "JAL");
              setRegU32(ctx, 29, savedSp);
            }
          }
        }
        writeF32(s0 + 0x14u, curVal);
      }
    }
    node = readGuest32(rdram, node);
  }

  ctx->pc = ra;
}

static inline uint32_t allocDynamicFrameMem(uint8_t *rdram, uint32_t bytes) {
  const uint32_t cur = readGuest32(rdram, 0x00544B8Cu);
  const uint32_t end = readGuest32(rdram, 0x00544B90u);
  const uint32_t next = cur + bytes;
  if (next < end) {
    writeGuest32(rdram, 0x00544B8Cu, next);
    return cur;
  }
  writeGuest32(rdram, 0x00544B9Cu, 1u);
  writeGuest32(rdram, 0x00544BA0u, readGuest32(rdram, 0x00544BA0u) + bytes);
  return 0u;
}

static inline void dmaDataListInitImpl(uint8_t *rdram, uint32_t listAddr) {
  writeGuest32(rdram, listAddr + 0x18u, 0u);
  writeGuest32(rdram, listAddr + 0x00u, 0u);
  writeGuest32(rdram, listAddr + 0x04u, listAddr);
  writeGuest32(rdram, listAddr + 0x08u, 0u);
  writeGuest32(rdram, listAddr + 0x0Cu, 0u);
  writeGuest32(rdram, listAddr + 0x10u, 0u);
  writeGuest32(rdram, listAddr + 0x14u, 0u);
}

static inline void dmaDataListAppendImpl(uint8_t *rdram, uint32_t listAddr,
                                         uint16_t type, uint16_t flags,
                                         uint16_t size, uint32_t dataPtr) {
  const uint32_t node = allocDynamicFrameMem(rdram, 16u);
  if (node == 0u)
    return;
  const uint32_t tail = readGuest32(rdram, listAddr + 4u);
  writeGuest32(rdram, tail + 0u, node);
  writeGuest32(rdram, listAddr + 4u, node);
  writeGuest32(rdram, node + 0u, 0u);
  writeGuest16(rdram, node + 4u, type);
  writeGuest16(rdram, node + 6u, flags);
  writeGuest16(rdram, node + 8u, size);
  writeGuest32(rdram, node + 12u, dataPtr);
}

// 0x001FC5E8: eDmaDataList::Init
void override_sub_001FC5E8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t listAddr = getRegU32(ctx, 4);
  if (isValidGuestPtr(listAddr + 0x18u))
    dmaDataListInitImpl(rdram, listAddr);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x001FC6A8: eDmaDataList::SetLocalWorldMatrix
void override_sub_001FC6A8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t listAddr = getRegU32(ctx, 4);
  const uint32_t matAddr = getRegU32(ctx, 5);
  if (isValidGuestPtr(listAddr + 0x10u) && readGuest32(rdram, listAddr + 0x10u) != matAddr) {
    writeGuest32(rdram, listAddr + 0x10u, matAddr);
    dmaDataListAppendImpl(rdram, listAddr, 0xCu, 0x34Du, 4u, matAddr);
  }
  ctx->pc = getRegU32(ctx, 31);
}

// 0x001FC738: eDmaDataList::SetLightMaterial
void override_sub_001FC738(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t listAddr = getRegU32(ctx, 4);
  const uint32_t matAddr = getRegU32(ctx, 5);
  if (isValidGuestPtr(listAddr + 0x08u) && readGuest32(rdram, listAddr + 0x08u) != matAddr) {
    writeGuest32(rdram, listAddr + 0x08u, matAddr);
    dmaDataListAppendImpl(rdram, listAddr, 2u, 0x35Bu, 6u, matAddr);
  }
  ctx->pc = getRegU32(ctx, 31);
}

// 0x001FC7C8: eDmaDataList::SetLightContext
void override_sub_001FC7C8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t listAddr = getRegU32(ctx, 4);
  const uint32_t lctxAddr = getRegU32(ctx, 5);
  if (isValidGuestPtr(lctxAddr) && readGuest32(rdram, lctxAddr) == 0u &&
      isValidGuestPtr(listAddr + 0x0Cu) && readGuest32(rdram, listAddr + 0x0Cu) != lctxAddr) {
    writeGuest32(rdram, listAddr + 0x0Cu, lctxAddr);
    dmaDataListAppendImpl(rdram, listAddr, 3u, 0x367u, 0x12u, lctxAddr + 0x10u);
  }
  ctx->pc = getRegU32(ctx, 31);
}

// 0x001FC890: eDmaDataList::SetBoneMatrixPack
void override_sub_001FC890(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t listAddr = getRegU32(ctx, 4);
  const uint32_t packAddr = getRegU32(ctx, 5);
  if (isValidGuestPtr(listAddr + 0x18u) && readGuest32(rdram, listAddr + 0x18u) != packAddr) {
    writeGuest32(rdram, listAddr + 0x18u, packAddr);
    dmaDataListAppendImpl(rdram, listAddr, 9u, 0u, 0u, packAddr);
  }
  ctx->pc = getRegU32(ctx, 31);
}

// 0x00215E78: eStripData::GetAABB
void override_sub_00215E78(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t stripAddr = getRegU32(ctx, 4);
  const uint32_t minOut = getRegU32(ctx, 5);
  const uint32_t maxOut = getRegU32(ctx, 6);
  if (isValidGuestPtr(stripAddr + 0x38u) && isValidGuestPtr(minOut + 0xCu) && isValidGuestPtr(maxOut + 0xCu)) {
    const uint32_t base = stripAddr + 0x20u;
    writeGuest32(rdram, minOut + 0x0u, readGuest32(rdram, base + 0x00u));
    writeGuest32(rdram, minOut + 0x4u, readGuest32(rdram, base + 0x04u));
    writeGuest32(rdram, minOut + 0x8u, readGuest32(rdram, base + 0x08u));
    writeGuest32(rdram, minOut + 0xCu, 0u);
    writeGuest32(rdram, maxOut + 0x0u, readGuest32(rdram, base + 0x0Cu));
    writeGuest32(rdram, maxOut + 0x4u, readGuest32(rdram, base + 0x10u));
    writeGuest32(rdram, maxOut + 0x8u, readGuest32(rdram, base + 0x14u));
    writeGuest32(rdram, maxOut + 0xCu, 0u);
  }
  ctx->pc = getRegU32(ctx, 31);
}

// 0x001FA728: GetTextureInfo fast-path (256-slot direct cache at 0x005521D0)
void override_sub_001FA728(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t texHash = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (texHash == 0u) {
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }
  const uint32_t slotAddr = 0x005521D0u + ((texHash & 0xFFu) << 2);
  const uint32_t entry = readGuest32(rdram, slotAddr);
  if (entry != 0u && isValidGuestPtr(entry + 0x24u) &&
      readGuest32(rdram, entry + 0x24u) == texHash) {
    setReturnU32(ctx, entry);
    ctx->pc = ra;
    return;
  }
  ctx->pc = 0x001FA728u;
  ::sub_001FA728_0x1fa728(rdram, ctx, runtime);
}

// 0x001F35D8: eModel::ApplyReplacementTextureTable
void override_sub_001F35D8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t tableAddr = getRegU32(ctx, 4);
  const uint32_t restoreBufAddr = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  if (!isValidGuestPtr(tableAddr + 0x14u)) {
    ctx->pc = ra;
    return;
  }
  const uint32_t entryPtr = readGuest32(rdram, tableAddr + 0x10u);
  const uint32_t solidPtr = readGuest32(rdram, tableAddr + 0x0Cu);
  const int32_t numEntries =
      static_cast<int32_t>(readGuest32(rdram, tableAddr + 0x14u));
  if (entryPtr == 0u || solidPtr == 0u || numEntries == 0 ||
      !isValidGuestPtr(solidPtr + 0x2Cu)) {
    ctx->pc = ra;
    return;
  }

  const int32_t numSlots =
      static_cast<int32_t>(static_cast<int8_t>(readGuest8(rdram, solidPtr + 0x19u)));
  if (numEntries > 0) {
    for (int32_t i = 0; i < numEntries; ++i) {
      const uint32_t eAddr = entryPtr + static_cast<uint32_t>(i) * 12u;
      writeGuest32(rdram, restoreBufAddr + static_cast<uint32_t>(i) * 4u, 0u);
      if (readGuest32(rdram, eAddr + 8u) == 0xFFFFFFFFu) {
        const uint32_t texHash = readGuest32(rdram, eAddr + 4u);
        uint32_t texInfo = 0u;
        bool resolved = (texHash == 0u);
        if (!resolved) {
          const uint32_t slotAddr = 0x005521D0u + ((texHash & 0xFFu) << 2);
          const uint32_t cached = readGuest32(rdram, slotAddr);
          if (cached != 0u && isValidGuestPtr(cached + 0x24u) &&
              readGuest32(rdram, cached + 0x24u) == texHash) {
            texInfo = cached;
            resolved = true;
          }
        }
        if (!resolved) {
          ctx->pc = 0x001F35D8u;
          ::sub_001F35D8_0x1f35d8(rdram, ctx, runtime);
          return;
        }
        writeGuest32(rdram, eAddr + 8u, texInfo);
      }
    }
  }

  if (numSlots > 0) {
    const uint32_t slotArray = readGuest32(rdram, solidPtr + 0x2Cu);
    if (slotArray != 0u) {
      for (int32_t s = 0; s < numSlots; ++s) {
        const uint32_t slotBase = slotArray + static_cast<uint32_t>(s) * 8u;
        const uint32_t slotHash = readGuest32(rdram, slotBase);
        for (int32_t j = 0; j < numEntries; ++j) {
          const uint32_t eAddr = entryPtr + static_cast<uint32_t>(j) * 12u;
          if (readGuest32(rdram, eAddr + 4u) == 0u)
            continue;
          if (readGuest32(rdram, eAddr) != slotHash)
            continue;
          const uint32_t oldTex = readGuest32(rdram, slotBase + 4u);
          const uint32_t newTex = readGuest32(rdram, eAddr + 8u);
          writeGuest32(rdram, slotBase + 4u, newTex);
          writeGuest32(rdram, eAddr + 8u, oldTex);
          writeGuest32(rdram, restoreBufAddr + static_cast<uint32_t>(j) * 4u,
                       slotBase + 4u);
          break;
        }
      }
    }
  }
  ctx->pc = ra;
}

// 0x001F3570: eModel::RestoreReplacementTextureTable
void override_sub_001F3570(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t tableAddr = getRegU32(ctx, 4);
  const uint32_t restoreBufAddr = getRegU32(ctx, 5);
  const uint32_t ra = getRegU32(ctx, 31);
  if (!isValidGuestPtr(tableAddr + 0x14u)) {
    ctx->pc = ra;
    return;
  }
  const uint32_t entryPtr = readGuest32(rdram, tableAddr + 0x10u);
  const uint32_t solidPtr = readGuest32(rdram, tableAddr + 0x0Cu);
  const int32_t numEntries =
      static_cast<int32_t>(readGuest32(rdram, tableAddr + 0x14u));
  if (entryPtr != 0u && solidPtr != 0u && numEntries > 0) {
    for (int32_t i = 0; i < numEntries; ++i) {
      const uint32_t slotPtr =
          readGuest32(rdram, restoreBufAddr + static_cast<uint32_t>(i) * 4u);
      if (slotPtr != 0u) {
        const uint32_t eAddr = entryPtr + static_cast<uint32_t>(i) * 12u;
        const uint32_t curSlotVal = readGuest32(rdram, slotPtr);
        const uint32_t savedVal = readGuest32(rdram, eAddr + 8u);
        writeGuest32(rdram, slotPtr, savedVal);
        writeGuest32(rdram, eAddr + 8u, curSlotVal);
      }
    }
  }
  ctx->pc = ra;
}

// 0x0015DF60: bMemCpy(dst, src, size)
void override_sub_0015DF60(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t dstAddr = getRegU32(ctx, 4);
  const uint32_t srcAddr = getRegU32(ctx, 5);
  const int32_t size = static_cast<int32_t>(getRegU32(ctx, 6));
  const uint32_t ra = getRegU32(ctx, 31);
  if (size <= 0) {
    ctx->pc = ra;
    return;
  }
  const uint32_t uSize = static_cast<uint32_t>(size);
  if (isValidGuestPtr(dstAddr) && isValidGuestPtr(srcAddr) &&
      getGuestMaxRemainingBytes(dstAddr) >= uSize &&
      getGuestMaxRemainingBytes(srcAddr) >= uSize) {
    void *dst = getGuestPtr(rdram, dstAddr);
    const void *src = getGuestPtr(rdram, srcAddr);
    std::memmove(dst, src, uSize);
    ctx->pc = ra;
    return;
  }
  ctx->pc = 0x0015DF60u;
  ::sub_0015DF60_0x15df60(rdram, ctx, runtime);
}

// 0x0015E070: bMemSet(dst, val, size)
void override_sub_0015E070(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t dstAddr = getRegU32(ctx, 4);
  const int val = static_cast<int>(getRegU32(ctx, 5) & 0xFFu);
  const int32_t size = static_cast<int32_t>(getRegU32(ctx, 6));
  const uint32_t ra = getRegU32(ctx, 31);
  if (size <= 0) {
    ctx->pc = ra;
    return;
  }
  const uint32_t uSize = static_cast<uint32_t>(size);
  if (isValidGuestPtr(dstAddr) && getGuestMaxRemainingBytes(dstAddr) >= uSize) {
    std::memset(getGuestPtr(rdram, dstAddr), val, uSize);
    ctx->pc = ra;
    return;
  }
  ctx->pc = 0x0015E070u;
  ::sub_0015E070_0x15e070(rdram, ctx, runtime);
}

// 0x002A98B0: bMemZero(dst, size)
void override_sub_002A98B0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  SET_GPR_U64(ctx, 6, getRegU32(ctx, 5));
  SET_GPR_U64(ctx, 5, 0u);
  override_sub_0015E070(rdram, ctx, runtime);
}

// 0x001F30B8: Replacement texture table registration (182-slot table at 0x00551B28)
void override_sub_001F30B8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t key = getRegU32(ctx, 4);
  const uint16_t tag = static_cast<uint16_t>(getRegU32(ctx, 5));
  const uint32_t ra = getRegU32(ctx, 31);
  uint32_t firstFree = 0u;
  for (uint32_t i = 0u; i < 182u; ++i) {
    const uint32_t slotAddr = 0x00551B28u + i * 8u;
    const uint32_t val = readGuest32(rdram, slotAddr);
    if (firstFree == 0u && val == 0u) {
      firstFree = slotAddr;
      continue;
    }
    if (val == key) {
      uint16_t refCount = 0u;
      std::memcpy(&refCount, getGuestPtr(rdram, slotAddr + 6u), sizeof(refCount));
      ++refCount;
      std::memcpy(getGuestPtr(rdram, slotAddr + 6u), &refCount, sizeof(refCount));
      ctx->pc = ra;
      return;
    }
  }
  if (firstFree != 0u) {
    const uint16_t one = 1u;
    std::memcpy(getGuestPtr(rdram, firstFree + 6u), &one, sizeof(one));
    writeGuest32(rdram, firstFree, key);
    writeGuest32(rdram, 0x00544D18u, readGuest32(rdram, 0x00544D18u) + 1u);
    std::memcpy(getGuestPtr(rdram, firstFree + 4u), &tag, sizeof(tag));
  }
  ctx->pc = ra;
}

// 0x001F3490: eModel::AttachReplacementTextureTable (routes tail-jump to override_sub_001F30B8)
void override_sub_001F3490(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  const uint32_t modelAddr = getRegU32(ctx, 4);
  const uint32_t newTable = getRegU32(ctx, 5);
  const uint32_t count = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t oldEntry = readGuest32(rdram, modelAddr + 0x10u);
  if (oldEntry != 0u) {
    const uint32_t sp = getRegU32(ctx, 29) - 0x40u;
    SET_GPR_S32(ctx, 29, static_cast<int32_t>(sp));
    WRITE64(sp + 0x00u, GPR_U64(ctx, 16));
    WRITE64(sp + 0x10u, GPR_U64(ctx, 17));
    WRITE64(sp + 0x20u, GPR_U64(ctx, 18));
    WRITE64(sp + 0x30u, GPR_U64(ctx, 31));
    SET_GPR_U64(ctx, 16, modelAddr);
    SET_GPR_U64(ctx, 17, count);
    SET_GPR_U64(ctx, 18, newTable);
    SET_GPR_U32(ctx, 4, oldEntry);
    SET_GPR_U32(ctx, 31, 0x001F34C0u);
    ctx->pc = 0x001F3138u;
    if (!runtime->dispatchGuestBranch(rdram, ctx, 0x001F3138u, 0x001F34B8u,
                                      0x001F34C0u,
                                      PS2Runtime::GuestBranchKind::DirectCall,
                                      "JAL")) {
      return;
    }
    SET_GPR_U64(ctx, 16, READ64(sp + 0x00u));
    SET_GPR_U64(ctx, 17, READ64(sp + 0x10u));
    SET_GPR_U64(ctx, 18, READ64(sp + 0x20u));
    SET_GPR_S32(ctx, 29, static_cast<int32_t>(sp + 0x40u));
  }
  writeGuest32(rdram, modelAddr + 0x14u, count);
  writeGuest32(rdram, modelAddr + 0x10u, newTable);
  SET_GPR_U32(ctx, 4, newTable);
  SET_GPR_U32(ctx, 5, count);
  SET_GPR_U32(ctx, 31, ra);
  override_sub_001F30B8(rdram, ctx, runtime);
}

// 0x002A6358 / 0x00154FA8: bStringHash (32-bit string hash)
void override_bStringHash(uint8_t *rdram, R5900Context *ctx,
                          PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t strAddr = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (!isValidGuestPtr(strAddr)) {
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }

  const char *str =
      reinterpret_cast<const char *>(getGuestPtr(rdram, strAddr));
  if (*str == '\0') {
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }

  const uint32_t maxLen = static_cast<uint32_t>(getGuestMaxRemainingBytes(strAddr));
  const uint32_t len = static_cast<uint32_t>(::strnlen(str, maxLen));
  const uint32_t hash = bStringHash32_calc(
      reinterpret_cast<const uint8_t *>(str), len, 0xABCDEF00u);
  setReturnU32(ctx, hash);
  ctx->pc = ra;
}

// 0x002A60D0 / 0x00154D20: bStringHash32_raw(buffer, length, seed)
void override_bStringHash32_raw(uint8_t *rdram, R5900Context *ctx,
                                PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t bufAddr = getRegU32(ctx, 4);
  const uint32_t len = getRegU32(ctx, 5);
  const uint32_t seed = getRegU32(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);

  const uint8_t *buf = resolveConstGuestRange(rdram, bufAddr, len);
  if (!buf) {
    setReturnU32(ctx, 0u);
    ctx->pc = ra;
    return;
  }

  const uint32_t hash = bStringHash32_calc(buf, len, seed);
  setReturnU32(ctx, hash);
  ctx->pc = ra;
}

// 0x00155478: bStringHash64(str)
void override_bStringHash64(uint8_t *rdram, R5900Context *ctx,
                            PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t strAddr = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (!isValidGuestPtr(strAddr)) {
    SET_GPR_U64(ctx, 2, 0u);
    ctx->pc = ra;
    return;
  }

  const char *str =
      reinterpret_cast<const char *>(getGuestPtr(rdram, strAddr));
  if (*str == '\0') {
    SET_GPR_U64(ctx, 2, 0u);
    ctx->pc = ra;
    return;
  }

  const uint32_t maxLen = static_cast<uint32_t>(getGuestMaxRemainingBytes(strAddr));
  const uint32_t len = static_cast<uint32_t>(::strnlen(str, maxLen));
  const uint64_t hash = bStringHash64_calc(
      reinterpret_cast<const uint8_t *>(str), len, 0xABCDEF0011223344ULL);
  SET_GPR_U64(ctx, 2, hash);
  ctx->pc = ra;
}

// 0x00155000: bStringHash64_raw(buffer, length, seed)
void override_bStringHash64_raw(uint8_t *rdram, R5900Context *ctx,
                                PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t bufAddr = getRegU32(ctx, 4);
  const uint32_t len = getRegU32(ctx, 5);
  const uint64_t seed = GPR_U64(ctx, 6);
  const uint32_t ra = getRegU32(ctx, 31);

  const uint8_t *buf = resolveConstGuestRange(rdram, bufAddr, len);
  if (!buf) {
    SET_GPR_U64(ctx, 2, 0u);
    ctx->pc = ra;
    return;
  }

  const uint64_t hash = bStringHash64_calc(buf, len, seed);
  SET_GPR_U64(ctx, 2, hash);
  ctx->pc = ra;
}

// 0x00161578: MemoryPool::GetTotalFreeMemory
// Calculates total free memory bytes across free block list.
void override_sub_00161578(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t sp = getRegU32(ctx, 29);
  uint32_t ra = getRegU32(ctx, 31);
  uint32_t pool = getRegU32(ctx, 4);

  if (ctx->pc != 0x00161578u && isValidGuestPtr(sp + 48u)) {
    const uint64_t saved_s0 = readGuest64(rdram, sp + 0u);
    const uint64_t saved_s1 = readGuest64(rdram, sp + 16u);
    const uint64_t saved_s2 = readGuest64(rdram, sp + 32u);
    const uint64_t saved_ra = readGuest64(rdram, sp + 48u);
    SET_GPR_U64(ctx, 16, saved_s0);
    SET_GPR_U64(ctx, 17, saved_s1);
    SET_GPR_U64(ctx, 18, saved_s2);
    SET_GPR_U64(ctx, 31, saved_ra);
    SET_GPR_U32(ctx, 29, sp + 0x40u);
    ra = static_cast<uint32_t>(saved_ra);
    pool = static_cast<uint32_t>(saved_s0);
  }

  uint32_t totalFree = 0;
  if (isValidGuestPtr(pool)) {
    const uint32_t sentinel = pool + 4u;
    uint32_t node = readGuest32(rdram, sentinel);
    uint32_t count = 0;
    while (node != sentinel && isValidGuestPtr(node) && count++ < 1000u) {
      totalFree += readGuest32(rdram, node + 8u);
      node = readGuest32(rdram, node);
    }
  }
  if (totalFree == 0u && s_guestHeapCur < s_guestHeapEnd) {
    totalFree = s_guestHeapEnd - s_guestHeapCur;
  }

  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_00161578 (GetTotalFreeMemory, "
                "pool=0x%08X) -> %u bytes (ra=0x%08X)\n",
                pool, totalFree, ra);
    std::fflush(stdout);
  }

  setReturnU32(ctx, totalFree);
  ctx->pc = ra;
}

// 0x001615F0: MemoryPool::GetLargestFreeBlock
// Walks circular free list to find the largest chunk. Prevents infinite hang on
// uninitialized lists.
void override_sub_001615F0(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t sp = getRegU32(ctx, 29);
  uint32_t ra = getRegU32(ctx, 31);
  uint32_t pool = getRegU32(ctx, 4);

  if (ctx->pc != 0x001615F0u && isValidGuestPtr(sp + 48u)) {
    const uint64_t saved_s0 = readGuest64(rdram, sp + 0u);
    const uint64_t saved_s1 = readGuest64(rdram, sp + 16u);
    const uint64_t saved_s2 = readGuest64(rdram, sp + 32u);
    const uint64_t saved_ra = readGuest64(rdram, sp + 48u);
    SET_GPR_U64(ctx, 16, saved_s0);
    SET_GPR_U64(ctx, 17, saved_s1);
    SET_GPR_U64(ctx, 18, saved_s2);
    SET_GPR_U64(ctx, 31, saved_ra);
    SET_GPR_U32(ctx, 29, sp + 0x40u);
    ra = static_cast<uint32_t>(saved_ra);
    pool = static_cast<uint32_t>(saved_s0);
  }

  uint32_t maxBlock = 0;
  if (isValidGuestPtr(pool)) {
    const uint32_t sentinel = pool + 4u;
    uint32_t node = readGuest32(rdram, sentinel);
    uint32_t count = 0;
    while (node != sentinel && isValidGuestPtr(node) && count++ < 1000u) {
      const uint32_t size = readGuest32(rdram, node + 8u);
      if (size > maxBlock) {
        maxBlock = size;
      }
      node = readGuest32(rdram, node);
    }
  }
  if (maxBlock == 0u && s_guestHeapCur < s_guestHeapEnd) {
    maxBlock = s_guestHeapEnd - s_guestHeapCur;
  }

  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_001615F0 (GetLargestFreeBlock, "
                "pool=0x%08X) -> %u bytes (ra=0x%08X)\n",
                pool, maxBlock, ra);
    std::fflush(stdout);
  }

  setReturnU32(ctx, maxBlock);
  ctx->pc = ra;
}

// 0x00161668 / 0x00162820: MemoryPool verify/dump routines
void override_sub_00161668(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t pool = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_00161668 bypassed for pool=0x%08X "
                "(pc=0x%08X, ra=0x%08X)\n",
                pool, ctx->pc, ra);
    std::fflush(stdout);
  }
  setReturnU32(ctx, 1u);
  ctx->pc = ra;
}

void override_sub_00162820(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  setReturnU32(ctx, 1u);
  ctx->pc = getRegU32(ctx, 31);
}

// 0x00162938: MemoryPool::DumpPoolById
void override_sub_00162938(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)rdram;
  (void)runtime;
  const uint32_t ra = getRegU32(ctx, 31);
  if (std::getenv("NFSMW_DIAG")) {
    std::printf(
        "[nfsmw-override] sub_00162938 (DumpPoolById) bypassed (ra=0x%08X)\n",
        ra);
    std::fflush(stdout);
  }
  setReturnU32(ctx, 1u);
  ctx->pc = ra;
}

// 0x001626FC: MemoryPool::GetPoolFreeMemory
// Retrieves pool from 0x0053C698[poolIdx & 0xF] and returns total free memory.
void override_sub_001626FC(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t poolIdx = getRegU32(ctx, 5) & 0x0Fu;
  const uint32_t ra = getRegU32(ctx, 31);
  const uint32_t poolTableAddr = 0x0053C698u;
  const uint32_t pool = readGuest32(rdram, poolTableAddr + poolIdx * 4u);

  uint32_t totalFree = 0;
  if (isValidGuestPtr(pool)) {
    const uint32_t sentinel = pool + 4u;
    uint32_t node = readGuest32(rdram, sentinel);
    uint32_t count = 0;
    while (node != sentinel && isValidGuestPtr(node) && count++ < 1000u) {
      totalFree += readGuest32(rdram, node + 8u);
      node = readGuest32(rdram, node);
    }
  }
  if (totalFree == 0u && s_guestHeapCur < s_guestHeapEnd) {
    totalFree = s_guestHeapEnd - s_guestHeapCur;
  }

  if (std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] sub_001626FC (GetPoolFreeMemory, poolIdx=%u, "
                "pool=0x%08X) -> %u bytes (ra=0x%08X)\n",
                poolIdx, pool, totalFree, ra);
    std::fflush(stdout);
  }

  setReturnU32(ctx, totalFree);
  ctx->pc = ra;
}

// 0x001626F8: Entry prelude for sub_001626FC (copies $a0 into $a1, then runs
// GetPoolFreeMemory)
void override_sub_001626F8(uint8_t *rdram, R5900Context *ctx,
                           PS2Runtime *runtime) {
  SET_GPR_U64(ctx, 5, GPR_U64(ctx, 4)); // $a1 = $a0
  override_sub_001626FC(rdram, ctx, runtime);
}

// EA debug printf (sub_0015E390 / sub_0015E394)
void override_printf(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {
  (void)runtime;
  const uint32_t fmtAddr = getRegU32(ctx, 4);
  const uint32_t ra = getRegU32(ctx, 31);
  if (!isValidGuestPtr(fmtAddr)) {
    setReturnU32(ctx, 0);
    ctx->pc = ra;
    return;
  }

  const uint8_t *rawFmt = getGuestPtr(rdram, fmtAddr);
  size_t fmtLen = 0;
  bool validFmt = false;
  while (fmtLen < 1024) {
    uint8_t c = rawFmt[fmtLen];
    if (c == '\0') {
      validFmt = true;
      break;
    }
    if (c != '\t' && c != '\r' && c != '\n' && (c < 32 || c > 126)) {
      validFmt = false;
      break;
    }
    fmtLen++;
  }
  if (!validFmt || fmtLen == 0) {
    setReturnU32(ctx, 0);
    ctx->pc = ra;
    return;
  }

  const char *fmt = reinterpret_cast<const char *>(rawFmt);

  const uint32_t regs[] = {
      getRegU32(ctx, 5),  // $a1
      getRegU32(ctx, 6),  // $a2
      getRegU32(ctx, 7),  // $a3
      getRegU32(ctx, 8),  // $t0
      getRegU32(ctx, 9),  // $t1
      getRegU32(ctx, 10), // $t2
      getRegU32(ctx, 11)  // $t3
  };
  const uint32_t sp = getRegU32(ctx, 29);
  int argIdx = 0;
  auto getNextArg = [&]() -> uint32_t {
    if (argIdx < 7) {
      return regs[argIdx++];
    }
    uint32_t stackOffset = 16u + static_cast<uint32_t>((argIdx++ - 7) * 4);
    if (isValidGuestPtr(sp + stackOffset)) {
      return readGuest32(rdram, sp + stackOffset);
    }
    return 0;
  };

  char buffer[2048];
  size_t bPos = 0;
  for (size_t i = 0; fmt[i] != '\0' && bPos + 64 < sizeof(buffer);) {
    if (fmt[i] == '%') {
      size_t start = i++;
      while (fmt[i] != '\0' &&
             (fmt[i] == '-' || fmt[i] == '+' || fmt[i] == ' ' ||
              fmt[i] == '#' || fmt[i] == '0' || fmt[i] == '.' ||
              (fmt[i] >= '0' && fmt[i] <= '9') || fmt[i] == 'h' ||
              fmt[i] == 'l' || fmt[i] == 'z')) {
        i++;
      }
      char conv = fmt[i];
      if (conv != '\0') {
        i++;
      }

      char spec[32];
      size_t specLen = i - start;
      if (specLen >= sizeof(spec))
        specLen = sizeof(spec) - 1;
      std::memcpy(spec, fmt + start, specLen);
      spec[specLen] = '\0';

      if (conv == '%') {
        buffer[bPos++] = '%';
      } else if (conv == 's') {
        uint32_t sAddr = getNextArg();
        const char *sPtr = "(null)";
        char safeStr[128];
        if (isValidGuestPtr(sAddr)) {
          const uint8_t *raw = getGuestPtr(rdram, sAddr);
          size_t len = 0;
          bool printable = true;
          while (len < sizeof(safeStr) - 1 && raw[len] != '\0') {
            uint8_t c = raw[len];
            if (c != '\t' && c != '\r' && c != '\n' && (c < 32 || c > 126)) {
              printable = false;
              break;
            }
            safeStr[len++] = static_cast<char>(c);
          }
          safeStr[len] = '\0';
          if (printable && len > 0) {
            sPtr = safeStr;
          } else if (!printable) {
            sPtr = "(binary)";
          } else {
            sPtr = "";
          }
        }
        bPos += std::snprintf(buffer + bPos, sizeof(buffer) - bPos, spec, sPtr);
      } else if (conv == 'd' || conv == 'i') {
        int32_t val = static_cast<int32_t>(getNextArg());
        bPos += std::snprintf(buffer + bPos, sizeof(buffer) - bPos, spec, val);
      } else if (conv == 'u' || conv == 'x' || conv == 'X' || conv == 'o' ||
                 conv == 'p') {
        uint32_t val = getNextArg();
        bPos += std::snprintf(buffer + bPos, sizeof(buffer) - bPos, spec, val);
      } else if (conv == 'c') {
        int val = static_cast<int>(getNextArg());
        bPos += std::snprintf(buffer + bPos, sizeof(buffer) - bPos, spec, val);
      } else if (conv == 'f' || conv == 'g' || conv == 'e') {
        uint32_t rawVal = getNextArg();
        float fVal;
        std::memcpy(&fVal, &rawVal, sizeof(fVal));
        bPos += std::snprintf(buffer + bPos, sizeof(buffer) - bPos, spec,
                              static_cast<double>(fVal));
      } else {
        buffer[bPos++] = '%';
      }
    } else {
      buffer[bPos++] = fmt[i++];
    }
  }
  buffer[bPos] = '\0';

  static uint32_t s_logCount = 0;
  if (++s_logCount <= 1000 || std::getenv("NFSMW_DIAG")) {
    std::printf("[nfs-log] (ra=0x%08X sp=0x%08X) %s", ra, sp, buffer);
    if (bPos > 0 && buffer[bPos - 1] != '\n') {
      std::printf("\n");
    }
    std::fflush(stdout);
  } else if (s_logCount == 1001) {
    std::printf("[nfs-log] (Further verbose engine logs throttled. Use "
                "NFSMW_DIAG=1 for all)\n");
    std::fflush(stdout);
  }

  setReturnU32(ctx, static_cast<uint32_t>(bPos));
  ctx->pc = ra;
}

#ifdef _WIN32
static LONG WINAPI CrashExceptionHandler(PEXCEPTION_POINTERS ep) {
  if (ep && ep->ExceptionRecord) {
    // Ignore normal C++ exceptions used by EeScheduler fibers (0xE06D7363)
    if (ep->ExceptionRecord->ExceptionCode == 0xE06D7363) {
      return EXCEPTION_CONTINUE_SEARCH;
    }

    std::printf("\n=======================================================\n");
    std::printf("[CRASH-HANDLER] Exception Code: 0x%08X\n",
                (unsigned int)ep->ExceptionRecord->ExceptionCode);
    std::printf("[CRASH-HANDLER] Exception Address: %p\n",
                ep->ExceptionRecord->ExceptionAddress);

    HMODULE hMod = NULL;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)ep->ExceptionRecord->ExceptionAddress,
                           &hMod) &&
        hMod) {
      char modPath[MAX_PATH] = {0};
      GetModuleFileNameA(hMod, modPath, sizeof(modPath));
      uintptr_t offset =
          (uintptr_t)ep->ExceptionRecord->ExceptionAddress - (uintptr_t)hMod;
      std::printf("[CRASH-HANDLER] Module: %s (+0x%zX)\n", modPath, offset);
    }

    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION &&
        ep->ExceptionRecord->NumberParameters >= 2) {
      const char *op = ep->ExceptionRecord->ExceptionInformation[0] == 0
                           ? "Reading"
                           : (ep->ExceptionRecord->ExceptionInformation[0] == 1
                                  ? "Writing"
                                  : "Executing");
      std::printf("[CRASH-HANDLER] Access Violation: %s address %p\n", op,
                  (void *)ep->ExceptionRecord->ExceptionInformation[1]);
    }

    if (s_lastContext) {
      std::printf(
          "[CRASH-HANDLER] Last Guest PC: 0x%08X, RA: 0x%08X, SP: 0x%08X\n",
          s_lastContext->pc, getRegU32(s_lastContext, 31),
          getRegU32(s_lastContext, 29));
    }
    void *bt[64] = {};
    USHORT btCount = RtlCaptureStackBackTrace(0, 64, bt, nullptr);
    HMODULE selfMod = GetModuleHandleA(nullptr);
    std::printf("[CRASH-HANDLER] Backtrace (%u frames, tid=%lu):\n",
                (unsigned)btCount, (unsigned long)GetCurrentThreadId());
    for (USHORT bi = 0; bi < btCount; ++bi) {
      uintptr_t addr = (uintptr_t)bt[bi];
      uintptr_t off = selfMod ? (addr - (uintptr_t)selfMod) : addr;
      std::printf("  #%u: %p (+0x%zX)\n", (unsigned)bi, bt[bi], off);
    }
    std::printf("=======================================================\n");
    std::fflush(stdout);
  }
  return EXCEPTION_CONTINUE_SEARCH;
}
#endif

void applyNfsOverrides(PS2Runtime &runtime) {
#ifdef _WIN32
  if (std::getenv("NFSMW_VU1_JIT") == nullptr) {
    _putenv_s("NFSMW_VU1_JIT", "1");
  }
  if (std::getenv("NFSMW_VU1_GIF_BATCH") == nullptr) {
    _putenv_s("NFSMW_VU1_GIF_BATCH", "1");
  }
  if (std::getenv("NFSMW_GS_PIPELINED_READBACK") == nullptr) {
    _putenv_s("NFSMW_GS_PIPELINED_READBACK", "1");
  }
  if (std::getenv("NFSMW_GS_ASYNC") == nullptr) {
    _putenv_s("NFSMW_GS_ASYNC", "1");
  }
  if (std::getenv("NFSMW_ASYNC_GS_GIF") == nullptr) {
    _putenv_s("NFSMW_ASYNC_GS_GIF", "0");
  }
#endif
  runtime.setMissingFunctionPolicy(
      PS2Runtime::MissingFunctionPolicy::SkipCallDebug);
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  std::setvbuf(stderr, nullptr, _IONBF, 0);

#ifdef _WIN32
  AddVectoredExceptionHandler(1, CrashExceptionHandler);
#endif

  std::printf("[nfsmw-override] Registering overrides for %s (%s)...\n",
              GAME_TITLE, GAME_SERIAL);

  // Native printf / DebugPrintf overrides
  runtime.registerFunction(0x0015E390u, override_printf);
  runtime.registerFunction(0x0015E394u, override_printf);
  runtime.registerFunction(0x00496BB8u, override_printf);

  runtime.setMissingFunctionPolicy(
      PS2Runtime::MissingFunctionPolicy::SkipCallDebug);
  if (const char *diag = std::getenv("NFSMW_DIAG")) {
    std::printf("[nfsmw-override] Diagnostics mode enabled (NFSMW_DIAG=%s)\n",
                diag);
  }

  // Install kernel syscall setup override
  runtime.registerFunction(0x0049A380u, override_sub_0049A380);

  // Install missing internal entry points for global constructor table
  runtime.registerFunction(0x003CF0E8u, override_sub_003CF0E8);
  runtime.registerFunction(0x003E0FB0u, override_sub_003E0FB0);
  runtime.registerFunction(0x004BE960u, override_sub_004BE960);
  runtime.registerFunction(0x004BE978u, override_sub_004BE978);

  // All 21 missing / leaf / prelude global constructors (from table 0x005ABD88)
  runtime.registerFunction(0x0038FF38u, override_ctor_0x0038FF38);
  runtime.registerFunction(0x0038F818u, override_ctor_0x0038F818);
  runtime.registerFunction(0x0037CEF0u, override_ctor_0x0037CEF0);
  runtime.registerFunction(0x00328738u, override_ctor_0x00328738);
  runtime.registerFunction(0x00328708u, override_ctor_0x00328708);
  runtime.registerFunction(0x00327348u, override_ctor_0x00327348);
  runtime.registerFunction(0x00309C20u, override_ctor_0x00309C20);
  runtime.registerFunction(0x002E7550u, override_ctor_0x002E7550);
  runtime.registerFunction(0x002A9D68u, override_ctor_0x002A9D68);
  runtime.registerFunction(0x002A0E50u, override_ctor_0x002A0E50);
  runtime.registerFunction(0x0028B3F8u, override_ctor_0x0028B3F8);
  runtime.registerFunction(0x0024E0E0u, override_ctor_0x0024E0E0);
  runtime.registerFunction(0x001ED8B8u, override_ctor_0x001ED8B8);
  runtime.registerFunction(0x001C2080u, override_ctor_0x001C2080);
  runtime.registerFunction(0x00188E98u, override_ctor_0x00188E98);
  runtime.registerFunction(0x00182D48u, override_ctor_0x00182D48);
  runtime.registerFunction(0x0017F828u, override_ctor_0x0017F828);
  runtime.registerFunction(0x00158600u, override_ctor_0x00158600);
  runtime.registerFunction(0x0014F320u, override_ctor_0x0014F320);

  // Leaf virtual method and helper overrides (from tail of sub_0013BE90)
  runtime.registerFunction(0x0013E8A0u, override_sub_0013E8A0);
  runtime.registerFunction(0x0013E8A8u, override_sub_0013E8A8);
  runtime.registerFunction(0x0013E8B0u, override_sub_0013E8B0);
  runtime.registerFunction(0x0013E8B8u, override_sub_0013E8B8);

  // Container inline growth & noop helper overrides (ELF-wide auto-generated
  // tables)
  for (uint32_t addr : s_allContainerGrows) {
    runtime.registerFunction(addr, override_container_grow);
  }
  for (uint32_t addr : s_allReferencedNoops) {
    runtime.registerFunction(addr, override_container_noop);
  }

  // Hardware CDVD overrides (prevents hang in sceCdInit / sceSifBindRpc retry
  // loop)
  runtime.registerFunction(0x00495930u, override_sceSifStopDma);
  runtime.registerFunction(0x0049B8E0u, override_sub_0049B8E0);
  runtime.registerFunction(0x0049B988u, override_sub_0049B988);
  runtime.registerFunction(0x0049A0D0u, override_sub_0049A0D0);
  runtime.registerFunction(0x0049A120u,
                           override_sub_0049A120); // sceSifSendCmd wrapper
  runtime.registerFunction(0x0049A990u,
                           override_sub_0049A990); // Kernel MMIO write (eret)
  runtime.registerFunction(0x0049AA00u,
                           override_sub_0049AA00); // T2_COUNT write
  runtime.registerFunction(0x0049AA10u, override_sub_0049AA10); // T2_MODE write
  runtime.registerFunction(0x0049AA20u, override_sub_0049AA20); // T2_COMP write

  // SIF RPC subsystem overrides (IOP not running, must stub all RPC calls)
  runtime.registerFunction(0x00490960u,
                           override_sub_00490960); // sceSifSetCmdBuffer
  runtime.registerFunction(0x00490890u,
                           override_sub_00490890); // sceSifSetCmdBuffer variant
  runtime.registerFunction(0x00490510u,
                           override_sub_00490510); // sceSifRegisterCmd
  runtime.registerFunction(0x004A4398u, override_sceCdInit);
  runtime.registerFunction(0x004A4678u, override_sceCdDiskReady);
  runtime.registerFunction(0x004A4D90u, override_sceCdSuccess); // sceCdStandby
  runtime.registerFunction(0x004A4F70u, override_sceCdSuccess); // sceCdStop
  runtime.registerFunction(0x004A5008u, override_sceCdSuccess); // sceCdPause
  runtime.registerFunction(0x004A50A0u, override_sceCdGetDiskType);
  runtime.registerFunction(0x004A5158u, override_sceCdStatus);
  runtime.registerFunction(0x004A5210u, override_sceCdGetError);
  runtime.registerFunction(0x004A52E0u, override_sceCdSuccess); // sceCdBreak
  runtime.registerFunction(0x004A4118u, override_sceCdSync);    // sceCdSync
  runtime.registerFunction(0x004A41B8u, override_sceCdSync);    // sceCdSyncS
  runtime.registerFunction(0x004A4870u, override_sceCdRead);
  runtime.registerFunction(0x004A4A78u, override_sceCdReadChain);
  runtime.registerFunction(0x004A5344u, override_sceCdSearchFile);

  // libfile SIF RPC overrides -> PS2Vfs / stdio
  runtime.registerFunction(0x004986D8u, override_sceOpen);
  runtime.registerFunction(0x00498960u, override_sceClose);
  runtime.registerFunction(0x00498AE0u, override_sceLseek);
  runtime.registerFunction(0x00498D18u, override_sceRead);
  runtime.registerFunction(0x00498F78u, override_sceWrite);

  // libpad joypad overrides (replaces fake sceCd registrations)
  runtime.registerFunction(0x004A5720u, override_padGetInfo);
  runtime.registerFunction(0x004A5808u, override_padGetState);
  runtime.registerFunction(0x004A5A20u, override_padRead);

  // Native memory routines
  runtime.registerFunction(0x00491600u, override_memset);
  runtime.registerFunction(0x00491604u, override_memset);
  runtime.registerFunction(0x004A6674u,
                           override_memset); // Sony SDK memset variant
  runtime.registerFunction(0x00299250u,
                           override_memset); // Tail-call wrapper to 0x4a6674
  runtime.registerFunction(0x004915E0u, override_bzero);
  runtime.registerFunction(0x004912B0u, override_memcpy);
  runtime.registerFunction(0x004A6578u,
                           override_memcpy); // Sony SDK bcopy/memcpy variant
  runtime.registerFunction(0x004A6808u, override_strcat);
  runtime.registerFunction(0x004A6C24u, override_strcpy);
  runtime.registerFunction(0x004A6AD8u, override_strcmp); // strcmp (was mistakenly override_strncpy!)
  // 0x004A73C8 runs natively (Sony newlib fflush(FILE*), NOT strlen!)
  runtime.registerFunction(0x004A6D3Cu, override_strlen);
  runtime.registerFunction(0x004A6938u, override_strchr);

  // Memory pool statistics and queries
  runtime.registerFunction(0x00161578u, override_sub_00161578);
  runtime.registerFunction(0x001615F0u, override_sub_001615F0);
  runtime.registerFunction(0x001626F8u, override_sub_001626F8);
  runtime.registerFunction(0x001626FCu, override_sub_001626FC);
  runtime.registerFunction(0x00162770u, override_sub_00162770);

  // MemoryPool allocators and free overrides
  runtime.registerFunction(0x00162258u, override_sub_00162258);
  runtime.registerFunction(0x00162230u, override_sub_00162230);
  runtime.registerFunction(0x00162500u, override_sub_00162500);
  runtime.registerFunction(0x00163808u,
                           override_sub_00163808); // SymbolTable::Add
  runtime.registerFunction(0x002A3C70u, override_sub_002A3C70);
  runtime.registerFunction(0x00327D50u, override_sub_00327D50);
  runtime.registerFunction(0x004902D0u, override_sub_004902D0);

  // Fallthrough function bridges and SIMD memory overrides
  runtime.registerFunction(0x0015BA50u, override_sub_0015BA50);
  runtime.registerFunction(0x0015BA54u, override_sub_0015BA50);
  // runtime.registerFunction(0x0015BAB0u, override_sub_0015BAB0); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  runtime.registerFunction(0x0015E070u, override_fast_memset);
  runtime.registerFunction(0x0015E08Cu, override_fast_memset);
  runtime.registerFunction(0x004BA9E0u, override_divdi3);
  runtime.registerFunction(0x004BA9FCu, override_divdi3);
  runtime.registerFunction(0x004BAFB0u, override_moddi3);

  // Bob Jenkins string hashing overrides
  runtime.registerFunction(0x00162B68u, override_sub_00162B68);
  runtime.registerFunction(0x00162C20u, override_sub_00162C20);
  runtime.registerFunction(0x002FFBC0u, override_sub_002FFBC0);
  runtime.registerFunction(0x002FFDE8u, override_sub_002FFDE8);
  runtime.registerFunction(0x001FC5E8u, override_sub_001FC5E8);
  runtime.registerFunction(0x001FC6A8u, override_sub_001FC6A8);
  runtime.registerFunction(0x001FC738u, override_sub_001FC738);
  runtime.registerFunction(0x001FC7C8u, override_sub_001FC7C8);
  runtime.registerFunction(0x001FC890u, override_sub_001FC890);
  runtime.registerFunction(0x00215E78u, override_sub_00215E78);
  runtime.registerFunction(0x002A6358u, override_bStringHash);
  runtime.registerFunction(0x00154FA8u, override_bStringHash);
  runtime.registerFunction(0x002A60D0u, override_bStringHash32_raw);
  runtime.registerFunction(0x00154D20u, override_bStringHash32_raw);
  runtime.registerFunction(0x00155478u, override_bStringHash64);
  runtime.registerFunction(0x00155000u, override_bStringHash64_raw);

  // Memory pool dump & verify bypass (prevents dump loops and cycle lockups)
  runtime.registerFunction(0x00161668u, override_sub_00161668);
  runtime.registerFunction(0x001618B8u, override_sub_001618B8);
  runtime.registerFunction(0x00162820u, override_sub_00162820);
  runtime.registerFunction(0x00162938u, override_sub_00162938);

  // Leaf sorting/comparator callbacks & all trampolines to sub_0015C2E0
  runtime.registerFunction(0x00161890u, override_sub_00161890);
  runtime.registerFunction(0x001618B0u, override_sub_001618B0);
  runtime.registerFunction(0x0015C2E0u, override_sub_0015C2E0);
  runtime.registerFunction(0x00164D58u, override_sub_0015C2E0);
  runtime.registerFunction(0x00225C28u, override_sub_0015C2E0);
  runtime.registerFunction(0x0024EF78u, override_sub_0015C2E0);
  runtime.registerFunction(0x00327B88u, override_sub_0015C2E0);
  runtime.registerFunction(0x0038FD38u, override_sub_0015C2E0);
  runtime.registerFunction(0x003E4A58u, override_sub_0015C2E0);
  runtime.registerFunction(0x00532840u, override_sub_0015C2E0);
  runtime.registerFunction(0x00532AF8u, override_sub_0015C2E0);
  runtime.registerFunction(0x002A3F80u, override_sub_002A3F80);

  // Safe stubs for null or uninitialized function pointers
  runtime.registerFunction(0x00000000u, stub_null_call);
  runtime.registerFunction(0x00000001u, stub_null_call);
  runtime.registerFunction(0xEEEEEEEEu, stub_null_call);
  runtime.registerFunction(0xEEEEEEF0u, stub_null_call);
  runtime.registerFunction(0xEEEEEFF0u, stub_null_call);
  runtime.registerFunction(0xCDCDCDCDu, stub_null_call);
  runtime.registerFunction(0xDDDDDDDDu, stub_null_call);

  // Sound driver & IOP RPC overrides
  runtime.registerFunction(0x0048EF10u, override_sub_0048EF10);
  runtime.registerFunction(0x0048EEB8u, override_sub_0048EEB8);
  runtime.registerFunction(0x0048D130u, override_sub_0048D130);
  runtime.registerFunction(0x0048DDE8u, override_sub_0048DDE8);
  runtime.registerFunction(0x0038D1A0u, override_sub_0038D1A0);
  runtime.registerFunction(0x0038D200u, override_sub_0038D200);
  runtime.registerFunction(0x0048E298u, override_sub_0048E298);
  runtime.registerFunction(0x0048E138u, override_sub_0048E138);
  runtime.registerFunction(0x0048C570u, override_sub_0048C570);

  // Funcmap-split entry bridges: execute missing preludes then fall through
  // runtime.registerFunction(0x00386A58u, override_sub_00386A58); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x00322F58u, override_sub_00322F58); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x004907B8u, override_sub_004907B8); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x003256D0u, override_sub_003256D0); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x00325C28u, override_sub_00325C28); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x00163D30u, override_sub_00163D30); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x00314218u, override_sub_00314218); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  runtime.registerFunction(0x0018CF30u, override_sub_0018CF30);
  runtime.registerFunction(0x0018CF58u, override_sub_0018CF58);
  // runtime.registerFunction(0x00146CD0u, override_sub_00146CD0); //
  // NFSMW-Port: sub_00146CD8 runs natively
  // runtime.registerFunction(0x00146CD8u, override_sub_00146CD0); //
  // NFSMW-Port: sub_00146CD8 runs natively
  // runtime.registerFunction(0x0019E188u, override_sub_0019E188); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x0019E1E8u, override_sub_0019E1E8); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x001A2668u, override_sub_001A2668); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x0019E110u, override_sub_0019E110); //
  // NFSMW-Port: sub_0019E110 runs natively in C++
  runtime.registerFunction(0x00494110u, override_sub_00494110);

  // RealEvent / RealFile worker synchronization (previously mislabeled as SIF
  // RPC)
  runtime.registerFunction(0x0048CFB0u, override_sub_0048CFB0);
  runtime.registerFunction(0x004904A8u, override_sub_004904A8);
  runtime.registerFunction(0x004973B8u, override_sub_004973B8);
  runtime.registerFunction(0x004979F8u, override_sceSifBindRpc);
  runtime.registerFunction(0x00497BC8u, override_sub_00497BC8);
  runtime.registerFunction(0x00497DC0u, override_sub_00497DC0);

  // Synchronization & scheduler diagnostics
  runtime.registerFunction(0x004956A0u, override_WaitSema);
  runtime.registerFunction(0x00495680u, override_SignalSema);
  runtime.registerFunction(0x00495580u, override_SleepThread);

  // Mutex / Critical Section overrides (single-threaded PC host, prevents
  // deadlocks)
  runtime.registerFunction(0x00490BE8u, override_sub_00490BE8); // MutexInit
  runtime.registerFunction(0x00490C30u, override_sub_00490C30); // MutexDelete
  runtime.registerFunction(0x00490C50u, override_sub_00490C50); // MutexLock
  runtime.registerFunction(0x00490D38u, override_sub_00490D38); // MutexUnlock

  // Registered object lookup safeguard
  runtime.registerFunction(0x0031A970u, override_sub_0031A970);
  runtime.registerFunction(0x0031AA28u, override_sub_0031AA28);
  runtime.registerFunction(0x00154008u, override_sub_00154008);

  // JoyLog subsystem overrides (disable debug playback stream, instant
  // completion) runtime.registerFunction(0x003194C0u, override_sub_003194C0);
  // // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  runtime.registerFunction(0x00319970u, override_sub_00319970);
  runtime.registerFunction(0x00318A70u, override_sub_00318A70);

  // Environment / Lighting initialization overrides
  // runtime.registerFunction(0x001F0E00u, override_sub_001F0E00); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  runtime.registerFunction(0x0020E3E0u, override_sub_0020E3E0);
  runtime.registerFunction(0x0020E980u, override_sub_0020E980);

  // Frame timing & pacing overrides
  runtime.registerFunction(0x001CA600u, override_sub_001CA600);
  runtime.registerFunction(0x00162A48u, override_sub_00162A48);
  runtime.registerFunction(0x00162A50u, override_sub_00162A50);
  runtime.registerFunction(0x0043FE6Cu, override_sub_0043FE6C);
  runtime.registerFunction(0x0043FE78u, override_sub_0043FE78);
  runtime.registerFunction(0x0043FE80u, override_sub_0043FE80);
  runtime.registerFunction(0x0043FE90u, override_sub_0043FE90);
  // runtime.registerFunction(0x00242F98u, override_sub_00242F98); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  runtime.registerFunction(0x002A1718u, override_sub_002A1718);
  runtime.registerFunction(0x0046EBE8u, override_sub_0046EBE8);
  runtime.registerFunction(0x00462E20u, override_sub_00462E20);
  runtime.registerFunction(0x0015B678u, override_sub_0015B678);
  runtime.registerFunction(0x0015B650u, override_sub_0015B650);
  runtime.registerFunction(0x002088A8u, override_sub_002088A8);
  runtime.registerFunction(0x002082E0u, override_sub_002082E0);
  runtime.registerFunction(0x00208350u, override_sub_00208350);
  runtime.registerFunction(
      0x00494540u,
      override_sub_00494540); // scePadPortOpen (DualShock 2)
  runtime.registerFunction(0x00494840u,
                           override_sub_00494840); // scePadRead (DualShock 2)
  runtime.registerFunction(
      0x004947E0u, override_sub_004947E0); // padGetDmaStr (DualShock 2 DMA)
  // 0x002085A0 runs natively
  runtime.registerFunction(0x005488F0u, override_stub_005488F0);
  runtime.registerFunction(0x00313490u, override_sub_00313490);
  runtime.registerFunction(0x004A8558u, override_sub_004A8558);
  // runtime.registerFunction(0x002DC658u, override_sub_002DC658);
  runtime.registerFunction(0x00313650u, override_sub_00313650);
  runtime.registerFunction(0x0017C738u, override_sub_0017C738);
  runtime.registerFunction(0x00312D78u, override_sub_00312D78);
  runtime.registerFunction(0x00317560u, override_sub_00317560);
  runtime.registerFunction(0x00317598u, override_sub_00317598);
  runtime.registerFunction(0x00317160u, override_sub_00317160);
  // 0x00315178 runs natively in C++
  runtime.registerFunction(0x00153A58u, override_sub_00153A58);
  runtime.registerFunction(0x00153E48u, override_sub_00153E48);
  runtime.registerFunction(0x00153F28u, override_sub_00153F28);
  runtime.registerFunction(0x0015A078u, override_sub_0015A078);
  runtime.registerFunction(0x0015AB48u, override_sub_0015AB48);
  runtime.registerFunction(0x003D3020u, override_sub_003D3020);
  runtime.registerFunction(0x003D2FC0u, override_sub_003D2FC0);
  runtime.registerFunction(0x003D3180u, override_sub_003D3180);
  runtime.registerFunction(0x003D32C8u, override_sub_003D32C8);
  runtime.registerFunction(0x00337B88u, override_sub_00337B88);
  runtime.registerFunction(0x001F5CD0u, override_sub_001F5CD0);
  // runtime.registerFunction(0x00223700u, override_sub_00223704); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x00223704u, override_sub_00223704); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  runtime.registerFunction(0x0015C1B8u, override_sub_0015C1B8);
  runtime.registerFunction(0x0015BF18u, override_sub_0015BF18);
  runtime.registerFunction(0x004907C4u, override_sub_004907C4);
  runtime.registerFunction(0x001F1AF0u, override_sub_001F1AF0);
  runtime.registerFunction(0x001F1B88u, override_sub_001F1B88);
  runtime.registerFunction(0x003DF668u, override_sub_003DF668);
  // Disabled override_sub_00300CD0: let native EventManager::RunEvents execute all events (including ECommitAudioAssets)
  // runtime.registerFunction(0x00300CD0u, override_sub_00300CD0);
  runtime.registerFunction(0x003002F0u, override_sub_003002F0);
  runtime.registerFunction(0x00300300u, override_sub_00300300);
  runtime.registerFunction(0x00300330u, override_sub_00300300);
  runtime.registerFunction(0x00156470u, override_sub_00156470);
  runtime.registerFunction(0x001564F0u, override_sub_001564F0);
  runtime.registerFunction(0x00317420u, override_sub_00317420);
  runtime.registerFunction(0x002B3AA8u, override_sub_002B3AA8);
  runtime.registerFunction(0x002BB200u, override_sub_002BB200);
  // 0x0031A570 runs natively so guest stack $ra is preserved across
  // WaitMs/DelayThread yields 0x00314978 runs natively so guest stack $ra is
  // preserved across WaitMs/DelayThread yields
  // runtime.registerFunction(0x001F5A70u, override_sub_001F5A70); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  runtime.registerFunction(0x00314950u, override_sub_00314950);
  runtime.registerFunction(0x00314838u, override_sub_00314838);
  runtime.registerFunction(0x003145D8u, override_sub_003145D8);
  runtime.registerFunction(0x00314468u, override_sub_00314468);
  runtime.registerFunction(0x003140D8u, override_sub_003140D8);
  runtime.registerFunction(0x004B9750u, override_sub_004B9750);
  runtime.registerFunction(0x004B9800u, override_sub_004B9800);
  runtime.registerFunction(0x0028E248u, override_sub_0028E248);
  runtime.registerFunction(0x0031BC20u, override_sub_0031BC20);
  runtime.registerFunction(0x0031B6D8u, override_sub_0031B6D8);
  // runtime.registerFunction(0x0031BDA0u, override_sub_0031BDA4); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x0031BDA4u, override_sub_0031BDA4); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++ 0x0031BDD8
  // / 0x0031C000 / 0x0031BFB8: run natively now that DelayThread wakes via
  // SetAlarm
  runtime.registerFunction(0x00296480u, override_sub_00296480);
  runtime.registerFunction(0x002436D8u, override_sub_002436D8);
  runtime.registerFunction(0x00243730u, override_sub_00243730);
  runtime.registerFunction(0x01000000u, override_stub_01000000);
  // NFSMW-Port: 0x00203118, 0x002031F0, 0x002032F0, 0x001FC5E8, 0x001FC550,
  // 0x001FC608, 0x001FCF10, 0x00205B78, 0x00204368 run natively in C++
  runtime.registerFunction(0x001FD9F8u, override_sub_001FD9F8);
  runtime.registerFunction(0x001FDA14u, override_sub_001FD9F8);
  runtime.registerFunction(0x00155FF0u, override_sub_00155FF0);
  runtime.registerFunction(0x001504F8u, override_sub_001504F8);
  runtime.registerFunction(0x00385FF0u, override_sub_00385FF0);
  runtime.registerFunction(0x00386910u, override_sub_00386910);
  runtime.registerFunction(0x0048C898u, override_sub_0048C898);
  // runtime.registerFunction(0x00164BB8u, override_sub_00164BB8); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++

  // CSIS Sound Subsystem Allocator and vtable method overrides
  // runtime.registerFunction(0x001C63B8u, override_sub_001C63B8); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  runtime.registerFunction(0x001C6370u, override_sub_001C6370);
  runtime.registerFunction(0x001A9F58u, override_sub_001A9F58);
  runtime.registerFunction(0x001A9F60u, override_sub_001A9F58);
  runtime.registerFunction(0x001A98D8u, override_sub_001A9F58);
  runtime.registerFunction(0x001AA318u, override_sub_001AA318);
  // runtime.registerFunction(0x001A98E0u, override_sub_001A98E0); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  runtime.registerFunction(0x001A9CC8u, override_sub_001A9F58);
  runtime.registerFunction(0x001A9CE0u, override_sub_001AA318);

  // Memory pool, vault init, event notify & thread synchronization bridges
  runtime.registerFunction(0x00160FA0u, override_sub_00160FA0);
  runtime.registerFunction(0x00161058u, override_sub_00161058);
  runtime.registerFunction(0x00161210u, override_sub_00161210);
  runtime.registerFunction(0x002BAEB8u, override_sub_002BAEB8);
  runtime.registerFunction(0x0015A760u, override_sub_0015A760);
  runtime.registerFunction(0x00161F70u, override_sub_00161F70);
  runtime.registerFunction(0x00162AA8u, override_sub_00162AA8);
  // runtime.registerFunction(0x0027B520u, override_sub_0027B520);
  // runtime.registerFunction(0x0027BBC8u, override_sub_0027BBC8);
  // runtime.registerFunction(0x0027BBD8u, override_sub_0027BBD8);
  // runtime.registerFunction(0x0027B988u, override_sub_0027B988);
  runtime.registerFunction(0x00243B90u, override_sub_00243B90);
  runtime.registerFunction(0x00293370u, override_sub_00293370);
  runtime.registerFunction(0x0029C1A8u, override_sub_0029C1A8);
  runtime.registerFunction(0x002A1FF8u, override_sub_002A1FF8);
  runtime.registerFunction(0x002A2008u, override_sub_002A2008);
  // runtime.registerFunction(0x00317EF8u, override_sub_00317EF8);
  runtime.registerFunction(0x0027B4B0u, override_sub_0027B4B0);
  runtime.registerFunction(0x0043693Cu, override_sub_0043693C);
  runtime.registerFunction(0x0043694Cu, override_sub_0043694C);
  runtime.registerFunction(0x00436978u, override_sub_00436978);
  runtime.registerFunction(0x0043E128u, override_sub_0043E128);
  // runtime.registerFunction(0x001FE000u, override_sub_001FE000); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x00205E90u, override_sub_00205E90);
  runtime.registerFunction(0x0020B2E8u, override_sub_0020B2E8);
  // Mutex helper bridges & trampolines
  runtime.registerFunction(0x0015B750u, override_sub_00490C30);
  runtime.registerFunction(0x00164E30u, override_sub_00490C30);
  runtime.registerFunction(0x001C6A68u, override_sub_00490C30);
  runtime.registerFunction(0x0024E9A8u, override_sub_00490C30);

  runtime.registerFunction(0x0015B758u, override_sub_00490C50);
  runtime.registerFunction(0x00164E28u, override_sub_00490C50);
  runtime.registerFunction(0x001C6A60u, override_sub_00490C50);
  runtime.registerFunction(0x0024E9A0u, override_sub_00490C50);
  runtime.registerFunction(0x00327B80u, override_sub_00490C50);

  runtime.registerFunction(0x0015B760u, override_sub_00490D38);
  runtime.registerFunction(0x00164E20u, override_sub_00490D38);
  runtime.registerFunction(0x001C6A58u, override_sub_00490D38);
  runtime.registerFunction(0x0024E998u, override_sub_00490D38);
  runtime.registerFunction(0x00327B78u, override_sub_00490D38);
  runtime.registerFunction(0x00164E38u, override_sub_00164E38);
  runtime.registerFunction(0x00315EA8u, override_sub_00315EA8);
  runtime.registerFunction(0x00327CB0u, override_sub_00327CB0);
  runtime.registerFunction(0x0031BEF0u, override_sub_0031BEF0);
  runtime.registerFunction(0x00242C58u, override_sub_00242C58);
  // runtime.registerFunction(0x001FA578u, override_sub_001FA578); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  // runtime.registerFunction(0x00319AA0u, override_sub_00319AA0); //
  // NFSMW-Port: Removed obsolete split bridge, runs natively in C++
  runtime.registerFunction(0x0031ACD0u, override_sub_0031ACD0);
  runtime.registerFunction(0x0031ADE0u, override_sub_0031ADE0);
  runtime.registerFunction(0x0031B088u, override_sub_0031B088);
  runtime.registerFunction(0x0031B220u, override_sub_0031B220);
  runtime.registerFunction(0x004953E0u, override_sub_004953E0);
  runtime.registerFunction(0x00495AE0u, override_sub_00495AE0);
  runtime.registerFunction(0x00490750u, override_sub_00490750);
  runtime.registerFunction(0x0048C468u, override_sub_0048C468);
  runtime.registerFunction(0x0048FBF8u, override_sub_0048FBF8);
  runtime.registerFunction(0x0015E200u, override_sub_0015E200);
  runtime.registerFunction(0x0031A0E0u, override_sub_0031A0E0);
  runtime.registerFunction(0x0031A2B0u, override_sub_0031A2B0);
  runtime.registerFunction(0x003146C0u, override_sub_003146C0);
  runtime.registerFunction(0x00316760u, override_sub_00316760);
  runtime.registerFunction(0x0031A9F0u, override_sub_0048D7F8);
  // 0x00327A08 / 0x00327B40 / 0x00327B48: cleanly split in funcmap.csv, run natively in C++
  runtime.registerFunction(0x00327DB0u, override_sub_00327DB0);
  runtime.registerFunction(0x0048C818u, override_sub_0048C818);
  runtime.registerFunction(0x0048D638u, override_sub_0048D638);
  runtime.registerFunction(0x0048D720u, override_sub_0048D720);
  runtime.registerFunction(0x0048D7F8u, override_sub_0048D7F8);
  runtime.registerFunction(0x0048D820u, override_sub_0048D820);
  runtime.registerFunction(0x0048D9B8u, override_sub_0048D9B8);
  runtime.registerFunction(0x0048CDD8u, override_sub_0048CDD8);
  runtime.registerFunction(0x0048C490u, override_sub_0048C490);
  runtime.registerFunction(0x0048E8C8u, override_sub_0048E8C8);

  // 0x00328428..0x00328458 are cleanly split in funcmap.csv and run natively

  // FrontEnd Screen Creators & Boot Flow Diagnostics
  runtime.registerFunction(0x00317CA0u, override_sub_00317CA0);
  runtime.registerFunction(0x00317A08u, override_sub_00317A08);
  runtime.registerFunction(0x003179B8u, override_sub_003179B8);
  runtime.registerFunction(0x00317978u, override_sub_00317978);
  runtime.registerFunction(0x001A84D0u, override_sub_001A84D0);
  runtime.registerFunction(0x001A8CA0u, override_sub_001A8CA0);
  runtime.registerFunction(0x001A8B40u, override_sub_001A8B40);
  // 0x0046A840 (SNDPLATFORM_restore) and 0x0045F1E8 run natively
  runtime.registerFunction(0x0045A9E0u, override_sub_0045A9E0);
  runtime.registerFunction(0x00469088u, override_sub_00469088);
  runtime.registerFunction(0x00469AD8u, override_sub_00469AD8);
  runtime.registerFunction(0x00496F40u, override_sub_00496F40);
  runtime.registerFunction(0x00497140u, override_sub_00497140);
  runtime.registerFunction(0x002675D0u, override_sub_002675D0);
  runtime.registerFunction(0x0027A408u, override_sub_0027A408);
  runtime.registerFunction(0x0024A2F8u, override_sub_0024A2F8);
  runtime.registerFunction(0x0027A370u, override_sub_0027A370);
  runtime.registerFunction(0x00244B70u, override_sub_00244B70);
  runtime.registerFunction(0x0027A3A8u, override_sub_0027A3A8);
  runtime.registerFunction(0x00268380u, override_sub_00268380);
  runtime.registerFunction(0x0026B058u, override_sub_0026B058);
  runtime.registerFunction(0x0026B278u, override_sub_0026B278);
  runtime.registerFunction(0x002A10F0u, override_sub_002A10F0);
  runtime.registerFunction(0x003217A0u, override_sub_00162500);
  runtime.registerFunction(0x003217A8u, override_sub_00162500);
  runtime.registerFunction(0x002A98A8u, override_sub_00162500);
  runtime.registerFunction(0x0038FD08u, override_sub_00162500);
  runtime.registerFunction(0x003174F0u, override_sub_003174F0);
  runtime.registerFunction(0x00317D10u, override_sub_00317D10);
  runtime.registerFunction(0x00316058u, override_sub_00316058);
  runtime.registerFunction(0x00316298u, override_sub_00316298);
  runtime.registerFunction(0x003164D0u, override_sub_003164D0);
  runtime.registerFunction(0x00316E58u, override_sub_00316E58);
  runtime.registerFunction(0x0046CB80u, override_sub_0046CB80);
  runtime.registerFunction(0x00488160u, override_sub_00488160);
  runtime.registerFunction(0x001E6658u, override_sub_001E6658);
  runtime.registerFunction(0x002EB468u, override_sub_002EB468);
  runtime.registerFunction(0x001A4DA0u, override_sub_001A4DA0);
  runtime.registerFunction(0x0039E388u, override_sub_0039E388);
  runtime.registerFunction(0x002B2978u, override_sub_002B2978);
  runtime.registerFunction(0x002B2A70u, override_sub_002B2A70);
  runtime.registerFunction(0x003D7C30u, override_sub_003D7C30);
  runtime.registerFunction(0x00316EB8u, override_sub_00316EB8);
  runtime.registerFunction(0x00243480u, override_sub_00243480);
  runtime.registerFunction(0x00457E20u, override_sub_00457E20);
  runtime.registerFunction(0x004597E0u, override_sub_004597E0);
  runtime.registerFunction(0x00459B08u, override_sub_00459B08);
  runtime.registerFunction(0x001A7BB8u, override_sub_001A7BB8);
  runtime.registerFunction(0x002690A0u, override_sub_002690A0);
  runtime.registerFunction(0x002444D8u, override_sub_002444D8);
  runtime.registerFunction(0x00267948u, override_sub_00267948);
  runtime.registerFunction(0x00267A18u, override_sub_00267A18);
  runtime.registerFunction(0x00243368u, override_sub_00243368);
  runtime.registerFunction(0x00243560u, override_sub_00243368);
  runtime.registerFunction(0x00244608u, override_sub_00244608);
  runtime.registerFunction(0x003138D8u, override_sub_003138D8);
  runtime.registerFunction(0x0027BC38u, override_sub_0027BC38);
  runtime.registerFunction(0x0027BAE8u, override_sub_0027BAE8);
  runtime.registerFunction(0x0027B838u, override_sub_0027B838);
  runtime.registerFunction(0x002961D8u, override_sub_002961D8);
  runtime.registerFunction(0x00243680u, override_sub_00243680);
  runtime.registerFunction(0x00395E18u, override_sub_00395E18);
  runtime.registerFunction(0x0025B498u, override_sub_0025B498);
  runtime.registerFunction(0x00396590u, override_sub_00396590);
  runtime.registerFunction(0x0025C0D0u, override_sub_0025C0D0);
  runtime.registerFunction(0x0025D428u, override_sub_0025D428);
  runtime.registerFunction(0x002978C8u, override_sub_002978C8);
  runtime.registerFunction(0x00279DE8u, override_sub_00279DE8);
  runtime.registerFunction(0x00244530u, override_sub_00244530);
  runtime.registerFunction(0x0020DD08u, override_sub_0020DD08);

  // FrontEnd render & Splash state observer
  runtime.registerFunction(0x001A4900u, override_sub_001A4900);
  runtime.registerFunction(0x00267EA0u, override_sub_00267EA0);
  runtime.registerFunction(0x001F892Cu, override_sub_001A9F58);
  runtime.registerFunction(0x001F8934u, override_sub_001A9F58);
  runtime.registerFunction(0x00510C98u, override_sub_00510C98);
  runtime.registerFunction(0x001F42D8u, override_sub_001F42D8);
  runtime.registerFunction(0x001FA728u, override_sub_001FA728);
  runtime.registerFunction(0x001F35D8u, override_sub_001F35D8);
  runtime.registerFunction(0x001F3570u, override_sub_001F3570);
  runtime.registerFunction(0x0015DF60u, override_sub_0015DF60);
  runtime.registerFunction(0x001F30B8u, override_sub_001F30B8);
  runtime.registerFunction(0x001F3490u, override_sub_001F3490);
  runtime.registerFunction(0x0015E070u, override_sub_0015E070);
  runtime.registerFunction(0x002A98B0u, override_sub_002A98B0);
}
} // namespace nfsmw

PS2_REGISTER_GAME_OVERRIDE("Need for Speed: Most Wanted (SLES-53857)",
                           "SLES_538.57", nfsmw::GAME_ENTRY_POINT, 0u,
                           nfsmw::applyNfsOverrides)
