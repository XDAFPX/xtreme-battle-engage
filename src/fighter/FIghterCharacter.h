#pragma once

#include <cstdint>
#include "../Components.h"
#include "../generated/CharactersData.h"
#include "FighterConstants.h"
#include "../anm2/Anm2.h"

namespace Fighter {

struct FighterCharacter {
    CharacterId id = CharacterId::none;
    bool active = false;
    int index = -1;
    int slot = 0;

    Game::Position pos{0.0f, 0.0f};
    Game::Motion vel{0.0f, 0.0f};
    Game::Look look{0xFFFFFFFF};
    Game::Health health{100.0f};
    Game::Ultimate ultimate{0.0f};
    Game::Collider collider{kDefaultFighterRadius};

    FighterState state = FighterState::Idle;
    float maxHealth = 100.0f;
    float maxUltimate = 100.0f;
    float speed = 80.0f;
    float damage = 10.0f;

    const Fighter::CharacterDef* definition = nullptr;
    const char* spriteAsset = "g_soul_1.png";
    uint32_t animationTick = 0;
    float facingAngle = 0.0f;

    Anm2::Player animPlayer;

    void reset() {
        id = CharacterId::none;
        active = false;
        index = -1;
        slot = 0;
        pos = Game::Position{0.0f, 0.0f};
        vel = Game::Motion{0.0f, 0.0f};
        look = Game::Look{0xFFFFFFFF};
        health = Game::Health{0.0f};
        ultimate = Game::Ultimate{0.0f};
        collider = Game::Collider{kDefaultFighterRadius};
        state = FighterState::Idle;
        maxHealth = 0.0f;
        maxUltimate = 100.0f;
        speed = 0.0f;
        damage = 0.0f;
        definition = nullptr;
        spriteAsset = nullptr;
        animationTick = 0;
        facingAngle = 0.0f;
        animPlayer.stop();
    }

    void setState(FighterState newState) {
        if (state == FighterState::Defeated && newState != FighterState::Idle) {
            return;
        }
        state = newState;
        switch (newState) {
            case FighterState::Idle:
                animPlayer.play("Float");
                break;
            case FighterState::Walking:
                animPlayer.play("Walk");
                break;
            case FighterState::Attacking:
            case FighterState::Dashing:
            case FighterState::Parrying:
                animPlayer.play("Attack", true);
                break;
            case FighterState::Hit:
            case FighterState::Stunned:
                animPlayer.play("Hit", true);
                break;
            case FighterState::Defeated:
                animPlayer.play("Defeated", true);
                break;
        }
    }

    void updateAnimation(float dt) {
        if (!active) return;
        animPlayer.update(dt);
        animationTick++;

        if (animPlayer.isFinished() && state != FighterState::Defeated) {
            if (std::abs(vel.vx) > 1.0f || std::abs(vel.vy) > 1.0f) {
                setState(FighterState::Walking);
            } else {
                setState(FighterState::Idle);
            }
        }
    }

    void spawn(CharacterId charId, int charIndex, float worldX, float worldY, int spawnSlot = 0) {
        id = charId;
        active = true;
        index = charIndex;
        slot = spawnSlot;
        pos = Game::Position{worldX, worldY};
        vel = Game::Motion{0.0f, 0.0f};
        state = FighterState::Idle;
        animationTick = 0;
        facingAngle = 0.0f;

        if (charId != CharacterId::none && static_cast<int>(charId) >= 0 && static_cast<int>(charId) < kCharacterDefCount) {
            const CharacterDef &def = GetCharacterDef(charId);
            definition = &def;
            maxHealth = static_cast<float>(def.max_health);
            health.health = maxHealth;
            maxUltimate = static_cast<float>(def.max_ultimate);
            ultimate.ultimate = 0.0f;
            speed = 80.0f;
            damage = 10.0f;
            spriteAsset = (def.sprite != nullptr) ? def.sprite : "g_soul_1.png";
        } else {
            definition = nullptr;
            maxHealth = 100.0f;
            health.health = 100.0f;
            maxUltimate = 100.0f;
            ultimate.ultimate = 0.0f;
            speed = 80.0f;
            damage = 10.0f;
            spriteAsset = "g_soul_1.png";
        }

        // Color coding by fighter index
        switch (charIndex) {
            case 0: look.color = 0xFFFF4444; break; // Red
            case 1: look.color = 0xFF4488FF; break; // Blue
            case 2: look.color = 0xFF44FF44; break; // Green
            case 3: look.color = 0xFFFFFF44; break; // Yellow
            case 4: look.color = 0xFFFF44FF; break; // Magenta
            case 5: look.color = 0xFF44FFFF; break; // Cyan
            case 6: look.color = 0xFFFF8844; break; // Orange
            case 7: look.color = 0xFFAAAAFF; break; // Purple
            default: look.color = 0xFFFFFFFF; break;
        }

        collider.radius = kDefaultFighterRadius;

        // Initialize Anm2 animation player with default character actor
        Anm2::AssetManager::getInstance().initDefaults();
        const Anm2::AnimatedActor* actor = Anm2::AssetManager::getInstance().getDefaultCharacterActor();
        if (actor) {
            animPlayer.setActor(actor);
            animPlayer.play("Float");
        }
    }
};

}  // namespace Fighter