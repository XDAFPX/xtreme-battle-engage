#pragma once

#include <cstdint>

#include "DataIds.h"

namespace Fighter
{
    constexpr int kAbilityDefCount = 4;

    struct AbilityDef
    {
        int cooldown_ms;
        int damage;
    };

    extern const AbilityDef kAbilityDefs[kAbilityDefCount];

    inline const AbilityDef &GetAbilityDef(AbilityId id)
    {
        return kAbilityDefs[(int) id];
    }
}
