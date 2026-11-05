// ==============================================================================
// Need for Speed: Most Wanted (PS2 Static Recompilation - PC Port)
// Game Overrides and Diagnostics
// ==============================================================================

#include "nfs_overrides.h"
#include "nfs_config.h"
#include "game_overrides.h"
#include "container_overrides.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

// Forward declarations in global namespace:
void sub_0020E3E0_0x20e3e0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0020E980_0x20e980(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0018CF34_0x18cf34(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0018CF5C_0x18cf5c(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0019E194_0x19e194(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0019E1F4_0x19e1f4(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_001A266C_0x1a266c(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00162500_0x162500(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_002A3C70_0x2a3c70(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00494110_0x494110(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_002086D8_0x2086d8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_002086F4_0x2086f4(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0015BA54_0x15ba54(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0015BB6C_0x15bb6c(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00201B5C_0x201b5c(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_001A5FA4_0x1a5fa4(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0015BABC_0x15babc(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00385F34_0x385f34(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00386A5C_0x386a5c(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00385454_0x385454(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0049714C_0x49714c(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00462E20_0x462e20(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00242F9C_0x242f9c(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00293288_0x293288(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_004A8558_0x4a8558(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_002DC658_0x2dc658(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00313650_0x313650(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00312D78_0x312d78(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00317560_0x317560(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0031A540_0x31a540(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0031A518_0x31a518(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00317598_0x317598(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00317420_0x317420(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00154008_0x154008(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00317160_0x317160(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00315178_0x315178(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00314978_0x314978(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00314838_0x314838(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_003145D8_0x3145d8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_003140D8_0x3140d8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00314950_0x314950(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00156470_0x156470(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_001564F0_0x1564f0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_004B9754_0x4b9754(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00385FF0_0x385ff0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00497BC8_0x497bc8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0031A8D8_0x31a8d8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);

// Forward declarations of recompiled functions called by global constructors and VFS:
void sub_0014F324_0x14f324(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00158608_0x158608(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00164BC4_0x164bc4(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0017F83C_0x17f83c(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_001C2088_0x1c2088(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_001ED8BC_0x1ed8bc(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00223704_0x223704(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0024E0F8_0x24e0f8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0028B400_0x28b400(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_002A0E54_0x2a0e54(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00309C28_0x309c28(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00327350_0x327350(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0037CEF8_0x37cef8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0038F81C_0x38f81c(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_003CF0FC_0x3cf0fc(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_003E0FB4_0x3e0fb4(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);

void sub_004BE940_0x4be940(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00492398_0x492398(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0048FF98_0x48ff98(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0048F990_0x48f990(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0048EFB0_0x48efb0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0048EE78_0x48ee78(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0048BE98_0x48be98(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00488B48_0x488b48(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0046C0B0_0x46c0b0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0045F5F0_0x45f5f0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0045A048_0x45a048(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0044FC68_0x44fc68(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0044DF88_0x44df88(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0044B7D0_0x44b7d0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00532720_0x532720(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00510680_0x510680(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00434160_0x434160(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0040D3F0_0x40d3f0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_003A5070_0x3a5070(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00345C58_0x345c58(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_002CDF38_0x2cdf38(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_002A91B8_0x2a91b8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_001A03F0_0x1a03f0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0013BE90_0x13be90(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);

void sub_001629B0_0x1629b0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0048C898_0x48c898(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);

void sub_001C63BC_0x1c63bc(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0015FE88_0x15fe88(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_001A98E4_0x1a98e4(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);

void sub_00161058_0x161058(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_004902D0_0x4902d0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00490C30_0x490c30(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00490C50_0x490c50(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00490D38_0x490d38(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);

namespace nfsmw
{
#ifdef _WIN32
    static R5900Context* s_lastContext = nullptr;
#endif

    uint32_t readGuest32(const uint8_t* rdram, uint32_t addr)
    {
        uint32_t val;
        std::memcpy(&val, rdram + (addr & 0x01FFFFFFu), sizeof(val));
        return val;
    }

    void writeGuest32(uint8_t* rdram, uint32_t addr, uint32_t value)
    {
        std::memcpy(rdram + (addr & 0x01FFFFFFu), &value, sizeof(value));
    }

    void writeGuest64(uint8_t* rdram, uint32_t addr, uint64_t value)
    {
        std::memcpy(rdram + (addr & 0x01FFFFFFu), &value, sizeof(value));
    }

    void writeGuest16(uint8_t* rdram, uint32_t addr, uint16_t value)
    {
        std::memcpy(rdram + (addr & 0x01FFFFFFu), &value, sizeof(value));
    }

    void writeGuest8(uint8_t* rdram, uint32_t addr, uint8_t value)
    {
        rdram[addr & 0x01FFFFFFu] = value;
    }

    uint8_t readGuest8(const uint8_t* rdram, uint32_t addr)
    {
        return rdram[addr & 0x01FFFFFFu];
    }

    inline bool isValidGuestPtr(uint32_t addr)
    {
        if (addr == 0u || addr == 0xEEEEEEEEu || addr == 0xCDCDCDCDu || addr == 0xDDDDDDDDu) {
            return false;
        }
        const uint32_t phys = addr & 0x1FFFFFFFu;
        return phys < 0x02000000u;
    }

    // Guest RDRAM heap allocator with free list (0x00600000 .. 0x01FC0000 = ~25.75 MB free guest RAM)
    struct GuestFreeChunk {
        uint32_t addr;
        uint32_t size;
    };
    static uint32_t s_guestHeapCur = 0x00600000u;
    static const uint32_t s_guestHeapEnd = 0x01FC0000u;
    static std::unordered_map<uint32_t, uint32_t> s_guestAllocSizes;
    static std::vector<GuestFreeChunk> s_guestFreeChunks;

    inline void setRegU32(R5900Context* ctx, int reg, uint32_t value)
    {
        SET_GPR_U32(ctx, reg, value);
    }

    inline void setRegS32(R5900Context* ctx, int reg, int32_t value)
    {
        SET_GPR_S32(ctx, reg, value);
    }

    inline void setRegU64(R5900Context* ctx, int reg, uint64_t value)
    {
        SET_GPR_U64(ctx, reg, value);
    }

    inline uint64_t readGuest64(const uint8_t* rdram, uint32_t addr)
    {
        uint64_t val = 0;
        std::memcpy(&val, rdram + (addr & 0x01FFFFFFu), sizeof(val));
        return val;
    }

    inline void repairJumpTables(uint8_t* rdram)
    {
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
            0x00000000, 0x001A23E8, 0x00000000, 0x00189590, // 0x004CD2A0
            0x00000000, 0x0018F300, 0x00000000, 0x0018F308, // 0x004CD2B0
            0x00000000, 0x00000000, 0x00000000, 0x001A2668, // 0x004CD2C0
            0x00000000, 0x0019E188, 0x00000000, 0x0019E1E8, // 0x004CD2D0
            0x00000000, 0x0019DFB0, 0x00000000, 0x0019DFC8, // 0x004CD2E0
            0x00000000, 0x0019E0B0, 0x00000000, 0x0019E6E0, // 0x004CD2F0
            0x00000000, 0x0019E058, 0x00000000, 0x0019E6B8, // 0x004CD300
            0x00000000, 0x0019E220, 0x00000000, 0x0019E538, // 0x004CD310
            0x00000000, 0x0019E708, 0x00000000, 0x0019E608, // 0x004CD320
            0x00000000, 0x0019E110, 0x00000000, 0x00000000, // 0x004CD330 (0x004CD334 = sub_0019E110)
            0x00000000, 0x0018F2E0, 0x00000000, 0x0018F310, // 0x004CD340
            0x00000000, 0x001A2748, 0x00000000, 0x001A2740, // 0x004CD350
            0x00000000, 0x001A2738, 0x00000000, 0x001A2730, // 0x004CD360
            0x00000000, 0x001A2728, 0x00000000, 0x001A2720, // 0x004CD370
            0x00000000, 0x001A2718, 0x00000000, 0x001A2710, // 0x004CD380
            0x00000000, 0x001A2708, 0x00000000, 0x001A2700, // 0x004CD390
            0x00000000, 0x001A26F8, 0x00000000, 0x001A26F0, // 0x004CD3A0
            0x00000000, 0x001A26E8, 0x00000000, 0x0018F2B8, // 0x004CD3B0
            0x00000000, 0x0018F2F8, 0x00000000, 0x0018F300, // 0x004CD3C0
            0x00000000, 0x0018F308, 0x00000000, 0x00000000, // 0x004CD3D0
            0x00000000, 0x001A2758, 0x00000000, 0x001A2750, // 0x004CD3E0
            0x00000000, 0x001A2748, 0x00000000, 0x001A2740  // 0x004CD3F0
        };
        for (size_t i = 0; i < sizeof(s_coreVtables)/sizeof(s_coreVtables[0]); ++i) {
            writeGuest32(rdram, 0x004CD2A0u + static_cast<uint32_t>(i * 4), s_coreVtables[i]);
        }

        // Global String/Symbol table descriptor at 0x0053DA40 (from ELF .data)
        std::memset(rdram + (0x0053DA40u & 0x01FFFFFFu), 0, 0x58);
        writeGuest32(rdram, 0x0053DA98u, 2u);
        writeGuest32(rdram, 0x0053DA9Cu, 256u);
        writeGuest32(rdram, 0x0053DAA0u, 1u);

        // Jump tables at 0x0050C4F0 and 0x0050C510 (sub_00494000 and sub_00494110)
        static const uint32_t s_jumpTable50C4F0[] = {
            0x00494078u, 0x0049407Cu, 0x0049407Cu, 0x00494078u, 0x0049406Cu
        };
        for (size_t i = 0; i < sizeof(s_jumpTable50C4F0) / sizeof(s_jumpTable50C4F0[0]); ++i) {
            writeGuest32(rdram, 0x0050C4F0u + static_cast<uint32_t>(i * 4), s_jumpTable50C4F0[i]);
        }

        static const uint32_t s_jumpTable50C510[] = {
            0x00494158u, 0x0049415Cu, 0x0049415Cu, 0x00494158u, 0x0049414Cu
        };
        for (size_t i = 0; i < sizeof(s_jumpTable50C510) / sizeof(s_jumpTable50C510[0]); ++i) {
            writeGuest32(rdram, 0x0050C510u + static_cast<uint32_t>(i * 4), s_jumpTable50C510[i]);
        }

        static const uint32_t s_jumpTable50CAC0[] = {
            0x0049CDD8u, 0x0049CDECu, 0x0049CE1Cu, 0x0049CE40u, 0x0049CE40u
        };
        for (size_t i = 0; i < sizeof(s_jumpTable50CAC0) / sizeof(s_jumpTable50CAC0[0]); ++i) {
            writeGuest32(rdram, 0x0050CAC0u + static_cast<uint32_t>(i * 4), s_jumpTable50CAC0[i]);
        }
    }

    // sub_0049A380: EA PS2 BIOS syscall table probe & hookup.
    // The original game code registers syscalls 0x83 and 0x5A, then scans 0x80000000..0x80080000
    // to discover the base address of the kernel syscall table, storing it at 0x5A7588.
    void override_sub_0049A380(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        repairJumpTables(rdram);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0049A380 (SyscallTableSetup) intercepted!\n");
            std::printf("[check-irx] rdram[0x004FA548] = '%.16s' (hex: %02X %02X %02X %02X)\n",
                        reinterpret_cast<const char*>(rdram + (0x004FA548u & 0x01FFFFFFu)),
                        rdram[(0x004FA548u + 0) & 0x01FFFFFFu],
                        rdram[(0x004FA548u + 1) & 0x01FFFFFFu],
                        rdram[(0x004FA548u + 2) & 0x01FFFFFFu],
                        rdram[(0x004FA548u + 3) & 0x01FFFFFFu]);
            std::fflush(stdout);
        }

        // Register syscall overrides:
        runtime->setEeSyscallOverride(rdram, 0x83u, 0x0049A328u);
        runtime->setEeSyscallOverride(rdram, 0x5Au, 0x0049A2F0u);

        // Write kernel syscall table base to 0x5A7588 (kTableGuestBase = 0x80011F80):
        writeGuest32(rdram, 0x5A7588u, 0x80011F80u);

        // Pre-initialize device driver config (index 1 is DeviceDriver pointer at 0x005396E0)
        static const uint32_t s_defaultDriverConfig[20] = {
            0x00000050, 0x005396E0, 0x00000008, 0x00000080,
            0x00000002, 0x00000400, 0x00000004, 0x00002000,
            0x00000000, 0x00000000, 0x00008000, 0x00000080,
            0x00000000, 0x00000000, 0x0050B860, 0x00000400,
            0x00001505, 0x00000000, 0x00000000, 0x00000003
        };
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

        // Pre-initialize SIF RPC channels as bound and ready to avoid polling spin-locks
        writeGuest32(rdram, 0x005CE0C0u, 1u);
        writeGuest32(rdram, 0x005CE0C4u, 1u);
        writeGuest32(rdram, 0x005CE0C8u, 1u);
        writeGuest32(rdram, 0x005CE0CCu, 1u);
        writeGuest32(rdram, 0x005A74DCu, 1u);

        // Pre-initialize RegisteredObject and engine linked list heads (from sub_00327350)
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
        std::memset(rdram + (0x005D3A48u & 0x01FFFFFFu), 0, 0x200);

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
            std::printf("[diag-mem-early] 0x4C9160=0x%08X 0x4C917C=0x%08X 0x505BC0=0x%08X 0x505E4C=0x%08X\n",
                        readGuest32(rdram, 0x004C9160u),
                        readGuest32(rdram, 0x004C917Cu),
                        readGuest32(rdram, 0x00505BC0u),
                        readGuest32(rdram, 0x00505E4Cu));
            std::printf("[diag-jump-table] 0x004D5540: 0x%08X 0x%08X 0x%08X 0x%08X\n",
                        readGuest32(rdram, 0x004D5540u),
                        readGuest32(rdram, 0x004D5544u),
                        readGuest32(rdram, 0x004D5548u),
                        readGuest32(rdram, 0x004D554Cu));
            std::fflush(stdout);
        }

        // Return to caller (jr $ra)
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x0049B8E0: SIF DMA callback dispatcher (sif_intr_handler)
    void override_sub_0049B8E0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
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
            std::printf("[nfsmw-override] sub_0049B8E0 (SIF dispatcher, mode=%u, arg=0x%08X, ptr=0x%08X, count=%u, ra=0x%08X)\n",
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
                    ctx->pc = func;
                    runtime->dispatchGuestBranch(rdram, ctx, func, 0x0049B950u, 0x0049B958u,
                                                 PS2Runtime::GuestBranchKind::IndirectCall, "JALR");
                }
            }
        }

        ctx->pc = ra;
    }

    // 0x004BE960: Global constructor helper - registers module at 0x5ABED4 with node 0x5D6450
    void override_sub_004BE960(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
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
    void override_sub_004BE978(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_004BE978 (GlobalDtorHelper) called\n");
        }

        ctx->r[4].m128i_i32[0] = static_cast<int32_t>(0x005ABED4u);
        ctx->r[2].m128i_i32[0] = static_cast<int32_t>(0x005D0000u);
        ctx->pc = 0x004BE044u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x004BE044u, 0x004BE97Cu, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    // 0x003CF0E8: Entry prelude for sub_003CF0FC (global ctor [0], missing prelude instructions in funcmap)
    void override_sub_003CF0E8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_003CF0E8 (GlobalCtor[0] prelude) called\n");
        }
        // 0x3CF0E8: lui $at, 0x0080; mtc1 $at, $f0
        const uint32_t f0_bits = 0x00800000u;
        std::memcpy(&ctx->f[0], &f0_bits, sizeof(float));

        // 0x3CF0F0: lui $v0, 0x005B
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)0x5B << 16));

        // 0x3CF0F4: lui $at, 0x7E80; mtc1 $at, $f1
        const uint32_t f1_bits = 0x7E800000u;
        std::memcpy(&ctx->f[1], &f1_bits, sizeof(float));

        ctx->pc = 0x003CF0FCu;
        runtime->dispatchGuestBranch(rdram, ctx, 0x003CF0FCu, 0x003CF0E8u, 0u,
                                     PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    // 0x003E0FB0: Entry prelude for sub_003E0FB4 (global ctor [1], missing prelude instruction `lui $t2, 0x59` in funcmap)
    void override_sub_003E0FB0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_003E0FB0 (GlobalCtor[1] prelude) called\n");
        }
        // 0x3E0FB0: lui $t2, 0x59
        SET_GPR_S32(ctx, 10, (int32_t)((uint32_t)0x59 << 16));

        ctx->pc = 0x003E0FB4u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x003E0FB4u, 0x003E0FB0u, 0u,
                                     PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    // Global constructor helper overrides for translation units whose entry points
    // precede addiu $sp or are small leaf static initializers:
    void override_ctor_0x0038FF38(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        writeGuest32(rdram, 0x005B3008u, 0x00800000u);
        writeGuest32(rdram, 0x005B3004u, 0x7E800000u);
        ctx->pc = getRegU32(ctx, 31);
    }

    void override_ctor_0x0038F818(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 6, (int32_t)((uint32_t)0x58 << 16));
        ctx->pc = 0x0038F81Cu;
        runtime->dispatchGuestBranch(rdram, ctx, 0x0038F81Cu, 0x0038F818u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x0037CEF0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t f1 = 0x00800000u;
        std::memcpy(&ctx->f[1], &f1, sizeof(float));
        ctx->pc = 0x0037CEF8u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x0037CEF8u, 0x0037CEF0u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x00328738(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        writeGuest32(rdram, 0x005B0D54u, 0x00800000u);
        writeGuest32(rdram, 0x005B0D50u, 0x7E800000u);
        ctx->pc = getRegU32(ctx, 31);
    }

    void override_ctor_0x00328708(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        writeGuest32(rdram, 0x005B0D4Cu, 0x00800000u);
        writeGuest32(rdram, 0x005B0D48u, 0x7E800000u);
        ctx->pc = getRegU32(ctx, 31);
    }

    void override_ctor_0x00327348(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t f0 = 0x00800000u;
        std::memcpy(&ctx->f[0], &f0, sizeof(float));
        ctx->pc = 0x00327350u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x00327350u, 0x00327348u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x00309C20(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t f1 = 0x00800000u;
        std::memcpy(&ctx->f[1], &f1, sizeof(float));
        ctx->pc = 0x00309C28u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x00309C28u, 0x00309C20u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x002E7550(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        writeGuest32(rdram, 0x005BE010u, 0x00800000u);
        writeGuest32(rdram, 0x005BE00Cu, 0x7E800000u);
        ctx->pc = getRegU32(ctx, 31);
    }

    void override_ctor_0x002A9D68(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        writeGuest32(rdram, 0x005BDD84u, 0x00800000u);
        writeGuest32(rdram, 0x005BDD80u, 0x7E800000u);
        ctx->pc = getRegU32(ctx, 31);
    }

    void override_ctor_0x002A0E50(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)0x5B << 16));
        ctx->pc = 0x002A0E54u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x002A0E54u, 0x002A0E50u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x0028B3F8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t f0 = 0x00800000u;
        std::memcpy(&ctx->f[0], &f0, sizeof(float));
        ctx->pc = 0x0028B400u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x0028B400u, 0x0028B3F8u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x0024E0E0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t f0 = 0x00800000u;
        const uint32_t f1 = 0x7E800000u;
        std::memcpy(&ctx->f[0], &f0, sizeof(float));
        std::memcpy(&ctx->f[1], &f1, sizeof(float));
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)0x5B << 16));
        SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)0x5B << 16));
        ctx->pc = 0x0024E0F8u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x0024E0F8u, 0x0024E0E0u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x00223700(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 6, (int32_t)((uint32_t)0x54 << 16));
        ctx->pc = 0x00223704u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x00223704u, 0x00223700u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x001ED8B8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)0x54 << 16));
        ctx->pc = 0x001ED8BCu;
        runtime->dispatchGuestBranch(rdram, ctx, 0x001ED8BCu, 0x001ED8B8u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x001C2080(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t f1 = 0x00800000u;
        std::memcpy(&ctx->f[1], &f1, sizeof(float));
        writeGuest32(rdram, 0x0053F8E0u, 0x004CFDE0u);
        ctx->pc = 0x001C2088u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x001C2088u, 0x001C2080u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x00188E98(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        writeGuest32(rdram, 0x005BC6E8u, 0x005AC6E8u);
        writeGuest32(rdram, 0x005BC6F4u, 0x00800000u);
        writeGuest32(rdram, 0x005BC6F0u, 0x7E800000u);
        writeGuest32(rdram, 0x005AC6ECu, 0x005AC6E8u);
        ctx->pc = getRegU32(ctx, 31);
    }

    void override_ctor_0x00182D48(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        writeGuest32(rdram, 0x005BC6E0u, 0x00800000u);
        writeGuest32(rdram, 0x005BC6DCu, 0x7E800000u);
        ctx->pc = getRegU32(ctx, 31);
    }

    void override_ctor_0x0017F828(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t f0 = 0x7E800000u;
        const uint32_t f1 = 0x00800000u;
        std::memcpy(&ctx->f[0], &f0, sizeof(float));
        std::memcpy(&ctx->f[1], &f1, sizeof(float));
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)0x5B << 16));
        ctx->pc = 0x0017F83Cu;
        runtime->dispatchGuestBranch(rdram, ctx, 0x0017F83Cu, 0x0017F828u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x00164BB8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t f1 = 0x7E800000u;
        std::memcpy(&ctx->f[1], &f1, sizeof(float));
        SET_GPR_S32(ctx, 8, (int32_t)((uint32_t)0x54 << 16));
        ctx->pc = 0x00164BC4u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x00164BC4u, 0x00164BB8u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x00158600(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t f1 = 0x00800000u;
        std::memcpy(&ctx->f[1], &f1, sizeof(float));
        ctx->pc = 0x00158608u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x00158608u, 0x00158600u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_ctor_0x0014F320(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 6, (int32_t)((uint32_t)0x53 << 16));
        ctx->pc = 0x0014F324u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x0014F324u, 0x0014F320u, 0u, PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    // 0x0013E8A0: Leaf helper (returns 10)
    void override_sub_0013E8A0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        setReturnU32(ctx, 10u);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x0013E8A8: Leaf helper (returns 0)
    void override_sub_0013E8A8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        setReturnU32(ctx, 0u);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x0013E8B0: Inline virtual method: return (void*)((uintptr_t)this + 0x10)
    void override_sub_0013E8B0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t a0 = getRegU32(ctx, 4);
        setReturnU32(ctx, a0 + 0x10u);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x0013E8B8: Leaf helper (returns 0x7FFFFFFF)
    void override_sub_0013E8B8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        setReturnU32(ctx, 0x7FFFFFFFu);
        ctx->pc = getRegU32(ctx, 31);
    }

    // Container inline growth & noop helper overrides (instantiations in 0x0034A1A0..0x0034A230)
    void override_container_noop(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        ctx->pc = getRegU32(ctx, 31);
    }

    void override_container_grow(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t a1 = getRegU32(ctx, 5);
        uint32_t oldCap = 0;
        if (isValidGuestPtr(a0 + 4u)) {
            oldCap = readGuest32(rdram, a0 + 4u);
        }
        uint32_t newCap = oldCap + (oldCap + 1u) / 2u;
        if (newCap < a1) newCap = a1;
        setReturnU32(ctx, newCap);
        ctx->pc = getRegU32(ctx, 31);
    }

    // Hardware CDVD overrides (prevents hang in sceCdInit / sceSifBindRpc retry loop)
    void override_sceCdInit(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t mode = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sceCdInit(mode=%u) intercepted -> returning 1 (success)\n", mode);
            std::fflush(stdout);
        }
        setReturnS32(ctx, 1);
        ctx->pc = ra;
    }

    void override_sceCdGetDiskType(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sceCdGetDiskType() intercepted -> returning SCECdPS2DVD (0x14)\n");
            std::fflush(stdout);
        }
        setReturnS32(ctx, 0x14); // 0x14 = SCECdPS2DVD (PS2 DVD-ROM)
        ctx->pc = ra;
    }

    void override_sceCdDiskReady(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t mode = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sceCdDiskReady(mode=%u) intercepted -> returning SCECdComplete (2)\n", mode);
            std::fflush(stdout);
        }
        setReturnS32(ctx, 2); // 2 = SCECdComplete
        ctx->pc = ra;
    }

    void override_sceCdStatus(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        setReturnS32(ctx, 2); // 2 = normal status (spin/pause)
        ctx->pc = getRegU32(ctx, 31);
    }

    void override_sceCdGetError(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        setReturnS32(ctx, 0); // 0 = SCECdErNO (no error)
        ctx->pc = getRegU32(ctx, 31);
    }

    void override_sceCdSync(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        setReturnS32(ctx, 0); // 0 = SCECdComplete
        ctx->pc = getRegU32(ctx, 31);
    }

    void override_sceCdSuccess(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        setReturnS32(ctx, 1);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x004A5720: padGetInfo(int port, int slot)
    void override_padGetInfo(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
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
    void override_padGetState(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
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
    void override_padRead(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        (void)rdram;
        const uint32_t ra = getRegU32(ctx, 31);
        setReturnS32(ctx, 0);
        ctx->pc = ra;
    }

    // 0x00491600 / 0x00491604: Fast native memset implementation
    void override_memset(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
#ifdef _WIN32
        s_lastContext = ctx;
#endif
        const uint32_t ptr = getRegU32(ctx, 4);
        const uint32_t val = getRegU32(ctx, 5);
        const uint32_t size = getRegU32(ctx, 6);
        const uint32_t ra = getRegU32(ctx, 31);
        if ((val & 0xFFu) == 0xEEu) {
            std::printf("[MEMSET-0xEE] memset(ptr=0x%08X, val=0xEE, size=0x%08X, ra=0x%08X)\n",
                        ptr, size, ra);
            std::fflush(stdout);
        }
        if (ptr != 0u && size > 0u && size <= 0x02000000u) {
            const uint32_t ptrOff = ptr & 0x01FFFFFFu;
            if (ptrOff + size <= 0x02000000u) {
                if ((ptr >= 0x004C2480u && ptr < 0x00510610u) || ((ptr + size) > 0x004C2480u && ptr < 0x00510610u)) {
                    std::printf("[CRITICAL-MEMSET-RODATA] Overwrite attempt on .rodata! ptr=0x%08X size=0x%08X val=0x%02X ra=0x%08X\n",
                                ptr, size, val & 0xFFu, ra);
                    std::fflush(stdout);
                } else {
                    std::memset(rdram + ptrOff, static_cast<int>(val & 0xFFu), size);
                }
            } else {
                std::printf("[CRITICAL-MEMSET-OOB] OOB memset prevented! ptr=0x%08X size=0x%08X ra=0x%08X\n",
                            ptr, size, ra);
                std::fflush(stdout);
            }
        }
        setReturnU32(ctx, ptr);
        ctx->pc = ra;
    }

    // 0x004915E0: Fast native bzero implementation
    void override_bzero(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
#ifdef _WIN32
        s_lastContext = ctx;
#endif
        const uint32_t ptr = getRegU32(ctx, 4);
        const uint32_t size = getRegU32(ctx, 5);
        const uint32_t ra = getRegU32(ctx, 31);
        if (ptr != 0u && size > 0u && size <= 0x02000000u) {
            const uint32_t ptrOff = ptr & 0x01FFFFFFu;
            if (ptrOff + size <= 0x02000000u) {
                if ((ptr >= 0x004C2480u && ptr < 0x00510610u) || ((ptr + size) > 0x004C2480u && ptr < 0x00510610u)) {
                    std::printf("[CRITICAL-BZERO-RODATA] Overwrite attempt on .rodata! ptr=0x%08X size=0x%08X ra=0x%08X\n",
                                ptr, size, ra);
                    std::fflush(stdout);
                } else {
                    std::memset(rdram + ptrOff, 0, size);
                }
            } else {
                std::printf("[CRITICAL-BZERO-OOB] OOB bzero prevented! ptr=0x%08X size=0x%08X ra=0x%08X\n",
                            ptr, size, ra);
                std::fflush(stdout);
            }
        }
        setReturnU32(ctx, ptr);
        ctx->pc = ra;
    }

    // 0x004912B0: Fast native memcpy implementation
    void override_memcpy(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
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
                std::printf("[memcpy-diag] dst=0x%08X src=0x%08X size=0x%08X (%u) ra=0x%08X\n",
                            dst, src, size, size, ra);
                std::fflush(stdout);
            }
        }

        if (dst != 0u && src != 0u && size > 0u && size <= 0x02000000u) {
            const uint32_t dstOff = dst & 0x01FFFFFFu;
            const uint32_t srcOff = src & 0x01FFFFFFu;
            if (dstOff + size <= 0x02000000u && srcOff + size <= 0x02000000u) {
                if ((dst >= 0x004C2480u && dst < 0x00510610u) || ((dst + size) > 0x004C2480u && dst < 0x00510610u)) {
                    std::printf("[CRITICAL-MEMCPY-RODATA] Overwrite attempt on .rodata! dst=0x%08X src=0x%08X size=0x%08X ra=0x%08X\n",
                                dst, src, size, ra);
                    std::fflush(stdout);
                } else {
                    std::memmove(rdram + dstOff, rdram + srcOff, size);
                }
            } else {
                std::printf("[CRITICAL-MEMCPY-OOB] OOB copy prevented! dst=0x%08X src=0x%08X size=0x%08X ra=0x%08X\n",
                            dst, src, size, ra);
                std::fflush(stdout);
            }
        }
        setReturnU32(ctx, dst);
        ctx->pc = ra;
    }

    // 0x004A6C24: Fast native strcpy(char *dst, const char *src)
    void override_strcpy(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t dst = getRegU32(ctx, 4);
        const uint32_t src = getRegU32(ctx, 5);
        const uint32_t ra  = getRegU32(ctx, 31);
        if (isValidGuestPtr(dst) && isValidGuestPtr(src)) {
            const char* s = reinterpret_cast<const char*>(rdram + (src & 0x01FFFFFFu));
            char* d = reinterpret_cast<char*>(rdram + (dst & 0x01FFFFFFu));
            size_t i = 0;
            while (i < 4096u && s[i] != '\0') {
                d[i] = s[i];
                i++;
            }
            d[i] = '\0';
        }
        setReturnU32(ctx, dst);
        ctx->pc = ra;
    }

    // 0x004A6808: Fast native strcat(char *dst, const char *src)
    void override_strcat(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t dst = getRegU32(ctx, 4);
        const uint32_t src = getRegU32(ctx, 5);
        const uint32_t ra  = getRegU32(ctx, 31);
        if (isValidGuestPtr(dst) && isValidGuestPtr(src)) {
            char* d = reinterpret_cast<char*>(rdram + (dst & 0x01FFFFFFu));
            const char* s = reinterpret_cast<const char*>(rdram + (src & 0x01FFFFFFu));
            size_t dlen = 0;
            while (dlen < 4096u && d[dlen] != '\0') {
                dlen++;
            }
            size_t i = 0;
            while ((dlen + i) < 4096u && s[i] != '\0') {
                d[dlen + i] = s[i];
                i++;
            }
            d[dlen + i] = '\0';
        }
        setReturnU32(ctx, dst);
        ctx->pc = ra;
    }

    // 0x004A6AD8: Fast native strncpy(char *dst, const char *src, size_t n)
    void override_strncpy(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t dst = getRegU32(ctx, 4);
        const uint32_t src = getRegU32(ctx, 5);
        const uint32_t n   = getRegU32(ctx, 6);
        const uint32_t ra  = getRegU32(ctx, 31);
        if (isValidGuestPtr(dst) && isValidGuestPtr(src) && n > 0u && n <= 0x02000000u) {
            const char* s = reinterpret_cast<const char*>(rdram + (src & 0x01FFFFFFu));
            char* d = reinterpret_cast<char*>(rdram + (dst & 0x01FFFFFFu));
            size_t i = 0;
            while (i < n && s[i] != '\0') {
                d[i] = s[i];
                i++;
            }
            while (i < n) {
                d[i++] = '\0';
            }
        }
        setReturnU32(ctx, dst);
        ctx->pc = ra;
    }

    // 0x004A73C8: Fast native strlen(const char *src)
    void override_strlen(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t src = getRegU32(ctx, 4);
        const uint32_t ra  = getRegU32(ctx, 31);
        uint32_t len = 0;
        if (isValidGuestPtr(src)) {
            const char* s = reinterpret_cast<const char*>(rdram + (src & 0x01FFFFFFu));
            while (len < 0x01000000u && s[len] != '\0') {
                len++;
            }
        }
        setReturnU32(ctx, len);
        ctx->pc = ra;
    }

    // 0x004A6938: Fast native strchr(const char *s, int c)
    void override_strchr(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t sAddr = getRegU32(ctx, 4);
        const uint32_t c     = getRegU32(ctx, 5) & 0xFFu;
        const uint32_t ra    = getRegU32(ctx, 31);
        uint32_t ret = 0u;
        if (isValidGuestPtr(sAddr)) {
            const char* s = reinterpret_cast<const char*>(rdram + (sAddr & 0x01FFFFFFu));
            const char* p = std::strchr(s, static_cast<int>(c));
            if (p) {
                ret = static_cast<uint32_t>(sAddr + static_cast<uint32_t>(p - s));
            }
        }
        setReturnU32(ctx, ret);
        ctx->pc = ra;
    }

    // 0x00161890: Leaf comparator callback used by EA engine sort routines (sub_0015C2E0)
    void override_sub_00161890(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t a1 = getRegU32(ctx, 5);
        if (a0 == 0u || a1 == 0u) {
            setReturnU32(ctx, 0u);
            ctx->pc = getRegU32(ctx, 31);
            return;
        }
        uint16_t v1 = 0;
        uint16_t a2 = 0;
        std::memcpy(&v1, rdram + ((a1 + 10u) & 0x01FFFFFFu), sizeof(v1));
        std::memcpy(&a2, rdram + ((a0 + 10u) & 0x01FFFFFFu), sizeof(a2));
        const uint32_t diff1 = a1 - v1;
        const uint32_t diff0 = a0 - a2;
        uint32_t res = (diff1 < diff0) ? 1u : 0u;
        res ^= 1u;

        static uint32_t callCount = 0;
        if (callCount < 20 || (callCount % 500 == 0)) {
            std::printf("[sort-cmp] #%u a0=0x%08X (a2=0x%04X, diff0=0x%08X) a1=0x%08X (v1=0x%04X, diff1=0x%08X) -> res=%u\n",
                        callCount, a0, a2, diff0, a1, v1, diff1, res);
            std::fflush(stdout);
        }
        callCount++;

        setReturnU32(ctx, res);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x001618B0: Leaf stub returning 1
    void override_sub_001618B0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        setReturnU32(ctx, 1u);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x0015C2E0: Robust native doubly-linked list sort (handles empty/NULL-terminated lists safely)
    void override_sub_0015C2E0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t head = getRegU32(ctx, 4);      // $a0
        const uint32_t cmpFunc = getRegU32(ctx, 5);   // $a1
        const uint32_t ra = getRegU32(ctx, 31);       // $ra

        if (!isValidGuestPtr(head)) {
            if (std::getenv("NFSMW_DIAG")) {
                std::printf("[nfsmw-override] sub_0015C2E0: invalid head ptr 0x%08X (bypassing sort)\n", head);
                std::fflush(stdout);
            }
            ctx->pc = ra;
            return;
        }

        const uint32_t first = readGuest32(rdram, head);

        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0015C2E0 (ListSort) called: head=0x%08X, first=0x%08X, cmp=0x%08X\n",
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

        while (isValidGuestPtr(s1) && s1 != head && isValidGuestPtr(s0) && s0 != head && iterations < 1000u) {
            iterations++;
            setRegU32(ctx, 4, s1);
            setRegU32(ctx, 5, s0);
            ctx->pc = cmpFunc;
            runtime->dispatchGuestBranch(rdram, ctx, cmpFunc, 0x15C324u, 0x15C32Cu,
                                         PS2Runtime::GuestBranchKind::IndirectCall, "JALR");
            const uint32_t res = getRegU32(ctx, 2);

            if (res != 0u) {
                s1 = s0;
                s0 = readGuest32(rdram, s0);
            } else {
                uint32_t v0 = readGuest32(rdram, s0);
                uint32_t v1 = readGuest32(rdram, s0 + 4u);
                if (v1 != 0u) writeGuest32(rdram, v1, v0);
                if (v0 != 0u) writeGuest32(rdram, v0 + 4u, v1);

                uint32_t a0 = readGuest32(rdram, s1 + 4u);
                if (a0 != 0u) writeGuest32(rdram, a0, s0);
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
            ctx->pc = 0x15C398u;
            runtime->dispatchGuestBranch(rdram, ctx, 0x15C398u, 0x15C370u, 0x15C378u,
                                         PS2Runtime::GuestBranchKind::DirectCall, "JAL");
        }

        ctx->pc = ra;
    }

    // 0x002A3F80: int compare_u32(const uint32_t* a, const uint32_t* b)
    // Leaf comparator (*a - *b) used by qsort.
    void override_sub_002A3F80(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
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

    // 0x0049A120: sceSifSendCmd wrapper — sends IOPRP280.IMG or IRX module load command to IOP via SIF DMA.
    // On real PS2, IOP processes the command asynchronously. In PS2Recomp, IOP is not running;
    // we simply acknowledge success and set the SIF in-flight flag so sub_0049A0D0 will signal completion.
    // Returns 1 = command submitted successfully (nonzero required by caller loop at 0x003867B8).
    void override_sub_0049A120(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0049A120 (sceSifSendCmd wrapper): simulating IOP cmd submission, returning 1 (ra=0x%08X)\n", ra);
            std::fflush(stdout);
        }
        // Set the SIF in-flight flag at 0x005A8540 so sub_0049A0D0 immediately signals completion.
        // Real hardware: IOP sets bit 18 in SIF_CREG[4] when done; we pre-signal here.
        writeGuest32(rdram, 0x005A8540u, 0x00040000u); // bit 18 = IOP command done
        setReturnU32(ctx, 1u);
        ctx->pc = ra;
    }

    // 0x00490960: sceSifSetCmdBuffer — registers a SIF command buffer slot.
    // Requires IOP RPC to work; return a dummy guest-RAM pointer so callers don't crash.
    void override_sub_00490960(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        // Return a stable dummy pointer inside guest .bss as a fake cmd buffer token.
        static const uint32_t kDummyCmdBuf = 0x005A6F00u;
        writeGuest32(rdram, kDummyCmdBuf, 1u); // mark as initialized
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_00490960 (sceSifSetCmdBuffer) -> returning 0x%08X (ra=0x%08X)\n", kDummyCmdBuf, ra);
            std::fflush(stdout);
        }
        setReturnU32(ctx, kDummyCmdBuf);
        ctx->pc = ra;
    }

    // 0x00490890: sceSifSetCmdBuffer variant (lower half of dispatch)
    void override_sub_00490890(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_00490890 (sceSifSetCmdBuffer variant) -> nop (ra=0x%08X)\n", ra);
            std::fflush(stdout);
        }
        setReturnU32(ctx, 1u);
        ctx->pc = ra;
    }

    // 0x00490510: sceSifRegisterCmd — registers a SIF EE-side command handler.
    // Without IOP, this is a no-op; return 1 (success).
    void override_sub_00490510(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
#ifdef _WIN32
        s_lastContext = ctx;
#endif
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            const uint32_t cmd_id = getRegU32(ctx, 4);
            const uint32_t handler = getRegU32(ctx, 5);
            std::printf("[nfsmw-override] sub_00490510 (sceSifRegisterCmd, cmd_id=0x%08X, handler=0x%08X) -> nop (ra=0x%08X)\n",
                        cmd_id, handler, ra);
            std::fflush(stdout);
        }
        setReturnU32(ctx, 1u);
        ctx->pc = ra;
    }

    // 0x0049B988: SIF in-flight flag clear helper (lui $v0, 0x5B; sw $zero, 0x8540($v0); jr $ra)
    // Stores 0 to guest address 0x005A8540 (SIF command in-flight flag) in the branch delay slot.
    void override_sub_0049B988(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        // Clear the SIF in-flight flag at 0x005A8540
        writeGuest32(rdram, 0x005A8540u, 0u);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0049B988: cleared SIF in-flight flag at 0x005A8540 (ra=0x%08X)\n", ra);
            std::fflush(stdout);
        }
        ctx->pc = ra;
    }

    // 0x0049A0D0: SIF command completion poll (sceSifCheckStatCB)
    // Real logic: call sceSifGetReg(4), test bit 0x40000. If set -> clear flag, dispatch callbacks, return 1.
    // On PS2Recomp all SIF DMA is synchronous; we pre-signal the flag in sub_0049A120.
    // This override always reports completion so the poll loop in sub_00386728 exits immediately.
    void override_sub_0049A0D0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        // Clear the in-flight flag (mirroring what real hardware does via sub_0049B988)
        writeGuest32(rdram, 0x005A8540u, 0u);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0049A0D0 (SIF poll) -> signalling completion, cleared 0x005A8540 (ra=0x%08X)\n", ra);
            std::fflush(stdout);
        }
        // Return 1 = command complete (caller loop at 0x003867D0: beq v0,zero exits)
        setReturnU32(ctx, 1u);
        ctx->pc = ra;
    }

    // 0x0049A990: Kernel-mode uncached MMIO write helper (sw $a1, 0($a0) via COP0 Status.ERL and ERET)
    // On PC, this directly writes the 32-bit register and returns to $ra without unwinding.
    void override_sub_0049A990(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t addr = getRegU32(ctx, 4);
        const uint32_t val  = getRegU32(ctx, 5);
        const uint32_t ra   = getRegU32(ctx, 31);
        runtime->Store32(rdram, ctx, addr, val);
        ctx->pc = ra;
    }

    // 0x0049AA00: EE Timer 2 Count register write (T2_COUNT at 0x10001000)
    void override_sub_0049AA00(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t val = getRegU32(ctx, 4);
        const uint32_t ra  = getRegU32(ctx, 31);
        runtime->Store32(rdram, ctx, 0x10001000u, val);
        ctx->pc = ra;
    }

    // 0x0049AA10: EE Timer 2 Mode register write (T2_MODE at 0x10001010)
    void override_sub_0049AA10(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t val = getRegU32(ctx, 4);
        const uint32_t ra  = getRegU32(ctx, 31);
        runtime->Store32(rdram, ctx, 0x10001010u, val);
        ctx->pc = ra;
    }

    // 0x0049AA20: EE Timer 2 Compare register write (T2_COMP at 0x10001020)
    void override_sub_0049AA20(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t val = getRegU32(ctx, 4);
        const uint32_t ra  = getRegU32(ctx, 31);
        runtime->Store32(rdram, ctx, 0x10001020u, val);
        ctx->pc = ra;
    }

    // 0x00386A58: Entry stub for IRX281A.BUN loader (funcmap split, only 1 instruction before sub_00386A5C)
    // ELF: 0x00386A58: lui $a0, 0x0050   <- funcmap boundary (4 bytes, no jr $ra)
    //      0x00386A5C: addiu $sp, $sp, -48 <- actual body of the IRX bundle loader
    // Because the funcmap splits here at 4 bytes without a return, dispatchGuestBranch exits immediately.
    // This override executes the missing prelude instruction then falls through to sub_00386A5C.
    void override_sub_00386A58(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_00386A58 (IRX bundle loader prelude): executing lui $a0, 0x0050 then dispatching to 0x00386A5C\n");
            std::fflush(stdout);
        }
        // lui $a0, 0x0050 (prelude instruction at 0x00386A58)
        SET_GPR_S32(ctx, 4, static_cast<int32_t>(static_cast<uint32_t>(0x0050u) << 16));
        // Dispatch to the real body at 0x00386A5C
        ctx->pc = 0x00386A5Cu;
        runtime->dispatchGuestBranch(rdram, ctx, 0x00386A5Cu, 0x00386A58u, 0u,
                                     PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    // 0x00322F58: Per-frame timer & VSync synchronization prelude (funcmap split).
    // In the original binary, 0x00322F58 (32 bytes) falls directly through into 0x00322F78 (144 bytes).
    // Because funcmap.csv split it, sub_00322F58 returned immediately without executing sub_00322F78,
    // skipping the conversion of delta time via func_250868, tick counter 0x5745B8, and frame counter 0x5745D8.
    void override_sub_00322F58(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        // 0x322f58: lui $t1, 0x57
        SET_GPR_S32(ctx, 9, (int32_t)((uint32_t)87 << 16));
        // 0x322f5c: lui $v0, 0x57
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)87 << 16));
        // 0x322f60: lwc1 $f12, 0x45C8($v0)
        {
            uint32_t bits = readGuest32(rdram, 0x005745C8u);
            float f;
            std::memcpy(&f, &bits, sizeof(f));
            ctx->f[12] = f;
        }
        // 0x322f64: lui $t0, 0x57
        SET_GPR_S32(ctx, 8, (int32_t)((uint32_t)87 << 16));
        // 0x322f68: lwc1 $f2, 0x45D0($t1)
        {
            uint32_t bits = readGuest32(rdram, 0x005745D0u);
            float f;
            std::memcpy(&f, &bits, sizeof(f));
            ctx->f[2] = f;
        }
        // 0x322f6c: addiu $a1, $zero, 0x1
        SET_GPR_S32(ctx, 5, 1);
        // 0x322f70: lui $at, 0x4270
        SET_GPR_S32(ctx, 1, (int32_t)((uint32_t)17008 << 16));
        // 0x322f74: mtc1 $at, $f0
        {
            uint32_t bits = getRegU32(ctx, 1);
            std::memcpy(&ctx->f[0], &bits, sizeof(bits));
        }

        static uint32_t s_engineFrameCount = 0;
        if ((++s_engineFrameCount % 60) == 1) {
            std::printf("[nfsmw-frame] Engine frame tick #%u (ticks=0x%08X, frames=0x%08X)\n",
                        s_engineFrameCount,
                        readGuest32(rdram, 0x005745B8u),
                        readGuest32(rdram, 0x005745D8u));
            std::fflush(stdout);
        }

        // Fall through to 0x00322F78
        ctx->pc = 0x00322F78u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x00322F78u, 0x00322F58u, 0u,
                                     PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    // 0x004907B8: DelayThread helper prelude (funcmap split).
    // In the original binary, 0x004907B8 (12 bytes) falls directly into 0x004907C4 (116 bytes),
    // which calls GetThreadId, SetAlarm, and RotateThreadReadyQueue.
    // Because funcmap.csv split it, callers (such as SIF RPC wait loops) returned immediately
    // without yielding CPU time to other threads.
    void override_sub_004907B8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        // 0x4907b8: lui $v0, 0x5A
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)90 << 16));
        // 0x4907bc: addiu $v1, $zero, 0x3E8
        SET_GPR_S32(ctx, 3, 1000);
        // 0x4907c0: lw $a2, 0x7030($v0)
        uint32_t timerScale = readGuest32(rdram, 0x005A7030u);
        if (timerScale == 0) {
            timerScale = 15750u;
        }
        SET_GPR_S32(ctx, 6, static_cast<int32_t>(timerScale));

        // Fall through to 0x004907C4
        ctx->pc = 0x004907C4u;
        runtime->dispatchGuestBranch(rdram, ctx, 0x004907C4u, 0x004907B8u, 0u,
                                     PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    // 0x00495930: sceSifStopDma(int id) - Syscall 0x6B
    void override_sceSifStopDma(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sceSifStopDma(id=0x%X) intercepted -> returning 0 (ra=0x%08X)\n",
                        getRegU32(ctx, 4), ra);
            std::fflush(stdout);
        }
        setReturnS32(ctx, 0); // success
        ctx->pc = ra;
    }

    // 0x004904A8: sceSifWaitRpc(sceSifClientData *cd)
    // Synchronous RPC wait. Since IOP is handled on host, return immediately so threads don't block forever.
    void override_sceSifWaitRpc(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t cd = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sceSifWaitRpc(cd=0x%08X) intercepted -> returning 0 (success, ra=0x%08X)\n", cd, ra);
            std::fflush(stdout);
        }
        setReturnS32(ctx, 0); // 0 = complete
        ctx->pc = ra;
    }

    // 0x00490400: sceSifCheckStatRpc(sceSifClientData *cd)
    void override_sceSifCheckStatRpc(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t cd = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sceSifCheckStatRpc(cd=0x%08X) intercepted -> returning 0 (idle, ra=0x%08X)\n", cd, ra);
            std::fflush(stdout);
        }
        setReturnS32(ctx, 0); // 0 = not busy (complete)
        ctx->pc = ra;
    }

    // 0x004979F8: sceSifBindRpc(sceSifClientData *client, int rpc_id, int mode)
    void override_sceSifBindRpc(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t client = getRegU32(ctx, 4);  // $a0
        const uint32_t rpc_id = getRegU32(ctx, 5);  // $a1
        const uint32_t mode   = getRegU32(ctx, 6);  // $a2
        const uint32_t ra     = getRegU32(ctx, 31);

        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sceSifBindRpc(client=0x%08X, rpc_id=0x%08X, mode=%u) -> returning 0 (success, ra=0x%08X)\n",
                        client, rpc_id, mode, ra);
            std::fflush(stdout);
        }

        if (isValidGuestPtr(client)) {
            // Setup sceSifClientData so subsequent checks treat client as bound:
            writeGuest32(rdram, client + 0x00u, client + 0x20u); // client->rpcd -> valid
            writeGuest32(rdram, client + 0x04u, rpc_id);
            writeGuest32(rdram, client + 0x20u, 1u); // server != NULL
            writeGuest32(rdram, client + 0x24u, rpc_id);
        }

        setReturnS32(ctx, 0); // 0 = success
        ctx->pc = ra;
    }

    // 0x004956A0: WaitSema(int id) - Syscall 0x44 wrapper
    void override_WaitSema(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const int id = static_cast<int>(getRegU32(ctx, 4));
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t sp = getRegU32(ctx, 29);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[sync-diag] WaitSema(id=%d) called from ra=0x%08X (sp=0x%08X)\n",
                        id, ra, sp);
            std::fflush(stdout);
        }
        ctx->pc = ra;
        if (ra == 0x00490CE0u) {
            // Called from MutexLock (sub_00490C50).
            // In sub_00490C50: $s0 is the mutex pointer, saved at 0x30($sp).
            uint32_t mutexPtr = getRegU32(ctx, 16);
            if (!isValidGuestPtr(mutexPtr)) {
                mutexPtr = readGuest32(rdram, sp + 0x30u);
            }
            const uint32_t callerRa = readGuest32(rdram, sp + 0x0u);
            if (std::getenv("NFSMW_DIAG")) {
                std::printf("[sync-diag] MutexLock unblocking: mutex=0x%08X (callerRa=0x%08X)\n", mutexPtr, callerRa);
                std::fflush(stdout);
            }
            if (isValidGuestPtr(mutexPtr)) {
                writeGuest32(rdram, mutexPtr + 0u, 1u);  // semaId
                writeGuest32(rdram, mutexPtr + 4u, 0u);  // owner
                writeGuest32(rdram, mutexPtr + 8u, 0u);  // lockCount = 0 so next test succeeds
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

    // 0x00490BE8: MutexInit(Mutex* m)
    void override_sub_00490BE8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t m = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (isValidGuestPtr(m)) {
            writeGuest32(rdram, m + 0u, 1u);  // dummy semaId = 1
            writeGuest32(rdram, m + 4u, 0u);  // owner = 0
            writeGuest32(rdram, m + 8u, 0u);  // lockCount = 0
            writeGuest32(rdram, m + 12u, 0u); // waiters = 0
        }
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-mutex] MutexInit(0x%08X) (ra=0x%08X)\n", m, ra);
            std::fflush(stdout);
        }
        setReturnU32(ctx, 0u);
        ctx->pc = ra;
    }

    // 0x00490C30: MutexDelete(Mutex* m)
    void override_sub_00490C30(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t m = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (isValidGuestPtr(m)) {
            writeGuest32(rdram, m + 0u, 0u);
            writeGuest32(rdram, m + 4u, 0u);
            writeGuest32(rdram, m + 8u, 0u);
            writeGuest32(rdram, m + 12u, 0u);
        }
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-mutex] MutexDelete(0x%08X) (ra=0x%08X)\n", m, ra);
            std::fflush(stdout);
        }
        setReturnU32(ctx, 0u);
        ctx->pc = ra;
    }

    // 0x00490C50: MutexLock(Mutex* m)
    void override_sub_00490C50(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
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
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-mutex] MutexLock(0x%08X) -> acquired (ra=0x%08X)\n", m, ra);
            std::fflush(stdout);
        }
        setReturnU32(ctx, 0u);
        ctx->pc = ra;
    }

    // 0x00490D38: MutexUnlock(Mutex* m)
    void override_sub_00490D38(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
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
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-mutex] MutexUnlock(0x%08X) -> released (ra=0x%08X)\n", m, ra);
            std::fflush(stdout);
        }
        setReturnU32(ctx, 0u);
        ctx->pc = ra;
    }

    // 0x00163808: StringTable::Add / SymbolTable::Add(table, str)
    void override_sub_00163808(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t table = getRegU32(ctx, 4);
        const uint32_t strPtr = getRegU32(ctx, 5);
        const uint32_t ra = getRegU32(ctx, 31);
        if (!isValidGuestPtr(strPtr)) {
            setReturnU32(ctx, 0u);
            ctx->pc = ra;
            return;
        }

        // If strPtr points to 0x004FA548 (or known bundle string) but memory has 0xEE or corrupted:
        if (strPtr == 0x004FA548u) {
            const char* expected = "NFS\\IRX281B.BUN";
            if (std::memcmp(rdram + (strPtr & 0x01FFFFFFu), expected, 15) != 0) {
                std::printf("[nfsmw-symbol] Restoring corrupted string at 0x004FA548 -> '%s'\n", expected);
                std::memcpy(rdram + (strPtr & 0x01FFFFFFu), expected, 16);
            }
        }

        // Safe copy of string (clamped to 64 bytes to prevent buffer overflows in sub_0031A840)
        char safeBuf[128];
        char printBuf[128];
        size_t len = 0;
        while (len < 64) {
            const unsigned char uc = rdram[(strPtr + len) & 0x01FFFFFFu];
            if (uc == 0 || uc == 0xEE || uc == 0xCD || uc < 32 || uc > 126) break;
            safeBuf[len] = static_cast<char>(uc);
            printBuf[len] = static_cast<char>(uc);
            len++;
        }
        safeBuf[len] = '\0';
        printBuf[len] = '\0';

        if (len == 0) {
            std::snprintf(safeBuf, sizeof(safeBuf), "sym_%08X", strPtr);
            len = std::strlen(safeBuf);
            std::snprintf(printBuf, sizeof(printBuf), "%s", safeBuf);
        }

        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-symbol] SymbolTable::Add: table=0x%08X, str='%s' (len=%zu, ptr=0x%08X, hex=[%02X %02X %02X %02X %02X %02X %02X %02X]), ra=0x%08X\n",
                        table, printBuf, len, strPtr,
                        rdram[(strPtr + 0) & 0x01FFFFFFu],
                        rdram[(strPtr + 1) & 0x01FFFFFFu],
                        rdram[(strPtr + 2) & 0x01FFFFFFu],
                        rdram[(strPtr + 3) & 0x01FFFFFFu],
                        rdram[(strPtr + 4) & 0x01FFFFFFu],
                        rdram[(strPtr + 5) & 0x01FFFFFFu],
                        rdram[(strPtr + 6) & 0x01FFFFFFu],
                        rdram[(strPtr + 7) & 0x01FFFFFFu],
                        ra);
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

        // Allocate entry with header (offset 0: next, offset 4: refCount, offset 6: string)
        const uint32_t entrySize = static_cast<uint32_t>((len + 8 + 15) & ~15);
        s_guestHeapCur = (s_guestHeapCur + 15u) & ~15u;
        const uint32_t entryPtr = s_guestHeapCur;
        s_guestHeapCur += entrySize;

        writeGuest16(rdram, entryPtr + 0u, 0u); // next
        writeGuest16(rdram, entryPtr + 2u, 0u);
        writeGuest16(rdram, entryPtr + 4u, 1u); // refCount = 1
        std::memcpy(rdram + ((entryPtr + 6u) & 0x01FFFFFFu), safeBuf, len + 1);

        const uint32_t retStrPtr = entryPtr + 6u;
        s_internMap[s] = retStrPtr;

        setReturnU32(ctx, retStrPtr);
        ctx->pc = ra;
    }

    // 0x00495680: SignalSema(int id) - Syscall 0x42 wrapper
    void override_SignalSema(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const int id = static_cast<int>(getRegU32(ctx, 4));
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[sync-diag] SignalSema(id=%d) called from ra=0x%08X\n", id, ra);
            std::fflush(stdout);
        }
        ctx->pc = ra;
        runtime->handleSyscall(rdram, ctx, 0x42u);
    }

    // 0x00495580: SleepThread() - Syscall 0x32 wrapper
    void override_SleepThread(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[sync-diag] SleepThread called from ra=0x%08X (sp=0x%08X)\n", ra, getRegU32(ctx, 29));
            std::fflush(stdout);
        }
        ctx->pc = ra;
        runtime->handleSyscall(rdram, ctx, 0x32u);
    }

    // 0x0031A970: File directory entry lookup
    void override_sub_0031A970(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t strPtr = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);

        char name[128] = {0};
        if (isValidGuestPtr(strPtr)) {
            for (size_t i = 0; i < 127; ++i) {
                char c = static_cast<char>(rdram[(strPtr + i) & 0x01FFFFFFu]);
                if (c == '\0') break;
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
            if (c >= 'a' && c <= 'z') c -= 32;
            if (c == '/') c = '\\';
            norm[nlen++] = c;
        }
        norm[nlen] = '\0';

        // Compute EA bStringHash (32-bit: init 0xFFFFFFFF, h = h * 33 + char)
        uint32_t h = 0xFFFFFFFFu;
        for (size_t i = 0; i < nlen; ++i) {
            h = (h * 33u) + static_cast<uint8_t>(norm[i]);
        }

        std::printf("[nfsmw-file] sub_0031A970 (LookupFile): name='%s' norm='%s' (hash=0x%08X), head=0x%08X, cur=0x%08X, ra=0x%08X\n",
                    name, norm, h, head, cur, ra);
        std::fflush(stdout);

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
                    const uint32_t entryAddr = node + 16u + (static_cast<uint32_t>(i) * 20u);
                    const uint32_t entryHash = readGuest32(rdram, entryAddr);
                    if (entryHash == h) {
                        std::printf("[nfsmw-file] LookupFile: FOUND '%s' (hash=0x%08X) at 0x%08X (node=0x%08X, entry #%d)\n",
                                    norm, h, entryAddr, node, i);
                        std::fflush(stdout);
                        setReturnU32(ctx, entryAddr);
                        ctx->pc = ra;
                        return;
                    }
                }
            }
            const uint32_t next = readGuest32(rdram, node + 0u);
            if (next == node || next == 0u || next == 0xEEEEEEEEu) break;
            node = next;
        }

        std::printf("[nfsmw-file] LookupFile: NOT FOUND '%s' (hash=0x%08X) after %u steps\n", norm, h, steps);
        std::fflush(stdout);
        setReturnU32(ctx, 0u);
        ctx->pc = ra;
    }

    // 0x00154008: Attrib::Database::AddClass safeguard against circular loop on null/empty database
    void override_sub_00154008(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (!isValidGuestPtr(a0) || !isValidGuestPtr(readGuest32(rdram, a0))) {
            std::printf("[nfsmw-attrib] sub_00154008 (AddClass) bypassed: a0=0x%08X is invalid (ra=0x%08X)\n", a0, ra);
            std::fflush(stdout);
            setReturnU32(ctx, 0u);
            ctx->pc = ra;
            return;
        }
        const uint32_t a2 = readGuest32(rdram, a0);
        const uint32_t v1 = readGuest32(rdram, a2 + 52u);
        if (!isValidGuestPtr(v1)) {
            std::printf("[nfsmw-attrib] sub_00154008 (AddClass) bypassed: a2=0x%08X field_34=0x%08X is invalid (ra=0x%08X)\n", a2, v1, ra);
            std::fflush(stdout);
            setReturnU32(ctx, 0u);
            ctx->pc = ra;
            return;
        }
        sub_00154008_0x154008(rdram, ctx, runtime);
    }

    // 0x0031AA28: FindRegisteredObject(const char* name)
    void override_sub_0031AA28(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t namePtr = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);

        char safeName[64];
        char printName[64];
        size_t nlen = 0;
        if (isValidGuestPtr(namePtr)) {
            while (nlen < 63) {
                char c = static_cast<char>(rdram[(namePtr + nlen) & 0x01FFFFFFu]);
                if (c == '\0') break;
                safeName[nlen] = c;
                printName[nlen] = (c >= 32 && c <= 126) ? c : '?';
                nlen++;
            }
        }
        safeName[nlen] = '\0';
        printName[nlen] = '\0';

        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-object] FindRegisteredObject: name='%s' (0x%08X), ra=0x%08X\n", printName, namePtr, ra);
            std::fflush(stdout);
        }

        const uint32_t head = 0x00574248u;
        uint32_t cur = readGuest32(rdram, head);
        if (cur == 0u || cur == 0xEEEEEEEEu || cur == head) {
            writeGuest32(rdram, head, head);
            writeGuest32(rdram, head + 4u, head);
            setReturnU32(ctx, 0u);
            ctx->pc = ra;
            return;
        }

        uint32_t visited = 0;
        while (isValidGuestPtr(cur) && cur != head && visited < 1000) {
            visited++;
            const uint32_t nodeNamePtr = readGuest32(rdram, cur + 20u); // offset 0x14
            if (isValidGuestPtr(nodeNamePtr)) {
                char nodeName[64];
                size_t n = 0;
                while (n < 63) {
                    char c = static_cast<char>(rdram[(nodeNamePtr + n) & 0x01FFFFFFu]);
                    if (c == '\0') break;
                    nodeName[n++] = c;
                }
                nodeName[n] = '\0';
                if (std::strcmp(nodeName, safeName) == 0) {
                    setReturnU32(ctx, cur);
                    ctx->pc = ra;
                    return;
                }
            }
            const uint32_t next = readGuest32(rdram, cur + 0u);
            if (next == cur || next == 0u) break;
            cur = next;
        }

        setReturnU32(ctx, 0u);
        ctx->pc = ra;
    }

    // 0x003194C0: Prelude for sub_003194C4 (JoyLog command-line/config check)
    // The ELF funcmap splits this function into 0x3194C0 (4-byte lui $v0, 0x57) and 0x3194C4 (body).
    // Bridge them together via direct dispatch.
    void override_sub_003194C0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        setRegS32(ctx, 2, static_cast<int32_t>(0x00570000u));
        runtime->dispatchGuestBranch(rdram, ctx, 0x003194C4u, 0x003194C0u, 0u,
                                     PS2Runtime::GuestBranchKind::DirectCall, "fallthrough-0x3194C4");
    }

    // 0x00319970: JoyLog_Init (controller replay & input recording subsystem)
    // EA dev tool for recording/replaying gameplay inputs from file.
    // In normal PC runtime mode, JoyLog must remain strictly disabled so the engine
    // proceeds immediately to real-time input and rendering loops without blocking on missing logs.
    void override_sub_00319970(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] JoyLog_Init (sub_00319970) intercepted -> disabling JoyLog playback/recording (ra=0x%08X)\n", ra);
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
    // If invoked directly, completes immediately by setting cur_pos = total_size and clearing busy flags.
    void override_sub_00318A70(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t stream = getRegU32(ctx, 4); // $a0
        const uint32_t target = getRegU32(ctx, 6); // $a2
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_00318A70 (Stream_WaitForRead, stream=0x%08X, target=0x%08X, ra=0x%08X) -> instant complete\n",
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

    // 0x001F0E00: Prelude for sub_001F0E0C (Environment/Light manager setup)
    // The ELF funcmap splits this into 0x1F0E00 (12 bytes) and 0x1F0E0C (156 bytes).
    // Bridge them together via direct jump so $ra is preserved for return to caller.
    void override_sub_001F0E00(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_001F0E00 (Light/Env setup prelude) called -> jumping to 0x001F0E0C\n");
            std::fflush(stdout);
        }
        const uint32_t bits = (18965u << 16) | 49807u;
        setRegS32(ctx, 1, static_cast<int32_t>(bits));
        std::memcpy(&ctx->f[0], &bits, sizeof(bits));
        ctx->pc = 0x001F0E0Cu;
        runtime->dispatchGuestBranch(rdram, ctx, 0x001F0E0Cu, 0x001F0E00u, 0u,
                                     PS2Runtime::GuestBranchKind::DirectJump, "J");
    }

    void override_sub_0020E3E0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t sp = getRegU32(ctx, 29);
        repairJumpTables(rdram);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-diag] sub_0020E3E0 ENTRY: ra=0x%08X sp=0x%08X\n", ra, sp);
            std::printf("[nfsmw-diag] table 0x004D5520: 0x%08X 0x%08X 0x%08X 0x%08X\n",
                        readGuest32(rdram, 0x004D5520u),
                        readGuest32(rdram, 0x004D5524u),
                        readGuest32(rdram, 0x004D5528u),
                        readGuest32(rdram, 0x004D552Cu));
            std::fflush(stdout);
        }
        ::sub_0020E3E0_0x20e3e0(rdram, ctx, runtime);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-diag] sub_0020E3E0 EXIT: pc=0x%08X ra=0x%08X sp=0x%08X\n", ctx->pc, getRegU32(ctx, 31), getRegU32(ctx, 29));
            std::fflush(stdout);
        }
    }

    void override_sub_0020E980(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t sp = getRegU32(ctx, 29);
        repairJumpTables(rdram);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-diag] sub_0020E980 ENTRY: ra=0x%08X sp=0x%08X\n", ra, sp);
            std::printf("[nfsmw-diag] table 0x004D5540: 0x%08X 0x%08X 0x%08X 0x%08X\n",
                        readGuest32(rdram, 0x004D5540u),
                        readGuest32(rdram, 0x004D5544u),
                        readGuest32(rdram, 0x004D5548u),
                        readGuest32(rdram, 0x004D554Cu));
            std::fflush(stdout);
        }
        ::sub_0020E980_0x20e980(rdram, ctx, runtime);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-diag] sub_0020E980 EXIT: pc=0x%08X ra=0x%08X sp=0x%08X\n", ctx->pc, getRegU32(ctx, 31), getRegU32(ctx, 29));
            std::fflush(stdout);
        }
    }

    // 0x0015B678: TicksToSeconds conversion helper
    // Inputs: $a0 = lastCount, $a1 = currentCount
    // Output: $f0 = (float)(currentCount - lastCount) * 3.3890001e-6f (delta in frame pacing units)
    void override_sub_0015B678(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t last_count = getRegU32(ctx, 4);    // $a0
        uint32_t current_count = getRegU32(ctx, 5); // $a1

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
            std::printf("[nfsmw-timer] TicksToSeconds: last=0x%08X curr=0x%08X delta=%u dt=%.5f\n",
                        last_count, current_count, delta_ticks, dt);
            std::fflush(stdout);
        }

        ctx->pc = getRegU32(ctx, 31); // return via $ra
    }

    // 0x0015B650: GetElapsedTime(lastCount in $a0) -> calls 0x0015B678 with $a1 = cop0_count
    void override_sub_0015B650(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        setRegU32(ctx, 5, ctx->cop0_count); // $a1 = Count
        override_sub_0015B678(rdram, ctx, runtime);
    }

    // 0x002088A8: GS VSync wait and display frame buffer flip
    void override_sub_002088A8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t callerRa = getRegU32(ctx, 31);

        // Execute GS display setup/flip via sub_002086D8 and sub_002086F4
        setRegU32(ctx, 31, 0x002088D8u);
        ::sub_002086D8_0x2086d8(rdram, ctx, runtime);
        ::sub_002086F4_0x2086f4(rdram, ctx, runtime);

        // Advance VBLANK counter
        const uint32_t vblank = readGuest32(rdram, 0x0054B8ECu) + 1;
        writeGuest32(rdram, 0x0054B8ECu, vblank);

        // Clear flip pending flags
        writeGuest32(rdram, 0x0054ED90u, 0);
        writeGuest32(rdram, 0x0054ED94u, 0);

        // Update VBLANK timestamp and state (sub_002085A4)
        writeGuest32(rdram, 0x00552B38u, ctx->cop0_count);
        writeGuest32(rdram, 0x0054B8F8u, 0);
        writeGuest32(rdram, 0x0054ED7Cu, readGuest32(rdram, 0x0054ED80u));
        writeGuest32(rdram, 0x0054ED80u, 0);
        writeGuest32(rdram, 0x0054ED84u, readGuest32(rdram, 0x0054ED88u));
        writeGuest32(rdram, 0x0054ED88u, 0);

        static uint32_t s_vsyncCount = 0;
        if ((s_vsyncCount++ <= 20) || (s_vsyncCount % 60 == 0)) {
            std::printf("[nfsmw-vsync] sub_002088A8 flip #%u: vblank=%u, ra=0x%08X\n",
                        s_vsyncCount, vblank, callerRa);
            std::fflush(stdout);
        }

        ctx->pc = callerRa;
    }

    // 0x002082E0: WaitForVBlank
    void override_sub_002082E0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t callerRa = getRegU32(ctx, 31);

        // Advance VBLANK counter
        const uint32_t vblank = readGuest32(rdram, 0x0054B8ECu) + 1;
        writeGuest32(rdram, 0x0054B8ECu, vblank);

        // Update VBLANK timestamp
        writeGuest32(rdram, 0x00552B38u, ctx->cop0_count);
        writeGuest32(rdram, 0x0054B8F8u, 0);

        ctx->pc = callerRa;
    }
}

// Forward declaration of recompiled functions in global namespace
void sub_00313490_0x313490(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0048E138_0x48e138(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0038D1A0_0x38d1a0(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0038D200_0x38d200(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0048E298_0x48e298(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00162AA8_0x162aa8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00243B90_0x243b90(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00317EF8_0x317ef8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00243560_0x243560(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_001FE000_0x1fe000(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_001FE00C_0x1fe00c(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0020B2E8_0x20b2e8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_00161F70_0x161f70(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_002932D8_0x2932d8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_0029C1A8_0x29c1a8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_002A1FF8_0x2a1ff8(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);
void sub_002A2008_0x2a2008(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime);

namespace nfsmw
{
    // 0x00313490: Engine main frame update and render dispatcher
    void override_sub_00313490(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        static uint32_t s_frameCounter = 0;
        s_frameCounter++;
        if ((s_frameCounter <= 20) || (s_frameCounter % 60 == 0)) {
            std::printf("[nfsmw-frame] *** Frame #%u running *** (dt=%.5f, count=0x%08X)\n",
                        s_frameCounter, ctx->f[0], ctx->cop0_count);
            std::fflush(stdout);
        }
        ::sub_00313490_0x313490(rdram, ctx, runtime);
    }

    // 0x0048EF10: SoundDriverSetup / RegisterDevice
    void override_sub_0048EF10(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t src = getRegU32(ctx, 4); // $a0 (config struct pointer)
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t dst = 0x005A6E88u;

        static const uint32_t s_defaultDriverConfig[20] = {
            0x00000050, 0x00000000, 0x00000008, 0x00000080,
            0x00000002, 0x00000400, 0x00000004, 0x00002000,
            0x00000000, 0x00000000, 0x00008000, 0x00000080,
            0x00000000, 0x00000000, 0x0050B860, 0x00000400,
            0x00001505, 0x00000000, 0x00000000, 0x00000003
        };

        uint32_t size = readGuest32(rdram, src);
        if (size != 0x50u) {
            for (int i = 0; i < 20; ++i) {
                writeGuest32(rdram, src + (i * 4), s_defaultDriverConfig[i]);
                writeGuest32(rdram, dst + (i * 4), s_defaultDriverConfig[i]);
            }
        } else {
            std::memcpy(rdram + (dst & 0x01FFFFFFu), rdram + (src & 0x01FFFFFFu), 80);
        }

        // Ensure driver pointer at offset 4 (0x005A6E8C) is valid
        uint32_t drv = readGuest32(rdram, dst + 4);
        if (!isValidGuestPtr(drv)) {
            drv = readGuest32(rdram, 0x0053BF54u);
            if (!isValidGuestPtr(drv)) drv = 0x005396E0u;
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
            std::printf("[nfsmw-override] sub_0048EF10 (SoundDriverSetup): configured 0x5A6E88, active=0x%08X (ra=0x%08X)\n",
                        readGuest32(rdram, src + 44), ra);
            std::fflush(stdout);
        }

        setReturnU32(ctx, 1u); // success
        ctx->pc = ra;
    }

    // 0x0048EEB8: GetSoundDriverConfig
    void override_sub_0048EEB8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t dst = getRegU32(ctx, 4); // $a0 (destination buffer)
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t src = 0x005A6E88u;

        std::memcpy(rdram + (dst & 0x01FFFFFFu), rdram + (src & 0x01FFFFFFu), 80);

        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0048EEB8 (GetSoundDriverConfig): copied 80 bytes to 0x%08X (ra=0x%08X)\n",
                        dst, ra);
            std::fflush(stdout);
        }

        setReturnU32(ctx, 1u);
        ctx->pc = ra;
    }

    // 0x0048D130: SoundDeviceInit / DeviceManagerInit
    void override_sub_0048D130(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t dev = 0x005D6000u;

        // Zero out the sound device state structure (1024 bytes)
        std::memset(rdram + (dev & 0x01FFFFFFu), 0, 0x400);

        // Setup internal buffer pointers expected by NFS path handling & streaming
        writeGuest32(rdram, dev + 0x64u, dev + 0x78u);  // field_64 -> device name prefix buffer
        writeGuest32(rdram, dev + 0x68u, dev + 0x80u);  // field_68 -> canonical path buffer
        writeGuest32(rdram, dev + 0x6Cu, dev + 0x480u);
        writeGuest32(rdram, dev + 0x70u, dev + 0x500u);
        writeGuest32(rdram, dev + 0x74u, dev + 0x580u);

        // Ensure string buffers are clean null-terminated
        rdram[(dev + 0x78u) & 0x01FFFFFFu] = '\0';
        rdram[(dev + 0x80u) & 0x01FFFFFFu] = '\0';
        rdram[(dev + 0x81u) & 0x01FFFFFFu] = '\0';

        // Publish device pointer into device table globals
        writeGuest32(rdram, 0x005CBDDCu, dev);
        writeGuest32(rdram, 0x005A6E78u, dev);
        writeGuest32(rdram, 0x005A6E80u, 1u); // Device initialized status flag

        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0048D130 (SoundDeviceInit): initialized dev=0x%08X (ra=0x%08X)\n", dev, ra);
            std::fflush(stdout);
        }
        setReturnU32(ctx, 1u);
        ctx->pc = ra;
    }

    // 0x0048DDE8: RealFile::GetInfoFastByName(name, flags, outLocation, outSize)
    void override_sub_0048DDE8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t namePtr = getRegU32(ctx, 4);
        const uint32_t flags = getRegU32(ctx, 5);
        const uint32_t outInfo = getRegU32(ctx, 6);
        const uint32_t outHandle = getRegU32(ctx, 7);
        const uint32_t ra = getRegU32(ctx, 31);

        char nameBuf[128] = {0};
        if (isValidGuestPtr(namePtr)) {
            for (size_t i = 0; i < sizeof(nameBuf) - 1; ++i) {
                char c = static_cast<char>(rdram[(namePtr + i) & 0x01FFFFFFu]);
                if (!c) break;
                nameBuf[i] = (c >= 32 && c <= 126) ? c : '?';
            }
        }

        // Normalize path: strip prefix, convert to lowercase and '/' slashes
        char normBuf[128] = {0};
        size_t n = 0;
        const char* p = nameBuf;
        if (std::strncmp(p, "cdrom0:", 7) == 0 || std::strncmp(p, "cdrom1:", 7) == 0) p += 7;
        else if (std::strncmp(p, "cdrom:", 6) == 0) p += 6;
        while (*p == '\\' || *p == '/') p++;
        for (; *p && n < sizeof(normBuf) - 1; ++p) {
            char c = *p;
            if (c == '\\') c = '/';
            else if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32);
            normBuf[n++] = c;
        }

        // Look up against known disc layout catalog
        uint64_t loc = 0;
        uint64_t size = 0;
        bool found = false;

        struct KnownDiscFile {
            const char* path;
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
            {"nfs/movies/psa.tgz", 2002161, 3350438ull}
        };

        for (const auto& f : s_discFiles) {
            if (std::strcmp(normBuf, f.path) == 0) {
                loc = static_cast<uint64_t>(f.lbn) * 2048ull;
                size = f.bytes;
                found = true;
                break;
            }
        }

        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-file] RealFile::GetInfoFastByName('%s', flags=0x%08X) -> found=%d, loc=%llu, size=%llu (ra=0x%08X)\n",
                        nameBuf, flags, found ? 1 : 0, static_cast<unsigned long long>(loc), static_cast<unsigned long long>(size), ra);
            std::fflush(stdout);
        }

        if (found) {
            if (isValidGuestPtr(outInfo)) {
                writeGuest64(rdram, outInfo, loc);
            }
            if (isValidGuestPtr(outHandle)) {
                writeGuest64(rdram, outHandle, size);
            }
            setReturnU32(ctx, 1u);
        } else {
            if (isValidGuestPtr(outInfo)) {
                writeGuest64(rdram, outInfo, 0ull);
            }
            if (isValidGuestPtr(outHandle)) {
                writeGuest64(rdram, outHandle, 0ull);
            }
            setReturnU32(ctx, 0u);
        }
        ctx->pc = ra;
    }

    // 0x0048E138: DevicePathFormat (diagnostics and dispatch wrapper)
    void override_sub_0048E138(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t strAddr = getRegU32(ctx, 4);
        const uint32_t mode = getRegU32(ctx, 5);
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t sp = getRegU32(ctx, 29);
        if (std::getenv("NFSMW_DIAG")) {
            const char* str = isValidGuestPtr(strAddr) ? reinterpret_cast<const char*>(rdram + (strAddr & 0x01FFFFFFu)) : "<invalid>";
            std::printf("[nfsmw-override] sub_0048E138 (DevicePathFormat): prefix='%s' (0x%08X), mode=%u (sp=0x%08X, ra=0x%08X)\n",
                        str, strAddr, mode, sp, ra);
            std::fflush(stdout);
        }
        ::sub_0048E138_0x48e138(rdram, ctx, runtime);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0048E138 completed -> target pc=0x%08X, ra=0x%08X, sp=0x%08X\n",
                        ctx->pc, getRegU32(ctx, 31), getRegU32(ctx, 29));
            std::fflush(stdout);
        }
    }

    // 0x0048C570: IopRpcDispatch
    void override_sub_0048C570(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0048C570 (IopRpcDispatch, a0=0x%08X) intercepted -> returning 0 (ra=0x%08X)\n",
                        a0, ra);
            std::fflush(stdout);
        }
        setReturnS32(ctx, 0); // success
        ctx->pc = ra;
    }

    // Safe stub for null or uninitialized function pointers called via JALR
    void stub_null_call(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t sp = getRegU32(ctx, 29);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] Safe null/uninitialized call intercepted (target=0x%08X, ra=0x%08X, sp=0x%08X), returning 0.\n",
                        ctx->pc, ra, sp);
            if (isValidGuestPtr(sp)) {
                std::printf("[nfsmw-override] Stack dump around sp=0x%08X:\n", sp);
                for (uint32_t off = 0; off < 0x80; off += 16) {
                    std::printf("  +0x%02X: %08X %08X %08X %08X\n",
                                off,
                                readGuest32(rdram, sp + off),
                                readGuest32(rdram, sp + off + 4),
                                readGuest32(rdram, sp + off + 8),
                                readGuest32(rdram, sp + off + 12));
                }
            }
            std::fflush(stdout);
        }

        // If called from Timer 2 IRQ handler (sub_0049AE78 at 0x0049AFA8) where a freed node was encountered:
        if (ra == 0x0049AFA8u) {
            if (std::getenv("NFSMW_DIAG")) {
                std::printf("[nfsmw-override] Resetting corrupted Timer 2 head (0x005A8530) to NULL.\n");
            }
            writeGuest32(rdram, 0x005A8530u, 0u);
        }
        // If called from SIF interrupt handler dispatcher (sub_0049B8E0 at 0x0049B958):
        else if (ra == 0x0049B958u) {
            writeGuest32(rdram, 0x005A8538u, 0u);
            writeGuest32(rdram, 0x005A853Cu, 0u);
        }

        setReturnU32(ctx, 0u);
        ctx->pc = (isValidGuestPtr(ra) && ra != 0xEEEEEEEEu) ? ra : 0u;
    }

    // 0x001618B8: Diagnostic memory pool allocation dump (MemoryPool::Dump)
    // Bypassed to prevent tens of seconds of string formatting and infinite loops on cyclic/uninitialized lists.
    void override_sub_001618B8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t pool = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_001618B8 (MemoryPool::Dump) bypassed for pool=0x%08X (ra=0x%08X)\n", pool, ra);
            std::fflush(stdout);
        }
        setReturnU32(ctx, 1u);
        ctx->pc = ra;
    }

    // Fallthrough bridge functions
    // 0x0015BA50 / 0x0015BA54: lui $v0, 84 and call 0x00538720 callback safely
    void override_sub_0015BA50(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t callback = readGuest32(rdram, 0x00538720u);
        const uint32_t ra = getRegU32(ctx, 31);
        if (callback != 0u && callback != 0xEEEEEEEEu && callback != 0x43434343u && (callback >= 0x00100000u && callback < 0x005ABEDCu)) {
            ctx->pc = callback;
            runtime->dispatchGuestBranch(rdram, ctx, callback, 0x0015BA64u, 0x0015BA6Cu, PS2Runtime::GuestBranchKind::IndirectCall, "JALR");
        }
        ctx->pc = ra;
    }

    // 0x0015BAB0: lui $v0, 84, mtc1 $zero, $f1, lwc1 $f0, -0x78C8($v0) and fallthrough into sub_0015BABC
    void override_sub_0015BAB0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)84 << 16));
        uint32_t bitsZero = 0;
        std::memcpy(&ctx->f[1], &bitsZero, sizeof(bitsZero));
        uint32_t bitsF0 = readGuest32(rdram, 0x00538738u);
        float f0;
        std::memcpy(&f0, &bitsF0, sizeof(f0));
        ctx->f[0] = f0;
        ctx->pc = 0x0015BABCu;
        ::sub_0015BABC_0x15babc(rdram, ctx, runtime);
    }

    // 0x0015E070 / 0x0015E08C: EA fast 128-bit SIMD memset(dest=$a0, val=$a1, size=$a2)
    void override_fast_memset(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t ptr = getRegU32(ctx, 4);
        const uint32_t val = getRegU32(ctx, 5);
        const uint32_t size = getRegU32(ctx, 6);
        const uint32_t ra = getRegU32(ctx, 31);

        if (ptr != 0u && size > 0u && size <= 0x02000000u) {
            const uint32_t ptrOff = ptr & 0x01FFFFFFu;
            if (ptrOff + size <= 0x02000000u) {
                // Protect read-only data
                if ((ptrOff >= 0x004C2480u && ptrOff < 0x00510680u) ||
                    ((ptrOff + size) > 0x004C2480u && ptrOff < 0x00510680u)) {
                    std::printf("[CRITICAL-MEMSET] Blocked write to .rodata: ptr=0x%08X size=0x%08X val=0x%02X ra=0x%08X\n",
                                ptr, size, val & 0xFFu, ra);
                    std::fflush(stdout);
                } else {
                    std::memset(rdram + ptrOff, static_cast<int>(val & 0xFFu), size);
                }
            }
        }
        setReturnU32(ctx, ptr);
        ctx->pc = ra;
    }

    // 0x0015BB60: lui $v0, 84, lwc1 $f0, mtc1 $zero, $f1 and fallthrough into sub_0015BB6C
    void override_sub_0015BB60(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)84 << 16));
        uint32_t bits = GPR_U32(ctx, 0);
        std::memcpy(&ctx->f[1], &bits, sizeof(bits));
        uint32_t fbits = readGuest32(rdram, 0x00538738u);
        float f;
        std::memcpy(&f, &fbits, sizeof(f));
        ctx->f[0] = f;
        ctx->pc = 0x0015BB6Cu;
        ::sub_0015BB6C_0x15bb6c(rdram, ctx, runtime);
    }

    // 0x00201B58: lui $v0, 85 and fallthrough into sub_00201B5C
    void override_sub_00201B58(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)85 << 16));
        ctx->pc = 0x00201B5Cu;
        ::sub_00201B5C_0x201b5c(rdram, ctx, runtime);
    }

    // 0x001A5F98: lui $v0, 84, lui $a0, 84, lw $a2, -0x8($a0) and fallthrough into sub_001A5FA4
    void override_sub_001A5F98(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 2, (int32_t)((uint32_t)84 << 16));
        SET_GPR_S32(ctx, 4, (int32_t)((uint32_t)84 << 16));
        SET_GPR_S32(ctx, 6, (int32_t)readGuest32(rdram, 0x0053FFF8u));
        ctx->pc = 0x001A5FA4u;
        ::sub_001A5FA4_0x1a5fa4(rdram, ctx, runtime);
    }

    // 0x00385F30: lui $a2, 88 and fallthrough into sub_00385F34
    void override_sub_00385F30(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 6, (int32_t)((uint32_t)88 << 16));
        ctx->pc = 0x00385F34u;
        ::sub_00385F34_0x385f34(rdram, ctx, runtime);
    }

    // 0x00385450: lui $v1, 88 and fallthrough into sub_00385454
    void override_sub_00385450(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 3, (int32_t)((uint32_t)88 << 16));
        ctx->pc = 0x00385454u;
        ::sub_00385454_0x385454(rdram, ctx, runtime);
    }

    // 0x00497140: daddu $v0, $a2, $zero; daddu $v1, $a3, $zero; daddu $t3, $t0, $zero; fallthrough into sub_0049714C
    void override_sub_00497140(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_U64(ctx, 2, GPR_U64(ctx, 6));  // $v0 = $a2
        SET_GPR_U64(ctx, 3, GPR_U64(ctx, 7));  // $v1 = $a3
        SET_GPR_U64(ctx, 11, GPR_U64(ctx, 8)); // $t3 = $t0
        ctx->pc = 0x0049714Cu;
        ::sub_0049714C_0x49714c(rdram, ctx, runtime);
    }

    // 0x004973B8: SIF RPC Bind & Channel Init / Screen Context Table Setup
    void override_sub_004973B8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        std::printf("[nfsmw-override] sub_004973B8 (Display/SIF Init) intercepted -> initializing tables (ra=0x%08X)\n", ra);
        std::fflush(stdout);

        // 1. Initialize dispatch tables (sub_00496C70)
        writeGuest32(rdram, 0x005A74D8u, 1u);
        writeGuest32(rdram, 0x005CDF18u, 0x205CDE40u);
        writeGuest32(rdram, 0x005CDF1Cu, 0x205CDEC0u);
        writeGuest32(rdram, 0x005CDF20u, 0u);
        writeGuest32(rdram, 0x005CDF24u, 0x005CDF40u); // table base (32 entries * 12 bytes = 384 bytes)
        writeGuest32(rdram, 0x005CDF28u, 0x20u);       // 32 entries max
        writeGuest32(rdram, 0x005CDF2Cu, 0u);
        writeGuest32(rdram, 0x005CDF30u, 0u);
        writeGuest32(rdram, 0x005CDF34u, 0x005CE0C0u);

        // Clear command dispatch table at 0x005CDF40 (32 * 12 = 384 bytes = 0x180)
        std::memset(rdram + 0x005CDF40u, 0, 384);

        // Clear ready flags at 0x005CE0C0 .. 0x005CE140 (128 bytes)
        std::memset(rdram + 0x005CE0C0u, 0, 128);

        // 2. Initialize Display Context Manager struct at 0x005CF940
        writeGuest32(rdram, 0x005CF940u, 1u);          // count / init flag
        writeGuest32(rdram, 0x005CF944u, 0x205CE140u); // context slot array pointer (uncached kseg1)
        writeGuest32(rdram, 0x005CF948u, 0x20u);       // max_count (32 slots)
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
    void override_sub_00497BC8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t a0 = GPR_U32(ctx, 4); // client struct (e.g. 0x005D10C0 or 0x005D5740)
        const uint32_t a1 = GPR_U32(ctx, 5); // mode / flags (e.g. 255 or 12)
        const uint32_t a2 = GPR_U32(ctx, 6);
        const uint32_t a3 = GPR_U32(ctx, 7); // display context (e.g. 0x005CF980 or 0x00515780)
        const uint32_t t0 = GPR_U32(ctx, 8); // height (e.g. 8 or 576)
        const uint32_t t1 = GPR_U32(ctx, 9); // param (e.g. 0x005D0600 or 0x00515780)
        const uint32_t t2 = GPR_U32(ctx, 10); // height (e.g. 8 or 576)
        const uint32_t t3 = GPR_U32(ctx, 11);
        const uint32_t gp = GPR_U32(ctx, 28);
        const uint32_t sp = GPR_U32(ctx, 29);
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t caller_ra = (sp < 0x01FFFFE0u) ? readGuest32(rdram, sp + 0x20) : 0u;

        static uint32_t s_bc8Count = 0;
        ++s_bc8Count;
        if (s_bc8Count <= 15 || (s_bc8Count % 60) == 0) {
            std::printf("[nfsmw-override] sub_00497BC8 #%u ENTER: a0=0x%08X a1=%u a2=0x%08X a3=0x%08X t0=%u t1=0x%08X t2=%u ra=0x%08X caller_ra=0x%08X sp=0x%08X\n",
                        s_bc8Count, a0, a1, a2, a3, t0, t1, t2, ra, caller_ra, sp);
            std::fflush(stdout);
        }

        // 1. Allocate a display context slot from the 32-slot pool at 0x005CE140
        uint32_t allocatedSlot = 0;
        uint32_t slotId = 0;
        const uint32_t poolBase = 0x005CE140u;
        for (uint32_t i = 0; i < 32; ++i) {
            uint32_t slot = poolBase + i * 64;
            uint32_t flags = readGuest32(rdram, slot + 0x10);
            if ((flags & 1u) == 0u) {
                // Found free slot! Mark allocated (bit 2 set = valid, bit 0 clear = completed)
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
                writeGuest32(rdram, allocatedSlot + 0x34u, readGuest32(rdram, a0 + 0x24u));
            }
        }

        // 4. Ensure display sync magic word 0x010B2500 is set on a3
        if (isValidGuestPtr(a3)) {
            writeGuest32(rdram, a3 + 0x04u, 0x010B2500u);
        }
        writeGuest32(rdram, 0x00515784u, 0x010B2500u);

        // 5. Return success (0) to satisfy sub_004A5344 assert check
        if (s_bc8Count <= 15 || (s_bc8Count % 60) == 0) {
            std::printf("[nfsmw-override] sub_00497BC8 #%u EXIT: slot=0x%08X (id=%u) -> returning 0\n",
                        s_bc8Count, allocatedSlot, slotId);
            std::fflush(stdout);
        }

        setReturnS32(ctx, 0);
        ctx->pc = ra;
    }

    // 0x00497DC0: Check if Display Context Slot is Busy
    void override_sub_00497DC0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram;
        (void)runtime;
        // On native PC port, display swaps and RPC commands are synchronous and immediate.
        // Return 0 (not busy) so caller (sub_004A5E00) never stalls.
        setReturnS32(ctx, 0);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x001CA600: obj->field_0xC = a1 (C++ setter / vtable method)
    void override_sub_001CA600(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t obj = GPR_U32(ctx, 4); // $a0
        const uint32_t val = GPR_U32(ctx, 5); // $a1
        const uint32_t ra  = getRegU32(ctx, 31);
        writeGuest32(rdram, obj + 0xCu, val);
        ctx->pc = ra;
    }

    // 0x00162A50: obj->refCount++ (AddRef, returns new refCount in $v0)
    void override_sub_00162A50(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t obj = GPR_U32(ctx, 4); // $a0
        const uint32_t val = readGuest32(rdram, obj + 4u) + 1u;
        writeGuest32(rdram, obj + 4u, val);
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(val)); // $v0
        const uint32_t ra = getRegU32(ctx, 31);
        ctx->pc = ra;
    }

    // 0x0043FE6C: obj->field_0x1C > 0 ? 1 : 0
    void override_sub_0043FE6C(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t obj = GPR_U32(ctx, 4);
        const uint32_t val = readGuest32(rdram, obj + 28u);
        SET_GPR_S32(ctx, 2, val > 0u ? 1 : 0);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x0043FE78: return obj + 0xDEC
    void override_sub_0043FE78(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t obj = GPR_U32(ctx, 4);
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(obj + 0xDECu));
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x0043FE80: return *(uint32_t*)0x00506268 (Global music/audio mgr ptr)
    void override_sub_0043FE80(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t val = readGuest32(rdram, 0x00506268u);
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(val));
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x0043FE90: return obj + 0xEE0
    void override_sub_0043FE90(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t obj = GPR_U32(ctx, 4);
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(obj + 0xEE0u));
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x00242F98: Prologue prefix (lui $v0, 0x57) falling into sub_00242F9C
    void override_sub_00242F98(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 2, static_cast<int32_t>((uint32_t)0x57 << 16)); // lui $v0, 0x57
        ctx->pc = 0x00242F9Cu;
        sub_00242F9C_0x242f9c(rdram, ctx, runtime);
    }

    // 0x002A1718: Jump thunk (j 0x00293288)
    void override_sub_002A1718(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        ctx->pc = 0x00293288u;
        sub_00293288_0x293288(rdram, ctx, runtime);
    }

    // 0x00462E20: Event / Tick callback dispatcher & VBLANK tick progress
    void override_sub_00462E20(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        // Advance the hardware tick / VBLANK counter at 0x005BEE80
        const uint32_t currentTicks = readGuest32(rdram, 0x005BEE80u);
        writeGuest32(rdram, 0x005BEE80u, currentTicks + 1u);

        // Execute original callback loop
        ::sub_00462E20_0x462e20(rdram, ctx, runtime);
    }

    // 0x004BA9E0 / 0x004BA9FC: GCC MIPS 64-bit integer division (__divdi3)
    void override_divdi3(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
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
    void override_moddi3(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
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
    void override_sub_00162258(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t size = getRegU32(ctx, 4);      // $a0
        const uint32_t namePtr = getRegU32(ctx, 5);   // $a1
        uint32_t align = getRegU32(ctx, 6);           // $a2
        const uint32_t poolIdx = getRegU32(ctx, 7);   // $a3
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t sp = getRegU32(ctx, 29);

        const char* tag = "(anonymous)";
        if (isValidGuestPtr(namePtr)) {
            tag = reinterpret_cast<const char*>(rdram + (namePtr & 0x01FFFFFFu));
        }

        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] MemoryPool::Allocate(size=0x%08X/%u, align=%u, pool=%u, tag='%s', ra=0x%08X, sp=0x%08X)\n",
                        size, size, align, poolIdx, tag, ra, sp);
            std::fflush(stdout);
        }

        // Validate size: reject negative (as signed) or larger than 30MB
        if (size > 0x01E00000u) {
            std::printf("[CRITICAL-OOM] MemoryPool::Allocate rejected invalid huge size=0x%08X (tag='%s', ra=0x%08X, sp=0x%08X)\n",
                        size, tag, ra, sp);
            if (isValidGuestPtr(sp)) {
                std::printf("[CRITICAL-OOM] Caller stack dump around sp=0x%08X:\n", sp);
                for (uint32_t off = 0; off < 0x80; off += 16) {
                    std::printf("  +0x%02X: %08X %08X %08X %08X\n",
                                off,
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

        if (align < 16u) {
            align = 16u;
        } else {
            uint32_t p = 16u;
            while (p < align && p < 4096u) {
                p <<= 1;
            }
            align = p;
        }

        const uint32_t allocSize = (size + 15u) & ~15u;

        // 1. Try to find a fitting block in s_guestFreeChunks
        uint32_t allocatedPtr = 0u;
        for (auto chunkIt = s_guestFreeChunks.begin(); chunkIt != s_guestFreeChunks.end(); ++chunkIt) {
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
                    [](const GuestFreeChunk& a, const GuestFreeChunk& b) {
                        return a.addr < b.addr;
                    });
                break;
            }
        }

        // 2. If no free chunk fit, allocate from bump pointer
        if (allocatedPtr == 0u) {
            const uint32_t alignedCur = (s_guestHeapCur + (align - 1u)) & ~(align - 1u);
            if (alignedCur > s_guestHeapEnd || allocSize > (s_guestHeapEnd - alignedCur)) {
                std::printf("[CRITICAL-OOM] Guest heap exhausted in MemoryPool::Allocate! cur=0x%08X need=0x%08X end=0x%08X (freeChunks=%zu, ra=0x%08X)\n",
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
        std::memset(rdram + (allocatedPtr & 0x01FFFFFFu), 0, allocSize);

        setReturnU32(ctx, allocatedPtr);
        ctx->pc = ra;
    }

    // 0x00162230: MemoryPool::AllocateSimple(size, poolIdx)
    void override_sub_00162230(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_U64(ctx, 7, GPR_U64(ctx, 5)); // $a3 = $a1 (poolIdx)
        SET_GPR_U64(ctx, 5, 0u);              // $a1 = 0 (name)
        SET_GPR_U64(ctx, 6, 16u);             // $a2 = 16 (align)
        override_sub_00162258(rdram, ctx, runtime);
    }

    // 0x00162500: MemoryPool::Free(ptr)
    void override_sub_00162500(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t ptr = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_00162500 (MemoryPool::Free, ptr=0x%08X, ra=0x%08X)\n", ptr, ra);
            std::fflush(stdout);
        }
        auto it = s_guestAllocSizes.find(ptr);
        if (it != s_guestAllocSizes.end()) {
            const uint32_t bsize = it->second;
            s_guestAllocSizes.erase(it);

            if (ptr + bsize == s_guestHeapCur) {
                s_guestHeapCur = ptr;
                // Merge any trailing free chunks at the top of the heap
                while (!s_guestFreeChunks.empty()) {
                    auto& last = s_guestFreeChunks.back();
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
                auto insIt = std::lower_bound(s_guestFreeChunks.begin(), s_guestFreeChunks.end(), chunk,
                    [](const GuestFreeChunk& a, const GuestFreeChunk& b) {
                        return a.addr < b.addr;
                    });
                
                // Try merge with previous
                if (insIt != s_guestFreeChunks.begin() && (insIt - 1)->addr + (insIt - 1)->size == chunk.addr) {
                    (insIt - 1)->size += chunk.size;
                    // Check if can also merge with next
                    if (insIt != s_guestFreeChunks.end() && (insIt - 1)->addr + (insIt - 1)->size == insIt->addr) {
                        (insIt - 1)->size += insIt->size;
                        s_guestFreeChunks.erase(insIt);
                    }
                } else if (insIt != s_guestFreeChunks.end() && chunk.addr + chunk.size == insIt->addr) {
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
    void override_sub_00162770(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        // Return 16 MB free
        setReturnU32(ctx, 16 * 1024 * 1024);
        ctx->pc = ra;
    }

    // 0x0018CF30: Global allocator wrapper (loaded from 0x0053DA18)
    void override_sub_0018CF30(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t size = getRegU32(ctx, 4);
        const uint32_t callerRa = getRegU32(ctx, 31);
        repairJumpTables(rdram);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0018CF30 (AllocWrapper, size=%u/0x%X, ra=0x%08X)\n",
                        size, size, callerRa);
            std::fflush(stdout);
        }
        // $a1 = pool 0 (default simple allocate)
        SET_GPR_U64(ctx, 5, 0u);
        override_sub_00162230(rdram, ctx, runtime);
        repairJumpTables(rdram);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0018CF30 allocated ptr=0x%08X (size=%u, callerRa=0x%08X, pc=0x%08X)\n",
                        getRegU32(ctx, 2), size, callerRa, ctx->pc);
            std::fflush(stdout);
        }
    }

    // 0x0018CF58: Global free wrapper (loaded from 0x0053DA1C)
    void override_sub_0018CF58(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t ptr = getRegU32(ctx, 4);
        const uint32_t callerRa = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0018CF58 (FreeWrapper, ptr=0x%08X, ra=0x%08X)\n",
                        ptr, callerRa);
            std::fflush(stdout);
        }
        override_sub_00162500(rdram, ctx, runtime);
    }

    // 0x00146CD0: Free callback adapter registered by sub_00146CE0 -> MemoryPool::Free
    void override_sub_00146CD0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        override_sub_00162500(rdram, ctx, runtime);
    }

    // 0x00162A48: Virtual deallocator wrapper (move $a0, $a1; j MemoryPool::Free)
    void override_sub_00162A48(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_U64(ctx, 4, GPR_U64(ctx, 5));
        override_sub_00162500(rdram, ctx, runtime);
    }

    // 0x00327D50: Small block vs Heap allocation bridge (missing entry point in funcmap)
    void override_sub_00327D50(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t a1 = GPR_U32(ctx, 5);
        const uint32_t a2 = GPR_U32(ctx, 6);
        if (a2 < 1025u) {
            SET_GPR_U64(ctx, 2, 1);
            setRegU32(ctx, 4, 0x005738B8u);
            ctx->pc = 0x2A3C70u;
            ::sub_002A3C70_0x2a3c70(rdram, ctx, runtime);
        } else {
            SET_GPR_U64(ctx, 2, 0);
            setRegU32(ctx, 4, a1);
            ctx->pc = 0x162500u;
            override_sub_00162500(rdram, ctx, runtime);
        }
    }

    // 0x004902D0: INTC Timer 0 Alarm Callback Dispatcher
    void override_sub_004902D0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        static uint32_t s_timerCount = 0;
        if (s_timerCount < 5) {
            std::printf("[nfsmw-timer] sub_004902D0 count=%u! Table at 0x005A7038:\n", s_timerCount);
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
                std::printf("[nfsmw-timer] WARNING: clearing invalid callback [%u] = 0x%08X\n", i, entry);
                writeGuest32(rdram, 0x005A7038u + i * 4, 0);
            }
        }
        ::sub_004902D0_0x4902d0(rdram, ctx, runtime);
    }

    // 0x004A8558: CRT exit(code)
    void override_sub_004A8558(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t code = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t sp = getRegU32(ctx, 29);
        std::printf("[nfsmw-exit] *** exit(code=%u) CALLED! *** ra=0x%08X sp=0x%08X\n", code, ra, sp);
        if (sp >= 0x00100000u && sp < 0x02000000u) {
            std::printf("[nfsmw-exit] Stack frames:\n");
            for (uint32_t i = 0; i < 48; ++i) {
                uint32_t val = 0;
                std::memcpy(&val, rdram + sp + (i * 4), 4);
                if (val >= 0x00100000u && val < 0x005D0000u) {
                    std::printf("  [sp+0x%03X] = 0x%08X\n", i * 4, val);
                }
            }
        }
        std::fflush(stdout);
        ::sub_004A8558_0x4a8558(rdram, ctx, runtime);
    }

    // 0x002DC658: Lua panic/throw
    void override_sub_002DC658(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t luaState = getRegU32(ctx, 4);
        const uint32_t errCode = getRegU32(ctx, 5);
        const uint32_t ra = getRegU32(ctx, 31);
        std::printf("[nfsmw-lua] *** luaD_throw: state=0x%08X errCode=%d ra=0x%08X ***\n", luaState, errCode, ra);
        std::fflush(stdout);
        ::sub_002DC658_0x2dc658(rdram, ctx, runtime);
    }

    // 0x00313650: EA Engine main(argc, argv)
    void override_sub_00313650(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        // Enforce clean argc / argv and zero at 0x005B9F80
        uint32_t zero = 0;
        std::memcpy(rdram + 0x005B9F80u, &zero, 4);
        setRegU32(ctx, 4, 0u);
        const uint32_t argv = getRegU32(ctx, 5);
        const uint32_t ra = getRegU32(ctx, 31);
        std::printf("[nfsmw-main] sub_00313650 (main) ENTER: argc=0 argv=0x%08X ra=0x%08X\n", argv, ra);
        std::fflush(stdout);
        ::sub_00313650_0x313650(rdram, ctx, runtime);
        std::printf("[nfsmw-main] sub_00313650 (main) RETURNED: v0=0x%08X pc=0x%08X ra=0x%08X\n",
                    getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 31));
        std::fflush(stdout);
    }

    // 0x00312D78: InitEngine / Game systems
    void override_sub_00312D78(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        setRegU32(ctx, 4, 0u); // argc = 0
        setRegU32(ctx, 5, 0u); // argv = NULL
        std::printf("[nfsmw-init] sub_00312D78 (InitEngine) ENTER: ra=0x%08X\n", getRegU32(ctx, 31));
        std::fflush(stdout);
        ::sub_00312D78_0x312d78(rdram, ctx, runtime);
        std::printf("[nfsmw-init] sub_00312D78 (InitEngine) FINISHED: v0=0x%08X pc=0x%08X ra=0x%08X\n",
                    getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 31));
        std::fflush(stdout);
    }

    // 0x00385FF0: EA Engine CommandLine / System Init
    void override_sub_00385FF0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        // Enforce clean argc = 0 so engine does not iterate uninitialized argv
        setRegU32(ctx, 4, 0u);
        setRegU32(ctx, 5, 0u);
        std::printf("[nfsmw-init] sub_00385FF0 (CommandLine/System Init) ENTER: ra=0x%08X\n", getRegU32(ctx, 31));
        std::fflush(stdout);
        ::sub_00385FF0_0x385ff0(rdram, ctx, runtime);
        std::printf("[nfsmw-init] sub_00385FF0 (CommandLine/System Init) DONE: v0=0x%08X pc=0x%08X\n",
                    getRegU32(ctx, 2), ctx->pc);
        std::fflush(stdout);
    }

    // 0x00386910: Process IRX Modules Bundle
    void override_sub_00386910(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t buf = GPR_U32(ctx, 4);  // a0
        const uint32_t size = GPR_U32(ctx, 5); // a1
        const uint32_t ra = getRegU32(ctx, 31);
        std::printf("[nfsmw-irx] sub_00386910 (Load IRX Bundle) ENTER: buf=0x%08X size=%u ra=0x%08X\n",
                    buf, size, ra);
        // On native PC port, IRX modules are PS2 IOP hardware binaries.
        // We do not run IOP hardware or load IRX modules onto PC, so we immediately return success (1)!
        setReturnS32(ctx, 1);
        ctx->pc = ra;
        std::printf("[nfsmw-irx] sub_00386910 bypassed -> returning 1 (success)\n");
        std::fflush(stdout);
    }

    // 0x00317560: Load GLOBAL\GLOBALA.BUN
    void override_sub_00317560(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        std::printf("[nfsmw-bundle] sub_00317560 (Load GLOBALA.BUN) ENTER: ra=0x%08X\n", getRegU32(ctx, 31));
        std::fflush(stdout);
        ::sub_00317560_0x317560(rdram, ctx, runtime);
        std::printf("[nfsmw-bundle] sub_00317560 (Load GLOBALA.BUN) DONE: v0=0x%08X\n", getRegU32(ctx, 2));
        std::fflush(stdout);
    }

    // 0x00317598: Scene and render setup (calls 0x20B2E8)
    void override_sub_00317598(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t saved_ra = getRegU32(ctx, 31);
        const uint32_t saved_sp = getRegU32(ctx, 29);
        std::printf("[nfsmw-scene] sub_00317598 (SceneSetup & Render) ENTER: ra=0x%08X sp=0x%08X\n", saved_ra, saved_sp);
        std::fflush(stdout);

        ::sub_00317598_0x317598(rdram, ctx, runtime);

        const uint32_t final_ra = getRegU32(ctx, 31);
        const uint32_t final_sp = getRegU32(ctx, 29);
        std::printf("[nfsmw-scene] sub_00317598 (SceneSetup & Render) DONE: v0=0x%08X pc=0x%08X ra=0x%08X (saved_ra=0x%08X) sp=0x%08X\n",
                    getRegU32(ctx, 2), ctx->pc, final_ra, saved_ra, final_sp);
        std::fflush(stdout);

        if (ctx->pc == 0 || final_ra == 0) {
            std::printf("[nfsmw-scene] sub_00317598: fixing up return pc to saved_ra=0x%08X\n", saved_ra);
            std::fflush(stdout);
            ctx->pc = saved_ra;
            setRegU32(ctx, 31, saved_ra);
            setRegU32(ctx, 29, saved_sp);
        }
    }

    // 0x00317160: Scene step coordinator
    void override_sub_00317160(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        std::printf("[nfsmw-scene] sub_00317160 ENTER: ra=0x%08X a0=0x%08X\n", getRegU32(ctx, 31), getRegU32(ctx, 4));
        std::fflush(stdout);
        ::sub_00317160_0x317160(rdram, ctx, runtime);
        std::printf("[nfsmw-scene] sub_00317160 DONE: v0=0x%08X\n", getRegU32(ctx, 2));
        std::fflush(stdout);
    }

    // 0x00315178: Scene step sub-dispatcher
    void override_sub_00315178(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        std::printf("[nfsmw-scene] sub_00315178 ENTER: ra=0x%08X a0=0x%08X\n", getRegU32(ctx, 31), getRegU32(ctx, 4));
        std::fflush(stdout);
        ::sub_00315178_0x315178(rdram, ctx, runtime);
        std::printf("[nfsmw-scene] sub_00315178 DONE: v0=0x%08X\n", getRegU32(ctx, 2));
        std::fflush(stdout);
    }

    // 0x00156470: Attrib/Vault container accessor (guards against unsigned loop underflow)
    void override_sub_00156470(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t a1 = getRegU32(ctx, 5);
        const uint32_t ra = getRegU32(ctx, 31);
        if (a0 == 0u)
        {
            if (a1 != 0u)
            {
                writeGuest32(rdram, a1, 0u);
            }
            setRegU32(ctx, 3, 0u);           // v1 = 0
            setRegU32(ctx, 2, 0u);           // v0 = 0
            ctx->pc = ra;
            std::printf("[nfsmw-vault] sub_00156470: a0 is NULL -> rem=0 v0=0 (ra=0x%08X)\n", ra);
            std::fflush(stdout);
            return;
        }

        const uint32_t count = readGuest32(rdram, a0 + 20);
        const uint32_t table = readGuest32(rdram, a0 + 16);
        const int32_t rem = (int32_t)count - 1;
        const uint32_t safeRem = (rem > 0) ? (uint32_t)rem : 0u;

        if (a1 != 0u)
        {
            writeGuest32(rdram, a1, safeRem);
        }
        setRegU32(ctx, 3, safeRem);           // v1 = rem
        setRegU32(ctx, 2, table + 4u);        // v0 = table + 4
        ctx->pc = ra;

        std::printf("[nfsmw-vault] sub_00156470: a0=0x%08X a1=0x%08X count=%u -> rem=%u (ra=0x%08X)\n",
                    a0, a1, count, safeRem, ra);
        std::fflush(stdout);
    }

    // 0x001564F0: Attrib/Vault block commit/destructor (guards against NULL block pointer)
    void override_sub_001564F0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        const uint32_t sp = getRegU32(ctx, 29);
        if (a0 == 0u)
        {
            std::printf("[nfsmw-attrib] sub_001564F0 bypassed: a0 is null (ra=0x%08X sp=0x%08X)\n", ra, sp);
            std::fflush(stdout);
            ctx->pc = ra;
            return;
        }
        ::sub_001564F0_0x1564f0(rdram, ctx, runtime);
    }

    // 0x00317420: LoadGlobalAChunks
    void override_sub_00317420(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        std::printf("[nfsmw-bundle] sub_00317420 (LoadGlobalAChunks) ENTER: ra=0x%08X\n", getRegU32(ctx, 31));
        std::fflush(stdout);
        ::sub_00317420_0x317420(rdram, ctx, runtime);
        std::printf("[nfsmw-bundle] sub_00317420 (LoadGlobalAChunks) DONE: v0=0x%08X\n", getRegU32(ctx, 2));
        std::fflush(stdout);
    }

    // 0x0031A570: Wait for async streamer/loader tasks
    void override_sub_0031A570(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        static uint32_t s_streamWaitCount = 0;
        s_streamWaitCount++;
        const uint32_t saved_ra = getRegU32(ctx, 31);
        const uint32_t saved_sp = getRegU32(ctx, 29);
        std::printf("[nfsmw-stream] sub_0031A570 (WaitForStreamTasks) #%u ENTER: ra=0x%08X sp=0x%08X\n",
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

        std::printf("[nfsmw-stream] sub_0031A570 DONE after %d pumps\n", pumpIterations);
        std::fflush(stdout);

        setRegU32(ctx, 2, 0);
        setRegU32(ctx, 29, saved_sp);
        setRegU32(ctx, 31, saved_ra);
        ctx->pc = saved_ra;
    }

    // 0x00314978: Wait for all async loader tasks
    void override_sub_00314978(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        static uint32_t s_waitCount = 0;
        s_waitCount++;
        const uint32_t saved_ra = getRegU32(ctx, 31);
        const uint32_t saved_sp = getRegU32(ctx, 29);
        const uint32_t c1_init = readGuest32(rdram, 0x00573C78u);
        const uint32_t c2_init = readGuest32(rdram, 0x00573C7Cu);
        const uint32_t head = readGuest32(rdram, 0x00573D70u);
        std::printf("[nfsmw-loader] sub_00314978 (WaitForAsyncTasks) #%u ENTER: ra=0x%08X sp=0x%08X c1=%u c2=%u head=0x%08X\n",
                    s_waitCount, saved_ra, saved_sp, c1_init, c2_init, head);
        std::fflush(stdout);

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
            ::sub_00314838_0x314838(rdram, ctx, runtime);
            pumpIterations++;
        }

        const uint32_t c1_final = readGuest32(rdram, 0x00573C78u);
        const uint32_t c2_final = readGuest32(rdram, 0x00573C7Cu);
        std::printf("[nfsmw-loader] sub_00314978 (WaitForAsyncTasks) #%u DONE after %d pumps: c1=%u c2=%u\n",
                    s_waitCount, pumpIterations, c1_final, c2_final);
        std::fflush(stdout);

        setRegU32(ctx, 2, 1);
        setRegU32(ctx, 29, saved_sp);
        setRegU32(ctx, 31, saved_ra);
        ctx->pc = saved_ra;
    }

    // 0x00314950: Check if all loader tasks finished
    void override_sub_00314950(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        static uint32_t s_checkCount = 0;
        s_checkCount++;
        const uint32_t c1 = readGuest32(rdram, 0x00573C78u);
        const uint32_t c2 = readGuest32(rdram, 0x00573C7Cu);
        ::sub_00314950_0x314950(rdram, ctx, runtime);
        const uint32_t ret = getRegU32(ctx, 2);
        if (s_checkCount <= 10 || (s_checkCount % 200) == 0 || ret != 0) {
            std::printf("[nfsmw-loader] sub_00314950 CHECK #%u: c1=%u c2=%u -> ret=%u\n",
                        s_checkCount, c1, c2, ret);
            std::fflush(stdout);
        }
    }

    // 0x00314838: Pump / poll loader tasks
    void override_sub_00314838(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        static uint32_t s_pumpCount = 0;
        s_pumpCount++;
        const uint32_t c1 = readGuest32(rdram, 0x00573C78u);
        const uint32_t c2 = readGuest32(rdram, 0x00573C7Cu);
        const uint32_t head = readGuest32(rdram, 0x00573D70u);
        if (s_pumpCount <= 10 || (s_pumpCount % 200) == 0) {
            std::printf("[nfsmw-loader] sub_00314838 PUMP #%u ENTER: c1=%u c2=%u head=0x%08X\n",
                        s_pumpCount, c1, c2, head);
            uint32_t cur = head;
            int n = 0;
            while (cur != 0 && cur != 0x00573D70u && n < 8) {
                uint32_t next = readGuest32(rdram, cur + 0x00);
                uint32_t flags = readGuest32(rdram, cur + 0x10);
                uint32_t pend = readGuest32(rdram, cur + 0x2C);
                uint32_t status = readGuest32(rdram, cur + 0x30);
                uint32_t cb = readGuest32(rdram, cur + 0x34);
                uint32_t h1 = readGuest32(rdram, cur + 0x3C);
                uint32_t h2 = readGuest32(rdram, cur + 0x40);
                std::printf("  node[%d] @0x%08X: next=0x%08X flags=0x%X pend=%u status=%u cb=0x%08X h1=0x%08X h2=0x%08X\n",
                            n, cur, next, flags, pend, status, cb, h1, h2);
                cur = next;
                n++;
            }
            std::fflush(stdout);
        }
        ::sub_00314838_0x314838(rdram, ctx, runtime);
        const uint32_t c1_after = readGuest32(rdram, 0x00573C78u);
        const uint32_t c2_after = readGuest32(rdram, 0x00573C7Cu);
        if (s_pumpCount <= 10 || (s_pumpCount % 200) == 0 || c1_after != c1 || c2_after != c2) {
            std::printf("[nfsmw-loader] sub_00314838 PUMP #%u DONE: c1=%u->%u c2=%u->%u pc=0x%08X\n",
                        s_pumpCount, c1, c1_after, c2, c2_after, ctx->pc);
            std::fflush(stdout);
        }
    }

    // 0x003140D8: Decompressor / dispatcher for bundle chunk
    void override_sub_003140D8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t a1 = getRegU32(ctx, 5);
        const uint32_t a2 = getRegU32(ctx, 6);
        const uint32_t a3 = getRegU32(ctx, 7);
        const uint32_t ra = getRegU32(ctx, 31);
        std::printf("[nfsmw-loader] sub_003140D8 ENTER: a0=0x%08X a1=0x%08X a2=0x%08X a3=0x%08X ra=0x%08X\n",
                    a0, a1, a2, a3, ra);
        std::fflush(stdout);
        ::sub_003140D8_0x3140d8(rdram, ctx, runtime);
        std::printf("[nfsmw-loader] sub_003140D8 DONE: v0=0x%08X pc=0x%08X\n",
                    getRegU32(ctx, 2), ctx->pc);
        std::fflush(stdout);
    }

    // 0x003145D8: Process loader task
    void override_sub_003145D8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        static uint32_t s_procCount = 0;
        s_procCount++;
        const uint32_t task = getRegU32(ctx, 4);
        const uint32_t flags = readGuest32(rdram, task + 0x10);
        const uint32_t pend = readGuest32(rdram, task + 0x2C);
        const uint32_t status = readGuest32(rdram, task + 0x30);
        std::printf("[nfsmw-loader] sub_003145D8 PROCESS #%u ENTER: task=0x%08X flags=0x%X pend=%u status=%u\n",
                    s_procCount, task, flags, pend, status);
        std::fflush(stdout);
        ::sub_003145D8_0x3145d8(rdram, ctx, runtime);
        const uint32_t newStatus = readGuest32(rdram, task + 0x30);
        std::printf("[nfsmw-loader] sub_003145D8 PROCESS #%u DONE: v0=0x%08X pc=0x%08X newStatus=%u\n",
                    s_procCount, getRegU32(ctx, 2), ctx->pc, newStatus);
        std::fflush(stdout);
    }

    // ==============================================================================
    // CRT Static Global Constructors Runner (__do_global_ctors_aux)
    // Runs all 48 C++ static constructors in exact reverse order (48 down to 1)
    // ==============================================================================
    void executeGlobalConstructors(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        static bool s_alreadyRun = false;
        if (s_alreadyRun) return;
        s_alreadyRun = true;

        std::printf("[nfsmw-crt] Executing 48 C++ global constructors in exact order (48 down to 1)...\n");
        std::fflush(stdout);

        const uint32_t savedSp = getRegU32(ctx, 29);
        const uint32_t callRa = 0x004B97DCu;

        auto runDirect = [&](uint32_t pc, void (*fn)(uint8_t*, R5900Context*, PS2Runtime*)) {
            setRegU32(ctx, 31, callRa);
            ctx->pc = pc;
            fn(rdram, ctx, runtime);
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

        // [29] 0x003E0FB0 -> sub_003E0FB4 (prelude: lui $t2, 0x59)
        SET_GPR_S32(ctx, 10, static_cast<int32_t>(0x00590000u));
        runDirect(0x003E0FB4u, ::sub_003E0FB4_0x3e0fb4);

        // [28] 0x003CF0E8 -> sub_003CF0FC (prelude: f0=0x80000000, v0=0x5B0000, f1=0x7E800000)
        {
            uint32_t b0 = 0x80000000u, b1 = 0x7E800000u;
            std::memcpy(&ctx->f[0], &b0, 4);
            std::memcpy(&ctx->f[1], &b1, 4);
            SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x005B0000u));
            runDirect(0x003CF0FCu, ::sub_003CF0FC_0x3cf0fc);
        }

        // [27] 0x003A5070
        runDirect(0x003A5070u, ::sub_003A5070_0x3a5070);

        // [26] 0x0038FF38 (float NaN/infinity init)
        writeGuest32(rdram, 0x005B3008u, 0x00800000u);
        writeGuest32(rdram, 0x005B3004u, 0x7E800000u);

        // [25] 0x0038F818 -> sub_0038F81C (prelude: lui $a2, 0x58)
        SET_GPR_S32(ctx, 6, static_cast<int32_t>(0x00580000u));
        runDirect(0x0038F81Cu, ::sub_0038F81C_0x38f81c);

        // [24] 0x0037CEF0 -> sub_0037CEF8 (prelude: f1=0x80000000)
        {
            uint32_t b1 = 0x80000000u;
            std::memcpy(&ctx->f[1], &b1, 4);
            runDirect(0x0037CEF8u, ::sub_0037CEF8_0x37cef8);
        }

        // [23] 0x00345C58
        runDirect(0x00345C58u, ::sub_00345C58_0x345c58);

        // [22] 0x00328738 (float NaN/infinity init)
        writeGuest32(rdram, 0x005B0D54u, 0x00800000u);
        writeGuest32(rdram, 0x005B0D50u, 0x7E800000u);

        // [21] 0x00328708 (float NaN/infinity init)
        writeGuest32(rdram, 0x005B0D4Cu, 0x00800000u);
        writeGuest32(rdram, 0x005B0D48u, 0x7E800000u);

        // [20] 0x00327348 -> sub_00327350 (prelude: f0=0x80000000)
        {
            uint32_t b0 = 0x80000000u;
            std::memcpy(&ctx->f[0], &b0, 4);
            runDirect(0x00327350u, ::sub_00327350_0x327350);
        }

        // [19] 0x00309C20 -> sub_00309C28 (prelude: f1=0x80000000)
        {
            uint32_t b1 = 0x80000000u;
            std::memcpy(&ctx->f[1], &b1, 4);
            runDirect(0x00309C28u, ::sub_00309C28_0x309c28);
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

        // [14] 0x002A0E50 -> sub_002A0E54 (prelude: lui $v0, 0x5B)
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x005B0000u));
        runDirect(0x002A0E54u, ::sub_002A0E54_0x2a0e54);

        // [13] 0x0028B3F8 -> sub_0028B400 (prelude: f0=0x80000000)
        {
            uint32_t b0 = 0x80000000u;
            std::memcpy(&ctx->f[0], &b0, 4);
            runDirect(0x0028B400u, ::sub_0028B400_0x28b400);
        }

        // [12] 0x0024E0E0 -> sub_0024E0F8 (prelude: f0=0x80000000, v0=0x5B0000, f1=0x7E800000, v1=0x5B0000)
        {
            uint32_t b0 = 0x80000000u, b1 = 0x7E800000u;
            std::memcpy(&ctx->f[0], &b0, 4);
            std::memcpy(&ctx->f[1], &b1, 4);
            SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x005B0000u));
            SET_GPR_S32(ctx, 3, static_cast<int32_t>(0x005B0000u));
            runDirect(0x0024E0F8u, ::sub_0024E0F8_0x24e0f8);
        }

        // [11] 0x00223700 -> sub_00223704 (prelude: lui $a2, 0x54)
        SET_GPR_S32(ctx, 6, static_cast<int32_t>(0x00540000u));
        runDirect(0x00223704u, ::sub_00223704_0x223704);

        // [10] 0x001ED8B8 -> sub_001ED8BC (prelude: lui $v0, 0x54)
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x00540000u));
        runDirect(0x001ED8BCu, ::sub_001ED8BC_0x1ed8bc);

        // [09] 0x001C2080 -> sub_001C2088 (prelude: f1=0x00800000)
        {
            uint32_t b1 = 0x00800000u;
            std::memcpy(&ctx->f[1], &b1, 4);
            runDirect(0x001C2088u, ::sub_001C2088_0x1c2088);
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

        // [05] 0x0017F828 -> sub_0017F83C (prelude: f0=0x7E800000, v0=0x5B0000, f1=0x80000000)
        {
            uint32_t b0 = 0x7E800000u, b1 = 0x80000000u;
            std::memcpy(&ctx->f[0], &b0, 4);
            std::memcpy(&ctx->f[1], &b1, 4);
            SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x005B0000u));
            runDirect(0x0017F83Cu, ::sub_0017F83C_0x17f83c);
        }

        // [04] 0x00164BB8 -> sub_00164BC4 (CRITICAL: RealFile DeviceDriver Setup!)
        {
            SET_GPR_S32(ctx, 8, static_cast<int32_t>(0x00540000u));
            uint32_t b1 = 0x7E800000u;
            std::memcpy(&ctx->f[1], &b1, 4);
            runDirect(0x00164BC4u, ::sub_00164BC4_0x164bc4);
            std::printf("[nfsmw-crt] Constructor #4 done: DeviceDriver at 0x005396E0 configured, 0x53BF54=0x%08X\n",
                        readGuest32(rdram, 0x0053BF54u));
            std::fflush(stdout);
        }

        // [03] 0x00158600 -> sub_00158608 (prelude: f1=0x80000000)
        {
            uint32_t b1 = 0x80000000u;
            std::memcpy(&ctx->f[1], &b1, 4);
            runDirect(0x00158608u, ::sub_00158608_0x158608);
        }

        // [02] 0x0014F320 -> sub_0014F324 (prelude: lui $a2, 0x53)
        SET_GPR_S32(ctx, 6, static_cast<int32_t>(0x00530000u));
        runDirect(0x0014F324u, ::sub_0014F324_0x14f324);

        // [01] 0x0013BE90
        runDirect(0x0013BE90u, ::sub_0013BE90_0x13be90);

        std::printf("[nfsmw-crt] All 48 C++ global constructors executed successfully!\n");
        std::fflush(stdout);
    }

    // 0x004B9750: Entry bridge for sub_004B9754
    void override_sub_004B9750(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t returnRa = getRegU32(ctx, 31);
        executeGlobalConstructors(rdram, ctx, runtime);
        setRegU32(ctx, 31, returnRa);
        ctx->pc = returnRa;
    }

    // 0x004B9800: One-time CRT initialization helper called by main()
    void override_sub_004B9800(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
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

    // 0x00164BB8: Entry prelude for sub_00164BC4
    void override_sub_00164BB8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 8, static_cast<int32_t>(0x00540000u));
        uint32_t b1 = 0x7E800000u;
        std::memcpy(&ctx->f[1], &b1, 4);
        ::sub_00164BC4_0x164bc4(rdram, ctx, runtime);
    }



    // 0x0048C898: RealFile VFS open wrapper
    void override_sub_0048C898(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t fileObj = getRegU32(ctx, 4);
        const uint32_t namePtr = getRegU32(ctx, 5);
        const uint32_t ra = getRegU32(ctx, 31);
        const char* name = isValidGuestPtr(namePtr) ? reinterpret_cast<const char*>(rdram + (namePtr & 0x01FFFFFFu)) : "<null>";
        std::printf("[nfsmw-vfs] sub_0048C898 ENTER: open fileObj=0x%08X name='%s' (ra=0x%08X)\n",
                    fileObj, name, ra);
        std::fflush(stdout);

        ::sub_0048C898_0x48c898(rdram, ctx, runtime);

        std::printf("[nfsmw-vfs] sub_0048C898 EXIT: v0=0x%08X pc=0x%08X ra=0x%08X\n",
                    getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 31));
        std::fflush(stdout);
    }

    // 0x0015E070: Standard C memset(dest=$a0, val=$a1, size=$a2)
    void override_sub_0015E070(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t dest = getRegU32(ctx, 4);
        const uint8_t val = static_cast<uint8_t>(getRegU32(ctx, 5));
        const uint32_t size = getRegU32(ctx, 6);
        if (dest < 0x02000000u && (dest + size) <= 0x02000000u) {
            const bool overlapsCode = (dest < 0x004C2480u && (dest + size) > 0x00100000u);
            const bool overlapsRodata = (dest < 0x00510680u && (dest + size) > 0x004C2480u);
            if (overlapsCode || overlapsRodata) {
                std::printf("[CRITICAL-MEMSET] Blocked write to code/rodata: ptr=0x%08X size=0x%08X val=0x%02X ra=0x%08X\n",
                            dest, size, val, getRegU32(ctx, 31));
                std::fflush(stdout);
            } else {
                std::memset(rdram + dest, val, size);
            }
        }
        setRegU32(ctx, 2, dest);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x0028E248: FECustomizationRecord slot zeroing helper: memset(dest=$a0, 0, 0x1C)
    void override_sub_0028E248(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t dest = getRegU32(ctx, 4);
        if (dest < 0x02000000u && (dest + 0x1Cu) <= 0x02000000u) {
            std::memset(rdram + dest, 0, 0x1Cu);
        }
        setRegU32(ctx, 2, dest);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x001C63B8: CSIS Memory Allocator Allocate method (prelude: lui $v0, 0x54)
    void override_sub_001C63B8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t pool = readGuest32(rdram, 0x00541418u);
        if (!isValidGuestPtr(pool)) {
            uint32_t size = getRegU32(ctx, 5); // $a1
            if (size == 0) size = 64;
            static uint32_t s_csisHeap = 0x01800000u;
            uint32_t alloc = s_csisHeap;
            s_csisHeap = (s_csisHeap + size + 15u) & ~15u;
            setRegU32(ctx, 2, alloc);
            ctx->pc = getRegU32(ctx, 31);
            return;
        }
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x00540000u));
        ctx->pc = 0x001C63BCu;
        ::sub_001C63BC_0x1c63bc(rdram, ctx, runtime);
    }

    // 0x001C6370: CSIS Memory Free method wrapper
    void override_sub_001C6370(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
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
    void override_sub_001A9F58(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x001AA318, 0x001A9CE0: Zero-returning methods (jr $ra; move $v0, $zero)
    void override_sub_001AA318(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        setRegU32(ctx, 2, 0u);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x001A98E0: Prelude for sub_001A98E4 (lui $v0, 0x57)
    void override_sub_001A98E0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x00570000u));
        ctx->pc = 0x001A98E4u;
        ::sub_001A98E4_0x1a98e4(rdram, ctx, runtime);
    }

    // 0x00160FA0: Inline pool helper from sub_00160E98 tail -> sub_00161058
    void override_sub_00160FA0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t a2 = getRegU32(ctx, 6);
        setRegU32(ctx, 2, a0); // v0 = a0
        setRegU32(ctx, 12, a2); // t0 = a2
        uint32_t v1 = readGuest32(rdram, a0 + 0x24u);
        uint32_t a3 = readGuest32(rdram, a0);
        setRegU32(ctx, 7, a3); // a3 = *a0
        v1 += a2;
        setRegU32(ctx, 3, v1); // v1 = v1 + t0
        writeGuest32(rdram, a0 + 0x24u, v1);
        ctx->pc = 0x00161058u;
        ::sub_00161058_0x161058(rdram, ctx, runtime);
    }

    // 0x00162AA8: Memory pool manager init bridge (sub_00162AA8 -> sub_00161F70 -> sub_00160E98 -> 0x00160FA0)
    void override_sub_00162AA8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        ::sub_00162AA8_0x162aa8(rdram, ctx, runtime);
        if (ctx->pc == 0x00160FA0u)
        {
            override_sub_00160FA0(rdram, ctx, runtime);
        }
        if (ctx->pc == 0x00162AECu)
        {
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
    void override_sub_00161F70(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t saved_ra = getRegU32(ctx, 31);
        ::sub_00161F70_0x161f70(rdram, ctx, runtime);
        if (ctx->pc == 0x00160FA0u)
        {
            override_sub_00160FA0(rdram, ctx, runtime);
        }
        if (ctx->pc == 0u || ctx->pc == 0x00160FA0u || ctx->pc == 0x00161058u)
        {
            ctx->pc = saved_ra;
        }
    }

    // 0x00293370: Linked list insertion helper (mid-function tail jump destination)
    void override_sub_00293370(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t a1 = getRegU32(ctx, 5);
        const uint32_t a2 = getRegU32(ctx, 6);
        const uint32_t ra = getRegU32(ctx, 31);

        if (a2 != 0u)
        {
            if (a1 == 0u)
            {
                const uint32_t v0 = readGuest32(rdram, a0 + 4u);
                writeGuest32(rdram, a2, v0); // node->next = v0 (ALWAYS written)
                if (v0 != 0u)
                {
                    writeGuest32(rdram, v0 + 4u, a2);
                }
                writeGuest32(rdram, a2 + 4u, 0u);
                writeGuest32(rdram, a0 + 4u, a2);
            }
            else
            {
                const uint32_t v0 = readGuest32(rdram, a1);
                writeGuest32(rdram, a2, v0); // node->next = v0 (ALWAYS written)
                if (v0 != 0u)
                {
                    writeGuest32(rdram, v0 + 4u, a2);
                }
                writeGuest32(rdram, a2 + 4u, a1);
                writeGuest32(rdram, a1, a2);
            }

            const uint32_t v0_8 = readGuest32(rdram, a0 + 8u);
            if (v0_8 == a1)
            {
                writeGuest32(rdram, a0 + 8u, a2);
            }

            const uint32_t count = readGuest32(rdram, a0) + 1u;
            writeGuest32(rdram, a0, count);
        }

        ctx->pc = ra;
    }

    // 0x0029C1A8: Priority-sorted linked list insertion (tail jump to 0x00293370)
    void override_sub_0029C1A8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t a0 = getRegU32(ctx, 4); // list
        const uint32_t a1 = getRegU32(ctx, 5); // node
        uint32_t curr = readGuest32(rdram, a0 + 8u); // list->tail
        const uint32_t node = a1;

        if (curr != 0u)
        {
            const int32_t nodePrio = static_cast<int32_t>(readGuest32(rdram, node + 0x28u));
            int32_t currPrio = static_cast<int32_t>(readGuest32(rdram, curr + 0x28u));
            while (curr != 0u && nodePrio < currPrio)
            {
                curr = readGuest32(rdram, curr + 4u); // curr->prev
                if (curr != 0u)
                {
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
    void override_sub_002A1FF8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t a1 = getRegU32(ctx, 5);
        setRegU32(ctx, 6, a1); // a2 = a1
        setRegU32(ctx, 5, readGuest32(rdram, a0 + 8u)); // a1 = a0->tail
        override_sub_00293370(rdram, ctx, runtime);
    }

    // 0x002A2008: Tail jump to 0x00293370 (insert node into head)
    void override_sub_002A2008(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t a1 = getRegU32(ctx, 5);
        setRegU32(ctx, 6, a1); // a2 = a1
        setRegU32(ctx, 5, 0u); // a1 = 0
        override_sub_00293370(rdram, ctx, runtime);
    }

    // 0x00243B90: System/Service init step
    void override_sub_00243B90(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t ra = getRegU32(ctx, 31);
        std::printf("[nfsmw-init] sub_00243B90 ENTER: ra=0x%08X\n", ra);
        std::fflush(stdout);
        ::sub_00243B90_0x243b90(rdram, ctx, runtime);
        std::printf("[nfsmw-init] sub_00243B90 DONE: v0=0x%08X pc=0x%08X ra=0x%08X\n",
                    getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 31));
        std::fflush(stdout);
    }

    // 0x00317EF8: Scene and render coordinator
    void override_sub_00317EF8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t saved_ra = getRegU32(ctx, 31);
        std::printf("[nfsmw-scene] sub_00317EF8 ENTER: ra=0x%08X\n", saved_ra);
        std::fflush(stdout);
        ::sub_00317EF8_0x317ef8(rdram, ctx, runtime);
        while (ctx->pc == 0x00293370u)
        {
            override_sub_00293370(rdram, ctx, runtime);
            if (ctx->pc == 0x0024361Cu)
            {
                ::sub_00243560_0x243560(rdram, ctx, runtime);
            }
            if (ctx->pc == 0x00317F3Cu)
            {
                ::sub_00317EF8_0x317ef8(rdram, ctx, runtime);
            }
        }
        std::printf("[nfsmw-scene] sub_00317EF8 DONE: v0=0x%08X pc=0x%08X ra=0x%08X\n",
                    getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 31));
        std::fflush(stdout);
        if (ctx->pc == 0u || ctx->pc == 0x00293370u || ctx->pc == 0x00317F80u)
        {
            ctx->pc = saved_ra;
        }
    }

    // 0x001FE000: Geometry pass dispatcher prelude (split from sub_001FE00C in funcmap)
    void override_sub_001FE000(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        ::sub_001FE000_0x1fe000(rdram, ctx, runtime);
        ::sub_001FE00C_0x1fe00c(rdram, ctx, runtime);
    }

    // 0x0020B2E8: Main Render Dispatcher (24 view passes)
    void override_sub_0020B2E8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        static uint32_t s_renderCount = 0;
        ++s_renderCount;
        const uint32_t saved_ra = getRegU32(ctx, 31);
        const uint32_t saved_sp = getRegU32(ctx, 29);
        std::printf("[nfsmw-render] sub_0020B2E8 (Render Dispatcher) #%u ENTER: ra=0x%08X sp=0x%08X\n",
                    s_renderCount, saved_ra, saved_sp);
        std::fflush(stdout);

        ::sub_0020B2E8_0x20b2e8(rdram, ctx, runtime);

        const uint32_t final_ra = getRegU32(ctx, 31);
        const uint32_t final_sp = getRegU32(ctx, 29);
        std::printf("[nfsmw-render] sub_0020B2E8 #%u EXIT: v0=0x%08X pc=0x%08X ra=0x%08X (saved_ra=0x%08X) sp=0x%08X (saved_sp=0x%08X)\n",
                    s_renderCount, getRegU32(ctx, 2), ctx->pc, final_ra, saved_ra, final_sp, saved_sp);
        std::fflush(stdout);

        // If returned with zero PC or zero RA, restore saved return address so the engine loop can continue!
        if (ctx->pc == 0 || ctx->pc == 0x20DCE8u || final_ra == 0) {
            std::printf("[nfsmw-render] Fixing up return to caller: pc=0x%08X -> 0x%08X, sp=0x%08X -> 0x%08X\n",
                        ctx->pc, saved_ra, final_sp, saved_sp);
            std::fflush(stdout);
            ctx->pc = saved_ra;
            setRegU32(ctx, 31, saved_ra);
            setRegU32(ctx, 29, saved_sp);
        }
    }

    // 0x0015B750, 0x00164E30: Jump bridge -> sub_00490C30 (SignalSema)
    void override_sub_0015B750(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        ctx->pc = 0x00490C30u;
        ::sub_00490C30_0x490c30(rdram, ctx, runtime);
    }

    // 0x0015B758, 0x00164E28: Jump bridge -> sub_00490C50 (WaitSema)
    void override_sub_0015B758(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        ctx->pc = 0x00490C50u;
        ::sub_00490C50_0x490c50(rdram, ctx, runtime);
    }

    // 0x0015B760, 0x00164E20: Jump bridge -> sub_00490D38 (Sync / Cache Flush)
    void override_sub_0015B760(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        ctx->pc = 0x00490D38u;
        ::sub_00490D38_0x490d38(rdram, ctx, runtime);
    }

    // 0x00164E38: Return zero stub (jr $ra; move $v0, $zero)
    void override_sub_00164E38(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        setRegU32(ctx, 2, 0u);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x00315EA8: Jump bridge -> sub_0031A8D8 at 0x31A908
    void override_sub_00315EA8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        ctx->pc = 0x0031A908u;
        ::sub_0031A8D8_0x31a8d8(rdram, ctx, runtime);
    }

    // 0x00327CB0: Sort comparator (objA->field_0x1C >= objB->field_0x1C)
    void override_sub_00327CB0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t a0 = GPR_U32(ctx, 4);
        const uint32_t a1 = GPR_U32(ctx, 5);
        const uint32_t v0 = (a0 < 0x01FFFFE0u) ? readGuest32(rdram, a0 + 0x1Cu) : 0u;
        const uint32_t v1 = (a1 < 0x01FFFFE0u) ? readGuest32(rdram, a1 + 0x1Cu) : 0u;
        const uint32_t result = (static_cast<int32_t>(v0) < static_cast<int32_t>(v1)) ? 0u : 1u;
        setRegU32(ctx, 2, result);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x0019E188: Entry bridge for sub_0019E194 (funcmap split prelude in vtable 0x004CD2C0+0x14)
    void override_sub_0019E188(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0019E188 prelude -> dispatching to 0x0019E194 (ra=0x%08X)\n", ra);
            std::fflush(stdout);
        }
        // 0x19e188: daddu $a0, $a1, $zero
        SET_GPR_U64(ctx, 4, GPR_U64(ctx, 5));
        // 0x19e18c: lui $v1, 0x54
        SET_GPR_S32(ctx, 3, static_cast<int32_t>(static_cast<uint32_t>(0x54u) << 16));
        // 0x19e190: lui $a2, 0x54
        SET_GPR_S32(ctx, 6, static_cast<int32_t>(static_cast<uint32_t>(0x54u) << 16));
        ctx->pc = 0x0019E194u;
        ::sub_0019E194_0x19e194(rdram, ctx, runtime);
    }

    // 0x0019E1E8: Entry bridge for sub_0019E1F4 (funcmap split prelude in vtable 0x004CD2C0+0x1C)
    void override_sub_0019E1E8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0019E1E8 prelude -> dispatching to 0x0019E1F4 (ra=0x%08X)\n", ra);
            std::fflush(stdout);
        }
        // 0x19e1e8: lui $v0, 0x54
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(static_cast<uint32_t>(0x54u) << 16));
        // 0x19e1ec: lui $v1, 0x54
        SET_GPR_S32(ctx, 3, static_cast<int32_t>(static_cast<uint32_t>(0x54u) << 16));
        // 0x19e1f0: lui $a2, 0x54
        SET_GPR_S32(ctx, 6, static_cast<int32_t>(static_cast<uint32_t>(0x54u) << 16));
        ctx->pc = 0x0019E1F4u;
        ::sub_0019E1F4_0x19e1f4(rdram, ctx, runtime);
    }

    // 0x001A2668: Entry bridge for sub_001A266C (funcmap split prelude in vtable 0x004CD2C0+0x0C)
    void override_sub_001A2668(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_001A2668 prelude -> dispatching to 0x001A266C (ra=0x%08X)\n", ra);
            std::fflush(stdout);
        }
        // 0x1a2668: lui $v0, 0x4D
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(static_cast<uint32_t>(0x4Du) << 16));
        ctx->pc = 0x001A266Cu;
        ::sub_001A266C_0x1a266c(rdram, ctx, runtime);
    }

    // 0x0019E110: Virtual method in vtable 0x004CD2C0+0x74 (embedded inside sub_0019E058 in funcmap)
    void override_sub_0019E110(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_0019E110 (ListReset) called from ra=0x%08X\n", ra);
            std::fflush(stdout);
        }
        // 1. Copy 0x0053DF94 to 0x0053DF90
        const uint32_t val = readGuest32(rdram, 0x0053DF94u);
        writeGuest32(rdram, 0x0053DF90u, val);
        // 2. Clear 256 words at 0x0053DB20
        std::memset(rdram + (0x0053DB20u & 0x01FFFFFFu), 0, 256 * sizeof(uint32_t));
        // 3. Clear 26 words at 0x0053DF20
        std::memset(rdram + (0x0053DF20u & 0x01FFFFFFu), 0, 26 * sizeof(uint32_t));
        ctx->pc = ra;
    }

    // 0x00494110: VU0 / VPU status dispatcher (uses jump table at 0x0050C510)
    void override_sub_00494110(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        repairJumpTables(rdram);
        ::sub_00494110_0x494110(rdram, ctx, runtime);
    }

    // 0x0038D200: Initialize streaming node header
    void override_sub_0038D200(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t sp = getRegU32(ctx, 29);
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-diag] sub_0038D200 ENTRY: a0=0x%08X sp=0x%08X ra=0x%08X\n", a0, sp, ra);
            std::fflush(stdout);
        }
        ::sub_0038D200_0x38d200(rdram, ctx, runtime);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-diag] sub_0038D200 EXIT: pc=0x%08X sp=0x%08X ra=0x%08X\n", ctx->pc, getRegU32(ctx, 29), getRegU32(ctx, 31));
            std::fflush(stdout);
        }
    }

    // 0x0048E298: Link streaming node into device list
    void override_sub_0048E298(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t a0 = getRegU32(ctx, 4);
        const uint32_t sp = getRegU32(ctx, 29);
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-diag] sub_0048E298 ENTRY: a0=0x%08X sp=0x%08X ra=0x%08X\n", a0, sp, ra);
            std::fflush(stdout);
        }
        ::sub_0048E298_0x48e298(rdram, ctx, runtime);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-diag] sub_0048E298 EXIT: v0=0x%08X pc=0x%08X sp=0x%08X ra=0x%08X\n", getRegU32(ctx, 2), ctx->pc, getRegU32(ctx, 29), getRegU32(ctx, 31));
            std::fflush(stdout);
        }
    }

    // 0x0038D1A0: Setup audio streaming device node
    void override_sub_0038D1A0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        const uint32_t originalRa = getRegU32(ctx, 31);
        const uint32_t originalSp = getRegU32(ctx, 29);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-diag] sub_0038D1A0 ENTRY: sp=0x%08X ra=0x%08X\n", originalSp, originalRa);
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
                std::strcpy(reinterpret_cast<char*>(rdram + (pathBuf & 0x01FFFFFFu)), "sb:\\");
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
            std::printf("[nfsmw-diag] sub_0038D1A0 NATIVE SUCCESS -> returning to ra=0x%08X (sp=0x%08X)\n", originalRa, originalSp);
            std::fflush(stdout);
        }
    }

    // Bob Jenkins lookup2 (32-bit) hash calculation
    inline uint32_t bStringHash32_calc(const uint8_t* k, uint32_t length, uint32_t initval = 0xABCDEF00u)
    {
        uint32_t a = 0x9E3779B9u;
        uint32_t b = 0x9E3779B9u;
        uint32_t c = initval;
        uint32_t len = length;

        #define mix32(a, b, c) \
        { \
            a -= b; a -= c; a ^= (c >> 13); \
            b -= c; b -= a; b ^= (a << 8); \
            c -= a; c -= b; c ^= (b >> 13); \
            a -= b; a -= c; a ^= (c >> 12); \
            b -= c; b -= a; b ^= (a << 16); \
            c -= a; c -= b; c ^= (b >> 5); \
            a -= b; a -= c; a ^= (c >> 3); \
            b -= c; b -= a; b ^= (a << 10); \
            c -= a; c -= b; c ^= (b >> 15); \
        }

        while (len >= 12u)
        {
            a += (static_cast<uint32_t>(k[0]) + (static_cast<uint32_t>(k[1]) << 8) + (static_cast<uint32_t>(k[2]) << 16) + (static_cast<uint32_t>(k[3]) << 24));
            b += (static_cast<uint32_t>(k[4]) + (static_cast<uint32_t>(k[5]) << 8) + (static_cast<uint32_t>(k[6]) << 16) + (static_cast<uint32_t>(k[7]) << 24));
            c += (static_cast<uint32_t>(k[8]) + (static_cast<uint32_t>(k[9]) << 8) + (static_cast<uint32_t>(k[10]) << 16) + (static_cast<uint32_t>(k[11]) << 24));
            mix32(a, b, c);
            k += 12u;
            len -= 12u;
        }

        c += length;
        switch (len)
        {
        case 11u: c += static_cast<uint32_t>(k[10]) << 24; [[fallthrough]];
        case 10u: c += static_cast<uint32_t>(k[9]) << 16;  [[fallthrough]];
        case 9u:  c += static_cast<uint32_t>(k[8]) << 8;   [[fallthrough]];
        case 8u:  b += static_cast<uint32_t>(k[7]) << 24;  [[fallthrough]];
        case 7u:  b += static_cast<uint32_t>(k[6]) << 16;  [[fallthrough]];
        case 6u:  b += static_cast<uint32_t>(k[5]) << 8;   [[fallthrough]];
        case 5u:  b += static_cast<uint32_t>(k[4]);        [[fallthrough]];
        case 4u:  a += static_cast<uint32_t>(k[3]) << 24;  [[fallthrough]];
        case 3u:  a += static_cast<uint32_t>(k[2]) << 16;  [[fallthrough]];
        case 2u:  a += static_cast<uint32_t>(k[1]) << 8;   [[fallthrough]];
        case 1u:  a += static_cast<uint32_t>(k[0]);        [[fallthrough]];
        case 0u:  break;
        }
        mix32(a, b, c);
        #undef mix32
        return c;
    }

    // Bob Jenkins lookup8 (64-bit) hash calculation
    inline uint64_t bStringHash64_calc(const uint8_t* k, uint32_t length, uint64_t seed = 0xABCDEF0011223344ULL)
    {
        uint64_t a = seed;
        uint64_t b = seed;
        uint64_t c = 0x9E3779B97F4A7C13ULL;
        uint32_t len = length;

        #define mix64(a, b, c) \
        { \
            a -= b; a -= c; a ^= (c >> 43); \
            b -= c; b -= a; b ^= (a << 9); \
            c -= a; c -= b; c ^= (b >> 8); \
            a -= b; a -= c; a ^= (c >> 38); \
            b -= c; b -= a; b ^= (a << 23); \
            c -= a; c -= b; c ^= (b >> 5); \
            a -= b; a -= c; a ^= (c >> 35); \
            b -= c; b -= a; b ^= (a << 49); \
            c -= a; c -= b; c ^= (b >> 11); \
            a -= b; a -= c; a ^= (c >> 12); \
            b -= c; b -= a; b ^= (a << 18); \
            c -= a; c -= b; c ^= (b >> 22); \
        }

        while (len >= 24u)
        {
            a += (static_cast<uint64_t>(k[0])) |
                 (static_cast<uint64_t>(k[1]) << 8) |
                 (static_cast<uint64_t>(k[2]) << 16) |
                 (static_cast<uint64_t>(k[3]) << 24) |
                 (static_cast<uint64_t>(k[4]) << 32) |
                 (static_cast<uint64_t>(k[5]) << 40) |
                 (static_cast<uint64_t>(k[6]) << 48) |
                 (static_cast<uint64_t>(k[7]) << 56);
            b += (static_cast<uint64_t>(k[8])) |
                 (static_cast<uint64_t>(k[9]) << 8) |
                 (static_cast<uint64_t>(k[10]) << 16) |
                 (static_cast<uint64_t>(k[11]) << 24) |
                 (static_cast<uint64_t>(k[12]) << 32) |
                 (static_cast<uint64_t>(k[13]) << 40) |
                 (static_cast<uint64_t>(k[14]) << 48) |
                 (static_cast<uint64_t>(k[15]) << 56);
            c += (static_cast<uint64_t>(k[16])) |
                 (static_cast<uint64_t>(k[17]) << 8) |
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
        switch (len)
        {
        case 23u: c += static_cast<uint64_t>(k[22]) << 56; [[fallthrough]];
        case 22u: c += static_cast<uint64_t>(k[21]) << 48; [[fallthrough]];
        case 21u: c += static_cast<uint64_t>(k[20]) << 40; [[fallthrough]];
        case 20u: c += static_cast<uint64_t>(k[19]) << 32; [[fallthrough]];
        case 19u: c += static_cast<uint64_t>(k[18]) << 24; [[fallthrough]];
        case 18u: c += static_cast<uint64_t>(k[17]) << 16; [[fallthrough]];
        case 17u: c += static_cast<uint64_t>(k[16]) << 8;  [[fallthrough]];
        case 16u: b += static_cast<uint64_t>(k[15]) << 56; [[fallthrough]];
        case 15u: b += static_cast<uint64_t>(k[14]) << 48; [[fallthrough]];
        case 14u: b += static_cast<uint64_t>(k[13]) << 40; [[fallthrough]];
        case 13u: b += static_cast<uint64_t>(k[12]) << 32; [[fallthrough]];
        case 12u: b += static_cast<uint64_t>(k[11]) << 24; [[fallthrough]];
        case 11u: b += static_cast<uint64_t>(k[10]) << 16; [[fallthrough]];
        case 10u: b += static_cast<uint64_t>(k[9]) << 8;   [[fallthrough]];
        case 9u:  b += static_cast<uint64_t>(k[8]);        [[fallthrough]];
        case 8u:  a += static_cast<uint64_t>(k[7]) << 56;  [[fallthrough]];
        case 7u:  a += static_cast<uint64_t>(k[6]) << 48;  [[fallthrough]];
        case 6u:  a += static_cast<uint64_t>(k[5]) << 40;  [[fallthrough]];
        case 5u:  a += static_cast<uint64_t>(k[4]) << 32;  [[fallthrough]];
        case 4u:  a += static_cast<uint64_t>(k[3]) << 24;  [[fallthrough]];
        case 3u:  a += static_cast<uint64_t>(k[2]) << 16;  [[fallthrough]];
        case 2u:  a += static_cast<uint64_t>(k[1]) << 8;   [[fallthrough]];
        case 1u:  a += static_cast<uint64_t>(k[0]);        [[fallthrough]];
        case 0u:  break;
        }
        mix64(a, b, c);
        #undef mix64
        return c;
    }

    // 0x002A6358 / 0x00154FA8: bStringHash (32-bit string hash)
    void override_bStringHash(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t strAddr = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (!isValidGuestPtr(strAddr)) {
            setReturnU32(ctx, 0u);
            ctx->pc = ra;
            return;
        }

        const char* str = reinterpret_cast<const char*>(rdram + (strAddr & 0x01FFFFFFu));
        if (*str == '\0') {
            setReturnU32(ctx, 0u);
            ctx->pc = ra;
            return;
        }

        const uint32_t len = static_cast<uint32_t>(std::strlen(str));
        const uint32_t hash = bStringHash32_calc(reinterpret_cast<const uint8_t*>(str), len, 0xABCDEF00u);
        setReturnU32(ctx, hash);
        ctx->pc = ra;
    }

    // 0x002A60D0 / 0x00154D20: bStringHash32_raw(buffer, length, seed)
    void override_bStringHash32_raw(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t bufAddr = getRegU32(ctx, 4);
        const uint32_t len = getRegU32(ctx, 5);
        const uint32_t seed = getRegU32(ctx, 6);
        const uint32_t ra = getRegU32(ctx, 31);

        if (!isValidGuestPtr(bufAddr) || len == 0u) {
            setReturnU32(ctx, 0u);
            ctx->pc = ra;
            return;
        }

        const uint8_t* buf = rdram + (bufAddr & 0x01FFFFFFu);
        const uint32_t hash = bStringHash32_calc(buf, len, seed);
        setReturnU32(ctx, hash);
        ctx->pc = ra;
    }

    // 0x00155478: bStringHash64(str)
    void override_bStringHash64(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t strAddr = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (!isValidGuestPtr(strAddr)) {
            SET_GPR_U64(ctx, 2, 0u);
            ctx->pc = ra;
            return;
        }

        const char* str = reinterpret_cast<const char*>(rdram + (strAddr & 0x01FFFFFFu));
        if (*str == '\0') {
            SET_GPR_U64(ctx, 2, 0u);
            ctx->pc = ra;
            return;
        }

        const uint32_t len = static_cast<uint32_t>(std::strlen(str));
        const uint64_t hash = bStringHash64_calc(reinterpret_cast<const uint8_t*>(str), len, 0xABCDEF0011223344ULL);
        SET_GPR_U64(ctx, 2, hash);
        ctx->pc = ra;
    }

    // 0x00155000: bStringHash64_raw(buffer, length, seed)
    void override_bStringHash64_raw(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t bufAddr = getRegU32(ctx, 4);
        const uint32_t len = getRegU32(ctx, 5);
        const uint64_t seed = GPR_U64(ctx, 6);
        const uint32_t ra = getRegU32(ctx, 31);

        if (!isValidGuestPtr(bufAddr) || len == 0u) {
            SET_GPR_U64(ctx, 2, 0u);
            ctx->pc = ra;
            return;
        }

        const uint8_t* buf = rdram + (bufAddr & 0x01FFFFFFu);
        const uint64_t hash = bStringHash64_calc(buf, len, seed);
        SET_GPR_U64(ctx, 2, hash);
        ctx->pc = ra;
    }

    // 0x00161578: MemoryPool::GetTotalFreeMemory
    // Calculates total free memory bytes across free block list.
    void override_sub_00161578(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t sp = getRegU32(ctx, 29);
        uint32_t ra = getRegU32(ctx, 31);
        uint32_t pool = getRegU32(ctx, 4);

        if (ctx->pc != 0x00161578u && isValidGuestPtr(sp + 48u)) {
            uint64_t saved_s0 = 0, saved_s1 = 0, saved_s2 = 0, saved_ra = 0;
            std::memcpy(&saved_s0, rdram + ((sp + 0u) & 0x01FFFFFFu), 8);
            std::memcpy(&saved_s1, rdram + ((sp + 16u) & 0x01FFFFFFu), 8);
            std::memcpy(&saved_s2, rdram + ((sp + 32u) & 0x01FFFFFFu), 8);
            std::memcpy(&saved_ra, rdram + ((sp + 48u) & 0x01FFFFFFu), 8);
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
            std::printf("[nfsmw-override] sub_00161578 (GetTotalFreeMemory, pool=0x%08X) -> %u bytes (ra=0x%08X)\n",
                        pool, totalFree, ra);
            std::fflush(stdout);
        }

        setReturnU32(ctx, totalFree);
        ctx->pc = ra;
    }

    // 0x001615F0: MemoryPool::GetLargestFreeBlock
    // Walks circular free list to find the largest chunk. Prevents infinite hang on uninitialized lists.
    void override_sub_001615F0(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t sp = getRegU32(ctx, 29);
        uint32_t ra = getRegU32(ctx, 31);
        uint32_t pool = getRegU32(ctx, 4);

        if (ctx->pc != 0x001615F0u && isValidGuestPtr(sp + 48u)) {
            uint64_t saved_s0 = 0, saved_s1 = 0, saved_s2 = 0, saved_ra = 0;
            std::memcpy(&saved_s0, rdram + ((sp + 0u) & 0x01FFFFFFu), 8);
            std::memcpy(&saved_s1, rdram + ((sp + 16u) & 0x01FFFFFFu), 8);
            std::memcpy(&saved_s2, rdram + ((sp + 32u) & 0x01FFFFFFu), 8);
            std::memcpy(&saved_ra, rdram + ((sp + 48u) & 0x01FFFFFFu), 8);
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
            std::printf("[nfsmw-override] sub_001615F0 (GetLargestFreeBlock, pool=0x%08X) -> %u bytes (ra=0x%08X)\n",
                        pool, maxBlock, ra);
            std::fflush(stdout);
        }

        setReturnU32(ctx, maxBlock);
        ctx->pc = ra;
    }

    // 0x00161668 / 0x00162820: MemoryPool verify/dump routines
    void override_sub_00161668(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t pool = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_00161668 bypassed for pool=0x%08X (pc=0x%08X, ra=0x%08X)\n",
                        pool, ctx->pc, ra);
            std::fflush(stdout);
        }
        setReturnU32(ctx, 1u);
        ctx->pc = ra;
    }

    void override_sub_00162820(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        setReturnU32(ctx, 1u);
        ctx->pc = getRegU32(ctx, 31);
    }

    // 0x00162938: MemoryPool::DumpPoolById
    void override_sub_00162938(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)rdram; (void)runtime;
        const uint32_t ra = getRegU32(ctx, 31);
        if (std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] sub_00162938 (DumpPoolById) bypassed (ra=0x%08X)\n", ra);
            std::fflush(stdout);
        }
        setReturnU32(ctx, 1u);
        ctx->pc = ra;
    }

    // 0x001626FC: MemoryPool::GetPoolFreeMemory
    // Retrieves pool from 0x0053C698[poolIdx & 0xF] and returns total free memory.
    void override_sub_001626FC(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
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
            std::printf("[nfsmw-override] sub_001626FC (GetPoolFreeMemory, poolIdx=%u, pool=0x%08X) -> %u bytes (ra=0x%08X)\n",
                        poolIdx, pool, totalFree, ra);
            std::fflush(stdout);
        }

        setReturnU32(ctx, totalFree);
        ctx->pc = ra;
    }

    // 0x001626F8: Entry prelude for sub_001626FC (copies $a0 into $a1, then runs GetPoolFreeMemory)
    void override_sub_001626F8(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        SET_GPR_U64(ctx, 5, GPR_U64(ctx, 4)); // $a1 = $a0
        override_sub_001626FC(rdram, ctx, runtime);
    }

    // EA debug printf (sub_0015E390 / sub_0015E394)
    void override_printf(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        (void)runtime;
        const uint32_t fmtAddr = getRegU32(ctx, 4);
        const uint32_t ra = getRegU32(ctx, 31);
        if (!isValidGuestPtr(fmtAddr)) {
            setReturnU32(ctx, 0);
            ctx->pc = ra;
            return;
        }

        const uint8_t* rawFmt = rdram + (fmtAddr & 0x01FFFFFFu);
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

        const char* fmt = reinterpret_cast<const char*>(rawFmt);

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
        for (size_t i = 0; fmt[i] != '\0' && bPos + 64 < sizeof(buffer); ) {
            if (fmt[i] == '%') {
                size_t start = i++;
                while (fmt[i] != '\0' && (fmt[i] == '-' || fmt[i] == '+' || fmt[i] == ' ' ||
                                         fmt[i] == '#' || fmt[i] == '0' || fmt[i] == '.' ||
                                         (fmt[i] >= '0' && fmt[i] <= '9') ||
                                         fmt[i] == 'h' || fmt[i] == 'l' || fmt[i] == 'z')) {
                    i++;
                }
                char conv = fmt[i];
                if (conv != '\0') {
                    i++;
                }

                char spec[32];
                size_t specLen = i - start;
                if (specLen >= sizeof(spec)) specLen = sizeof(spec) - 1;
                std::memcpy(spec, fmt + start, specLen);
                spec[specLen] = '\0';

                if (conv == '%') {
                    buffer[bPos++] = '%';
                } else if (conv == 's') {
                    uint32_t sAddr = getNextArg();
                    const char* sPtr = "(null)";
                    char safeStr[128];
                    if (isValidGuestPtr(sAddr)) {
                        const uint8_t* raw = rdram + (sAddr & 0x01FFFFFFu);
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
                } else if (conv == 'u' || conv == 'x' || conv == 'X' || conv == 'o' || conv == 'p') {
                    uint32_t val = getNextArg();
                    bPos += std::snprintf(buffer + bPos, sizeof(buffer) - bPos, spec, val);
                } else if (conv == 'c') {
                    int val = static_cast<int>(getNextArg());
                    bPos += std::snprintf(buffer + bPos, sizeof(buffer) - bPos, spec, val);
                } else if (conv == 'f' || conv == 'g' || conv == 'e') {
                    uint32_t rawVal = getNextArg();
                    float fVal;
                    std::memcpy(&fVal, &rawVal, sizeof(fVal));
                    bPos += std::snprintf(buffer + bPos, sizeof(buffer) - bPos, spec, static_cast<double>(fVal));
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
            std::printf("[nfs-log] %s", buffer);
            if (bPos > 0 && buffer[bPos - 1] != '\n') {
                std::printf("\n");
            }
            std::fflush(stdout);
        } else if (s_logCount == 1001) {
            std::printf("[nfs-log] (Further verbose engine logs throttled. Use NFSMW_DIAG=1 for all)\n");
            std::fflush(stdout);
        }

        setReturnU32(ctx, static_cast<uint32_t>(bPos));
        ctx->pc = ra;
    }

#ifdef _WIN32
    static LONG WINAPI CrashExceptionHandler(PEXCEPTION_POINTERS ep)
    {
        if (ep && ep->ExceptionRecord) {
            // Ignore normal C++ exceptions used by EeScheduler fibers (0xE06D7363)
            if (ep->ExceptionRecord->ExceptionCode == 0xE06D7363) {
                return EXCEPTION_CONTINUE_SEARCH;
            }

            std::printf("\n=======================================================\n");
            std::printf("[CRASH-HANDLER] Exception Code: 0x%08X\n", (unsigned int)ep->ExceptionRecord->ExceptionCode);
            std::printf("[CRASH-HANDLER] Exception Address: %p\n", ep->ExceptionRecord->ExceptionAddress);

            HMODULE hMod = NULL;
            if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                   (LPCSTR)ep->ExceptionRecord->ExceptionAddress, &hMod) && hMod) {
                char modPath[MAX_PATH] = {0};
                GetModuleFileNameA(hMod, modPath, sizeof(modPath));
                uintptr_t offset = (uintptr_t)ep->ExceptionRecord->ExceptionAddress - (uintptr_t)hMod;
                std::printf("[CRASH-HANDLER] Module: %s (+0x%zX)\n", modPath, offset);
            }

            if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && ep->ExceptionRecord->NumberParameters >= 2) {
                const char* op = ep->ExceptionRecord->ExceptionInformation[0] == 0 ? "Reading" :
                                 (ep->ExceptionRecord->ExceptionInformation[0] == 1 ? "Writing" : "Executing");
                std::printf("[CRASH-HANDLER] Access Violation: %s address %p\n",
                            op, (void*)ep->ExceptionRecord->ExceptionInformation[1]);
            }

            if (s_lastContext) {
                std::printf("[CRASH-HANDLER] Last Guest PC: 0x%08X, RA: 0x%08X, SP: 0x%08X\n",
                            s_lastContext->pc, getRegU32(s_lastContext, 31), getRegU32(s_lastContext, 29));
            }
            std::printf("=======================================================\n");
            std::fflush(stdout);
        }
        return EXCEPTION_CONTINUE_SEARCH;
    }
