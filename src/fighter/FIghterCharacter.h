#pragma once

#include "../Components.h"
#include "../generated/CharactersData.h"
namespace Fighter {

struct FighterCharacter {

    Game::Position pos;
    Game::Motion vel;
    Game::Look look;
    Game::Health health;
    Game::Ultimate ultimate;
    const Fighter::CharacterDef definition;

    


};

}  // namespace Fighter