#include "CharactersData.h"

namespace Fighter
{
    const CharacterDef kCharacterDefs[kCharacterDefCount] =
    {
        {60, 100, "g_soul_1.png", 0, {Fighter::AbilityId::none, Fighter::AbilityId::none, Fighter::AbilityId::none, Fighter::AbilityId::none}},
        {100, 100, "g_soul_1.png", 2, {Fighter::AbilityId::dash, Fighter::AbilityId::parry, Fighter::AbilityId::none, Fighter::AbilityId::none}},
        {120, 150, "g_soul_1.png", 3, {Fighter::AbilityId::spiral, Fighter::AbilityId::rain, Fighter::AbilityId::parry, Fighter::AbilityId::none}}
    };
}
