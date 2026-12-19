#pragma once

#include "Anm2Data.h"
#include "Anm2Player.h"
#include "Gfx.h"
#include <cstdint>

namespace Anm2 {

struct RenderOptions {
    float customScaleX = 1.0f;
    float customScaleY = 1.0f;
    float customRotation = 0.0f;
    uint32_t colorTint = 0xFFFFFFFF;  // ARGB tint
    bool flipX = false;
    bool flipY = false;
    int screenSlot = -1;  // -1 for no specific slot / global
};

class Renderer {
public:
    // Preloads/caches asset IDs for all spritesheets in the actor
    static void preloadAssets(AnimatedActor& actor);

    // Renders the current evaluated animation state of an Anm2 Player
    static void render(const Player& player, float worldX, float worldY, const RenderOptions& options = RenderOptions{});

    // Renders a specific frame of an actor directly
    static void renderActorFrame(const AnimatedActor& actor, const Animation& anim, int frameTime, float worldX, float worldY, const RenderOptions& options = RenderOptions{});
};

} // namespace Anm2
