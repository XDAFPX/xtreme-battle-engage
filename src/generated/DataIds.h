#pragma once

namespace Fighter
{
    enum class AbilityId : int
    {
        none = -1,
        dash = 0,
        parry = 1,
        rain = 2,
        spiral = 3,
        count = 4
    };
}

namespace Fighter
{
    enum class CharacterId : int
    {
        none = -1,
        facless = 0,
        kung_furi = 1,
        kung_king = 2,
        count = 3
    };
}
