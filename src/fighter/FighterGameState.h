#pragma once

#include <array>

#include "FighterData.h"
#include "Gfx.h"

namespace Fighter {

class FighterGameState {
   public:
    FighterGameState(const FighterData &data);
    virtual ~FighterGameState();
    virtual void draw(int slot, int angle);
    virtual void tick(uint32_t currentTime, uint32_t deltaTime, const Cubios::TOPOLOGY_twistInfo_t &twist, uint32_t twist_tick);


   private:
    FighterData current;
};
}  // namespace Fighter