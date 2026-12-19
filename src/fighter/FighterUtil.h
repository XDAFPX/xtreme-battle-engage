#pragma once

#include "FighterData.h"
#include "FighterCharacter.h"
#include "FighterConstants.h"

namespace Fighter
{
    inline bool DataValid(const FighterData &data)
    {
        int count  = CountFighters(data);
        return count > kMinFighters && data.background > 0 && data.background <= kBackgrouds;
    }

    inline bool CharacterValid(const FighterCharacter &character)
    {
        return character.id != CharacterId::none && character.health.health >= 0;
    }

    inline int CountFighters(const FighterData &data)
    {
        int count = 0;

        for (const FighterCharacter &character : data.characters)
        {
            if (CharacterValid(character))
            {
                ++count;
            }
        }

        return count;
    }

    inline FighterData DefaultData()
    {
        return FighterData{};
    }

}