#pragma once

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"

namespace nfsmw
{
    // Main override registration entry point
    void applyNfsOverrides(PS2Runtime& runtime);

    // Diagnostic logging helpers (cached environment checks for zero inner-loop overhead)
    inline bool isDiagEnabled()
    {
        static const bool s_diag = (std::getenv("NFSMW_DIAG") != nullptr);
        return s_diag;
    }

    inline bool isDiagMemEnabled()
    {
        static const bool s_diagMem = (std::getenv("NFSMW_DIAG_MEM") != nullptr);
        return s_diagMem;
    }

    // Guest memory helper accessors
    uint32_t readGuest32(const uint8_t* rdram, uint32_t addr);
    void writeGuest32(uint8_t* rdram, uint32_t addr, uint32_t value);
}

// Global systematic diagnostic macros
#define NFSMW_LOG(...) do { if (nfsmw::isDiagEnabled()) { std::printf(__VA_ARGS__); std::fflush(stdout); } } while(0)
#define NFSMW_LOG_MEM(...) do { if (nfsmw::isDiagMemEnabled()) { std::printf(__VA_ARGS__); std::fflush(stdout); } } while(0)
