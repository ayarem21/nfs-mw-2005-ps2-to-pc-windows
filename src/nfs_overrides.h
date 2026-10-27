#pragma once

#include <cstdint>

class PS2Runtime;
struct R5900Context;

namespace nfsmw
{
    // Головна точка реєстрації оверрайдів для Need for Speed Most Wanted
    void applyNfsOverrides(PS2Runtime& runtime);

    // Допоміжні утиліти роботи з гостьовою пам'яттю
    uint32_t readGuest32(const uint8_t* rdram, uint32_t addr);
    void writeGuest32(uint8_t* rdram, uint32_t addr, uint32_t value);
}
