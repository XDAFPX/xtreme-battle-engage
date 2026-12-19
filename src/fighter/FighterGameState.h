#pragma once

#include <array>
#include <cstdint>

#include "FighterData.h"
#include "FighterConstants.h"
#include "FighterUtil.h"
#include "Gfx.h"

namespace Fighter {

class FighterGameState {
public:
    FighterGameState();
    explicit FighterGameState(const FighterData &data);
    virtual ~FighterGameState();

    // Scene & Character Management
    void loadScene(SceneId scene, int backgroundTheme = 1);
    void setBackground(int backgroundTheme);
    int spawnCharacter(CharacterId id, float worldX, float worldY, int slot = 0);
    void spawnDefaultCharacters(int count = 2);

    // Lifecycle
    virtual void draw(int slot, int angle);
    virtual void tick(uint32_t currentTime, uint32_t deltaTime, const Cubios::TOPOLOGY_twistInfo_t &twist, uint32_t twist_tick);
    virtual void onTwist(const Cubios::TOPOLOGY_twistInfo_t &twist);

    // Accessors
    const FighterData& getData() const { return current; }
    FighterData& getData() { return current; }
    void setData(const FighterData &data) { current = data; }

private:
    FighterData current;
    uint32_t lastTickTime = 0;
};

}  // namespace Fighter