#pragma once

#include <cstdint>
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"

namespace nfsmw
{
    // Main override registration entry point
    void applyNfsOverrides(PS2Runtime& runtime);

    // Guest memory helper accessors
    uint32_t readGuest32(const uint8_t* rdram, uint32_t addr);
    void writeGuest32(uint8_t* rdram, uint32_t addr, uint32_t value);
}