#endif

    void applyNfsOverrides(PS2Runtime& runtime)
    {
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

        if (const char* diag = std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] Diagnostics mode enabled (NFSMW_DIAG=%s)\n", diag);
            runtime.setMissingFunctionPolicy(PS2Runtime::MissingFunctionPolicy::SkipCallDebug);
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
        runtime.registerFunction(0x00223700u, override_ctor_0x00223700);
        runtime.registerFunction(0x001ED8B8u, override_ctor_0x001ED8B8);
        runtime.registerFunction(0x001C2080u, override_ctor_0x001C2080);
        runtime.registerFunction(0x00188E98u, override_ctor_0x00188E98);
        runtime.registerFunction(0x00182D48u, override_ctor_0x00182D48);
        runtime.registerFunction(0x0017F828u, override_ctor_0x0017F828);
        runtime.registerFunction(0x00164BB8u, override_ctor_0x00164BB8);
        runtime.registerFunction(0x00158600u, override_ctor_0x00158600);
        runtime.registerFunction(0x0014F320u, override_ctor_0x0014F320);

        // Leaf virtual method and helper overrides (from tail of sub_0013BE90)
        runtime.registerFunction(0x0013E8A0u, override_sub_0013E8A0);
        runtime.registerFunction(0x0013E8A8u, override_sub_0013E8A8);
        runtime.registerFunction(0x0013E8B0u, override_sub_0013E8B0);
        runtime.registerFunction(0x0013E8B8u, override_sub_0013E8B8);

        // Container inline growth & noop helper overrides (ELF-wide auto-generated tables)
        for (uint32_t addr : s_allContainerGrows) {
            runtime.registerFunction(addr, override_container_grow);
        }
        for (uint32_t addr : s_allReferencedNoops) {
            runtime.registerFunction(addr, override_container_noop);
        }

        // Hardware CDVD overrides (prevents hang in sceCdInit / sceSifBindRpc retry loop)
        runtime.registerFunction(0x00495930u, override_sceSifStopDma);
        runtime.registerFunction(0x0049B8E0u, override_sub_0049B8E0);
        runtime.registerFunction(0x0049B988u, override_sub_0049B988);
        runtime.registerFunction(0x0049A0D0u, override_sub_0049A0D0);
        runtime.registerFunction(0x0049A120u, override_sub_0049A120); // sceSifSendCmd wrapper
        runtime.registerFunction(0x0049A990u, override_sub_0049A990); // Kernel MMIO write (eret)
        runtime.registerFunction(0x0049AA00u, override_sub_0049AA00); // T2_COUNT write
        runtime.registerFunction(0x0049AA10u, override_sub_0049AA10); // T2_MODE write
        runtime.registerFunction(0x0049AA20u, override_sub_0049AA20); // T2_COMP write

        // SIF RPC subsystem overrides (IOP not running, must stub all RPC calls)
        runtime.registerFunction(0x00490960u, override_sub_00490960);    // sceSifSetCmdBuffer
        runtime.registerFunction(0x00490890u, override_sub_00490890);    // sceSifSetCmdBuffer variant
        runtime.registerFunction(0x00490510u, override_sub_00490510);    // sceSifRegisterCmd
        runtime.registerFunction(0x004A4398u, override_sceCdInit);
        runtime.registerFunction(0x004A4678u, override_sceCdDiskReady);
        runtime.registerFunction(0x004A4D90u, override_sceCdSuccess); // sceCdStandby
        runtime.registerFunction(0x004A4F70u, override_sceCdSuccess); // sceCdStop
        runtime.registerFunction(0x004A5008u, override_sceCdSuccess); // sceCdPause
        runtime.registerFunction(0x004A50A0u, override_sceCdGetDiskType);
        runtime.registerFunction(0x004A5158u, override_sceCdStatus);
        runtime.registerFunction(0x004A5210u, override_sceCdGetError);
        runtime.registerFunction(0x004A52E0u, override_sceCdSuccess); // sceCdBreak
        runtime.registerFunction(0x004A41B8u, override_sceCdSync);    // sceCdSync (real Sony SDK address)

        // libpad joypad overrides (replaces fake sceCd registrations)
        runtime.registerFunction(0x004A5720u, override_padGetInfo);
        runtime.registerFunction(0x004A5808u, override_padGetState);
        runtime.registerFunction(0x004A5A20u, override_padRead);

        // Native memory routines
        runtime.registerFunction(0x00491600u, override_memset);
        runtime.registerFunction(0x00491604u, override_memset);
        runtime.registerFunction(0x004915E0u, override_bzero);
        runtime.registerFunction(0x004912B0u, override_memcpy);
        runtime.registerFunction(0x004A6808u, override_strcat);
        runtime.registerFunction(0x004A6C24u, override_strcpy);
        runtime.registerFunction(0x004A6AD8u, override_strncpy);
        runtime.registerFunction(0x004A73C8u, override_strlen);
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
        runtime.registerFunction(0x00163808u, override_sub_00163808); // SymbolTable::Add
        runtime.registerFunction(0x00327D50u, override_sub_00327D50);
        runtime.registerFunction(0x004902D0u, override_sub_004902D0);

        // Fallthrough function bridges and SIMD memory overrides
        runtime.registerFunction(0x0015BA50u, override_sub_0015BA50);
        runtime.registerFunction(0x0015BA54u, override_sub_0015BA50);
        runtime.registerFunction(0x0015BAB0u, override_sub_0015BAB0);
        runtime.registerFunction(0x0015BB60u, override_sub_0015BB60);
        runtime.registerFunction(0x00201B58u, override_sub_00201B58);
        runtime.registerFunction(0x001A5F98u, override_sub_001A5F98);
        runtime.registerFunction(0x0015E070u, override_fast_memset);
        runtime.registerFunction(0x0015E08Cu, override_fast_memset);
        runtime.registerFunction(0x00385F30u, override_sub_00385F30);
        runtime.registerFunction(0x00385450u, override_sub_00385450);
        runtime.registerFunction(0x00497140u, override_sub_00497140);
        runtime.registerFunction(0x004BA9E0u, override_divdi3);
        runtime.registerFunction(0x004BA9FCu, override_divdi3);
        runtime.registerFunction(0x004BAFB0u, override_moddi3);

        // Bob Jenkins string hashing overrides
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
        runtime.registerFunction(0x00386A58u, override_sub_00386A58);
        runtime.registerFunction(0x00322F58u, override_sub_00322F58);
        runtime.registerFunction(0x004907B8u, override_sub_004907B8);
        runtime.registerFunction(0x0018CF30u, override_sub_0018CF30);
        runtime.registerFunction(0x0018CF58u, override_sub_0018CF58);
        runtime.registerFunction(0x00146CD0u, override_sub_00146CD0);
        runtime.registerFunction(0x00146CD8u, override_sub_00146CD0);
        runtime.registerFunction(0x0019E188u, override_sub_0019E188);
        runtime.registerFunction(0x0019E1E8u, override_sub_0019E1E8);
        runtime.registerFunction(0x001A2668u, override_sub_001A2668);
        runtime.registerFunction(0x0019E110u, override_sub_0019E110);
        runtime.registerFunction(0x00494110u, override_sub_00494110);

        // SIF RPC completion overrides (prevent EE threads from hanging on IOP RPC replies)
        runtime.registerFunction(0x004904A8u, override_sceSifWaitRpc);
        runtime.registerFunction(0x00490400u, override_sceSifCheckStatRpc);
        runtime.registerFunction(0x004973B8u, override_sub_004973B8);
        runtime.registerFunction(0x004979F8u, override_sceSifBindRpc);
        runtime.registerFunction(0x00497BC8u, override_sub_00497BC8);
        runtime.registerFunction(0x00497DC0u, override_sub_00497DC0);

        // Synchronization & scheduler diagnostics
        runtime.registerFunction(0x004956A0u, override_WaitSema);
        runtime.registerFunction(0x00495680u, override_SignalSema);
        runtime.registerFunction(0x00495580u, override_SleepThread);

        // Mutex / Critical Section overrides (single-threaded PC host, prevents deadlocks)
        runtime.registerFunction(0x00490BE8u, override_sub_00490BE8); // MutexInit
        runtime.registerFunction(0x00490C30u, override_sub_00490C30); // MutexDelete
        runtime.registerFunction(0x00490C50u, override_sub_00490C50); // MutexLock
        runtime.registerFunction(0x00490D38u, override_sub_00490D38); // MutexUnlock

        // Registered object lookup safeguard
        runtime.registerFunction(0x0031A970u, override_sub_0031A970);
        runtime.registerFunction(0x0031AA28u, override_sub_0031AA28);
        runtime.registerFunction(0x00154008u, override_sub_00154008);

        // JoyLog subsystem overrides (disable debug playback stream, instant completion)
        runtime.registerFunction(0x003194C0u, override_sub_003194C0);
        runtime.registerFunction(0x00319970u, override_sub_00319970);
        runtime.registerFunction(0x00318A70u, override_sub_00318A70);

        // Environment / Lighting initialization overrides
        runtime.registerFunction(0x001F0E00u, override_sub_001F0E00);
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
        runtime.registerFunction(0x00242F98u, override_sub_00242F98);
        runtime.registerFunction(0x002A1718u, override_sub_002A1718);
        runtime.registerFunction(0x00462E20u, override_sub_00462E20);
        runtime.registerFunction(0x0015B678u, override_sub_0015B678);
        runtime.registerFunction(0x0015B650u, override_sub_0015B650);
        runtime.registerFunction(0x002088A8u, override_sub_002088A8);
        runtime.registerFunction(0x002082E0u, override_sub_002082E0);
        runtime.registerFunction(0x00313490u, override_sub_00313490);
        runtime.registerFunction(0x004A8558u, override_sub_004A8558);
        runtime.registerFunction(0x002DC658u, override_sub_002DC658);
        runtime.registerFunction(0x00313650u, override_sub_00313650);
        runtime.registerFunction(0x00312D78u, override_sub_00312D78);
        runtime.registerFunction(0x00317560u, override_sub_00317560);
        runtime.registerFunction(0x00317598u, override_sub_00317598);
        runtime.registerFunction(0x00317160u, override_sub_00317160);
        runtime.registerFunction(0x00315178u, override_sub_00315178);
        runtime.registerFunction(0x00156470u, override_sub_00156470);
        runtime.registerFunction(0x001564F0u, override_sub_001564F0);
        runtime.registerFunction(0x00317420u, override_sub_00317420);
        runtime.registerFunction(0x0031A570u, override_sub_0031A570);
        runtime.registerFunction(0x00314978u, override_sub_00314978);
        runtime.registerFunction(0x00314950u, override_sub_00314950);
        runtime.registerFunction(0x00314838u, override_sub_00314838);
        runtime.registerFunction(0x003145D8u, override_sub_003145D8);
        runtime.registerFunction(0x003140D8u, override_sub_003140D8);
        runtime.registerFunction(0x004B9750u, override_sub_004B9750);
        runtime.registerFunction(0x004B9800u, override_sub_004B9800);
        runtime.registerFunction(0x0015E070u, override_sub_0015E070);
        runtime.registerFunction(0x0028E248u, override_sub_0028E248);
        runtime.registerFunction(0x00385FF0u, override_sub_00385FF0);
        runtime.registerFunction(0x00386910u, override_sub_00386910);
        runtime.registerFunction(0x0048C898u, override_sub_0048C898);
        runtime.registerFunction(0x00164BB8u, override_sub_00164BB8);

        // CSIS Sound Subsystem Allocator and vtable method overrides
        runtime.registerFunction(0x001C63B8u, override_sub_001C63B8);
        runtime.registerFunction(0x001C6370u, override_sub_001C6370);
        runtime.registerFunction(0x001A9F58u, override_sub_001A9F58);
        runtime.registerFunction(0x001A9F60u, override_sub_001A9F58);
        runtime.registerFunction(0x001A98D8u, override_sub_001A9F58);
        runtime.registerFunction(0x001AA318u, override_sub_001AA318);
        runtime.registerFunction(0x001A98E0u, override_sub_001A98E0);
        runtime.registerFunction(0x001A9CC8u, override_sub_001A9F58);
        runtime.registerFunction(0x001A9CE0u, override_sub_001AA318);

        // Memory pool & thread synchronization bridges
        runtime.registerFunction(0x00160FA0u, override_sub_00160FA0);
        runtime.registerFunction(0x00161F70u, override_sub_00161F70);
        runtime.registerFunction(0x00162AA8u, override_sub_00162AA8);
        runtime.registerFunction(0x00243B90u, override_sub_00243B90);
        runtime.registerFunction(0x00293370u, override_sub_00293370);
        runtime.registerFunction(0x0029C1A8u, override_sub_0029C1A8);
        runtime.registerFunction(0x002A1FF8u, override_sub_002A1FF8);
        runtime.registerFunction(0x002A2008u, override_sub_002A2008);
        runtime.registerFunction(0x00317EF8u, override_sub_00317EF8);
        runtime.registerFunction(0x001FE000u, override_sub_001FE000);
        runtime.registerFunction(0x0020B2E8u, override_sub_0020B2E8);
        runtime.registerFunction(0x0015B750u, override_sub_0015B750);
        runtime.registerFunction(0x0015B758u, override_sub_0015B758);
        runtime.registerFunction(0x0015B760u, override_sub_0015B760);
        runtime.registerFunction(0x00164E20u, override_sub_0015B760);
        runtime.registerFunction(0x00164E28u, override_sub_0015B758);
        runtime.registerFunction(0x00164E30u, override_sub_0015B750);
        runtime.registerFunction(0x00164E38u, override_sub_00164E38);
        runtime.registerFunction(0x00315EA8u, override_sub_00315EA8);
        runtime.registerFunction(0x00327CB0u, override_sub_00327CB0);
    }
}

PS2_REGISTER_GAME_OVERRIDE(
    "Need for Speed: Most Wanted (SLES-53857)",
    "SLES_538.57",
    nfsmw::GAME_ENTRY_POINT,
    0u,
    nfsmw::applyNfsOverrides
)
