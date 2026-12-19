

#include "FighterGameState.h"
#include <cmath>
#include <math.h>
#include "FighterDrawer.h"
#include "FighterUtil.h"
#include "CubeSpace.h"

namespace Fighter {

FighterGameState::FighterGameState()
    : current(DefaultData()), lastTickTime(0)
{
}

FighterGameState::FighterGameState(const FighterData &data)
    : current(data), lastTickTime(0)
{
}

FighterGameState::~FighterGameState()
{
}

void FighterGameState::loadScene(SceneId scene, int backgroundTheme)
{
    LoadScene(current, scene, backgroundTheme);
}

void FighterGameState::setBackground(int backgroundTheme)
{
    SetBackground(current, backgroundTheme);
}

int FighterGameState::spawnCharacter(CharacterId id, float worldX, float worldY, int slot)
{
    return SpawnCharacter(current, id, worldX, worldY, slot);
}

void FighterGameState::spawnDefaultCharacters(int count)
{
    SpawnDefaultSceneFighters(current, count);
}

void FighterGameState::draw(int slot, int angle)
{
    FighterDrawer::draw(current, slot, angle);
}

void FighterGameState::onTwist(const Cubios::TOPOLOGY_twistInfo_t &twist)
{
    (void)twist;
    // On twist input, the main 0 0 screen stays at the same position and the game reorientates to that
    // Realign active fighter slots and facing directions to anchor with the front 2x2 face panels (slots 0..3)
    for (auto &c : current.characters) {
        if (!c.active) continue;
        if (c.pos.x < 480.0f && c.pos.y < 480.0f) {
            c.slot = 0;
        }
    }
}

void FighterGameState::tick(uint32_t currentTime, uint32_t deltaTime, const Cubios::TOPOLOGY_twistInfo_t &twist, uint32_t twist_tick)
{
    (void)twist;
    (void)twist_tick;

    if (current.isPaused) {
        return;
    }

    current.gameTick++;
    current.matchTimeMs += deltaTime;
    lastTickTime = currentTime;

    float dt = static_cast<float>(deltaTime) / 1000.0f;
    if (dt > 0.1f) {
        dt = 0.1f; // Clamp large delta
    }

    // Update active characters
    for (auto &c : current.characters) {
        if (!c.active) {
            continue;
        }

        // Advance Anm2 character animation timeline
        c.updateAnimation(dt);

        // If character has velocity, advance through CubeSpace topology
        if (std::abs(c.vel.vx) > 0.001f || std::abs(c.vel.vy) > 0.001f) {
            CubeSpace::Advance(c.pos.x, c.pos.y, c.vel.vx, c.vel.vy, dt);
            c.facingAngle = atan2f(c.vel.vy, c.vel.vx);
            if (c.state == FighterState::Idle) {
                c.setState(FighterState::Walking);
            }
        } else if (c.state == FighterState::Walking) {
            c.setState(FighterState::Idle);
        }

        // Handle states
        if (c.health.health <= 0.0f && c.state != FighterState::Defeated) {
            c.setState(FighterState::Defeated);
        }

        // Slight passive ultimate gain over time
        if (c.state != FighterState::Defeated && c.ultimate.ultimate < c.maxUltimate) {
            c.ultimate.ultimate += dt * 2.0f; // +2% per second
            if (c.ultimate.ultimate > c.maxUltimate) {
                c.ultimate.ultimate = c.maxUltimate;
            }
        }
    }

    current.activeFighterCount = CountFighters(current);
}

}  // namespace Fighter
