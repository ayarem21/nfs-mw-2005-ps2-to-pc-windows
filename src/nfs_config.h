#pragma once
#include <cstdint>

// ==============================================================================
// Need for Speed: Most Wanted (PS2 Static Recompilation - PC Port)
// Config & Feature Flags
// ==============================================================================

namespace nfsmw
{
    // Ідентифікатори версії гри
    constexpr const char* GAME_TITLE = "Need for Speed: Most Wanted (Black Edition)";
    constexpr const char* GAME_SERIAL = "SLES-53857";
    constexpr uint32_t GAME_ENTRY_POINT = 0x00436270u;

    // Налаштування дисплея та кадрів
    constexpr uint32_t DEFAULT_INTERNAL_WIDTH = 1280;
    constexpr uint32_t DEFAULT_INTERNAL_HEIGHT = 720;
    constexpr float DEFAULT_TARGET_FPS = 60.0f;

    // Діагностичні прапорці
    struct Diagnostics
    {
        bool enableVerboseLogs = false;
        bool traceDirectCalls = false;
        bool traceAudioStreams = false;
        bool dumpMissingTextures = false;
    };
}
