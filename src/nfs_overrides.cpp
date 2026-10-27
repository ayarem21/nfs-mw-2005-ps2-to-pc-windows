// ==============================================================================
// Need for Speed: Most Wanted (PS2 Static Recompilation - PC Port)
// Game Overrides and Diagnostics
// ==============================================================================

#include "nfs_overrides.h"
#include "nfs_config.h"
#include "game_overrides.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>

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

    void applyNfsOverrides(PS2Runtime& runtime)
    {
        std::printf("[nfsmw-override] Registering overrides for %s (%s)...\n",
                    GAME_TITLE, GAME_SERIAL);

        if (const char* diag = std::getenv("NFSMW_DIAG")) {
            std::printf("[nfsmw-override] Diagnostics mode enabled (NFSMW_DIAG=%s)\n", diag);
        }
    }
}

PS2_REGISTER_GAME_OVERRIDE(
    "Need for Speed: Most Wanted (SLES-53857)",
    "SLES_538.57",
    nfsmw::GAME_ENTRY_POINT,
    0u,
    nfsmw::applyNfsOverrides
)
