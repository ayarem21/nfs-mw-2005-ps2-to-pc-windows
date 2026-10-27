// ==============================================================================
// Need for Speed: Most Wanted (PS2 Static Recompilation - PC Port)
// Game Overrides and Diagnostics
// ==============================================================================

#include "nfs_overrides.h"
#include "nfs_config.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>

// Forward declarations для типів PS2Recomp runtime
#ifndef PS2_RUNTIME_TYPES_DEFINED
struct R5900Context {
    uint64_t r[32][2];
    uint32_t pc;
    // Інші поля заповнюються в рантаймі
};
class PS2Runtime {
public:
    using RecompiledFunc = void (*)(uint8_t*, R5900Context*, PS2Runtime*);
    virtual bool replaceFunction(uint32_t guestAddr, RecompiledFunc handler) = 0;
};
#endif

namespace nfsmw
{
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

    // Приклад діагностичного хука на точку входу
    void entryDiag(uint8_t* rdram, R5900Context* ctx, PS2Runtime* runtime)
    {
        std::printf("[nfsmw-diag] NFS MW Entry Point (0x%08X) reached!\n", ctx->pc);
    }

    void applyNfsOverrides(PS2Runtime& runtime)
    {
        std::printf("[nfsmw-override] Реєстрація оверрайдів для %s (%s)...\n",
                    GAME_TITLE, GAME_SERIAL);

        if (const char* diag = std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] Режим розширеної діагностики активовано (NFSMW_DIAG=%s)\n", diag);
        }

        // Тут реєструватимуться замінні обробники під час реверс-інжинірингу
        // runtime.replaceFunction(0x00436270u, entryDiag);
    }
}
