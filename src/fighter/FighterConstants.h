#pragma once

#include <cstdint>

namespace Fighter {

    constexpr int kMaxFighters = 8;
    constexpr int kMinFighters = 2;
    constexpr int kBackgrouds = 4;
    constexpr int kScreensPerModule = 3;
    constexpr int kTotalModules = 8;
    constexpr int kTotalScreens = 24;
    constexpr float kScreenResolution = 240.0f;
    constexpr float kDefaultFighterRadius = 24.0f;

    enum class SceneId : uint8_t {
        Splash = 0,
        CharacterSelect = 1,
        Battle = 2,
        Results = 3,
        Count
    };

    enum class BackgroundTheme : uint8_t {
        DefaultWalls = 1,
        DarkArena = 2,
        CyberDojo = 3,
        EngageChamber = 4
    };

    enum class FighterState : uint8_t {
        Idle = 0,
        Walking = 1,
        Attacking = 2,
        Dashing = 3,
        Parrying = 4,
        Hit = 5,
        Stunned = 6,
        Defeated = 7
    };

}  // namespace Fighter