#pragma once

#include <array>

#include "FighterCharacter.h"
#include "FighterConstants.h"

namespace Fighter {

struct FighterData {
    std::array<FighterCharacter, kMaxFighters> characters;
    int background =0;
};
}  // namespace Fighter