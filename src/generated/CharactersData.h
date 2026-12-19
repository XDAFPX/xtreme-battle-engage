#pragma once

#include <cstdint>

#include "DataIds.h"

namespace Fighter
{
    constexpr int kCharacterDefCount = 3;

    struct CharacterDef
    {
        int max_health;
        int max_ultimate;
        const char *sprite;
        int abilities_count;
        Fighter::AbilityId abilities[4];
    };

    extern const CharacterDef kCharacterDefs[kCharacterDefCount];

    inline const CharacterDef &GetCharacterDef(CharacterId id)
    {
        return kCharacterDefs[(int) id];
    }
}
