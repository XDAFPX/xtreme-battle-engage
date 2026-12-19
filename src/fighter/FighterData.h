#pragma once

#include <array>
#include <cstdint>

#include "FIghterCharacter.h"
#include "FighterConstants.h"

namespace Fighter {

struct FighterData {
    std::array<FighterCharacter, kMaxFighters> characters;
    int background = 1;
    SceneId scene = SceneId::Battle;
    int activeFighterCount = 0;
    uint32_t gameTick = 0;
    uint32_t matchTimeMs = 0;
    int winnerIndex = -1;
    bool isPaused = false;

    void reset() {
        for (auto &c : characters) {
            c.reset();
        }
        background = 1;
        scene = SceneId::Battle;
        activeFighterCount = 0;
        gameTick = 0;
        matchTimeMs = 0;
        winnerIndex = -1;
        isPaused = false;
    }
};

}  // namespace Fighter