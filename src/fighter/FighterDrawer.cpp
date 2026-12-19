#include "FighterDrawer.h"
#include <cmath>
#include <math.h>
#include "AppManager.h"
#include "CubeSpace.h"
#include "../anm2/Anm2.h"

using namespace Cubios;

namespace Fighter {

static inline void DrawSpriteCompat(int32_t x, int32_t y, uint32_t assetId) {
    if (assetId != 0xFFFFFFFF) {
        GFX_drawImage(static_cast<spriteID_t>(assetId), x, y, 255, 0, 100, 100, 0, MIRROR_BLANK);
    }
}

const char* FighterDrawer::getWallAssetForSlot(int slot) {
    if (slot >= 0 && slot < 4) {
        return "g_b_wall_back.png";  // Front (Main 2x2 screen)
    } else if (slot >= 4 && slot < 8) {
        return "g_b_wall_down.png";  // Down / Bottom
    } else if (slot >= 8 && slot < 12) {
        return "g_b_wall_side.png";  // Right
    } else if (slot >= 12 && slot < 16) {
        return "g_b_wall_back.png";  // Back
    } else if (slot >= 16 && slot < 20) {
        return "g_b_wall_side.png";  // Left
    } else if (slot >= 20 && slot < 24) {
        return "g_b_wall_up.png";    // Up / Top
    }
    return "g_b_wall_back.png";
}

void FighterDrawer::drawBackground(int backgroundTheme, int slot, int angle) {
    (void)angle;

    // Face 0 (slots 0..3) is the main 2x2 gameplay area.
    // Other faces (slots 4..23) are decorative sides with wall asset backdrop.
    bool isMainGameScreen = (slot >= 0 && slot < 4);

    if (!isMainGameScreen) {
        // Decorative cube sides: single decor PNG slapped onto them with animated decor
        const char* wallAsset = getWallAssetForSlot(slot);
        uint32_t assetId = GFX_getAssetId(wallAsset);
        if (assetId != 0xFFFFFFFF) {
            DrawSpriteCompat(0, 0, assetId);
        } else {
            GFX_drawRectangle(0, 0, 240, 240, 0xFF14141E);
            GFX_drawRectangle(4, 4, 232, 232, 0xFF1E1E2C);
        }
        return;
    }

    // Main 2x2 screen rendering
    switch (backgroundTheme) {
        case static_cast<int>(BackgroundTheme::DefaultWalls): {
            const char* wallAsset = getWallAssetForSlot(slot);
            uint32_t assetId = GFX_getAssetId(wallAsset);
            if (assetId != 0xFFFFFFFF) {
                DrawSpriteCompat(0, 0, assetId);
            } else {
                // Fallback colored facelet boundary
                GFX_drawRectangle(0, 0, 240, 240, 0xFF181824);
                GFX_drawRectangle(4, 4, 232, 232, 0xFF242436);
            }
            break;
        }
        case static_cast<int>(BackgroundTheme::DarkArena): {
            GFX_drawRectangle(0, 0, 240, 240, 0xFF0D1117);
            // Grid lines
            for (int i = 40; i < 240; i += 40) {
                GFX_drawLine(i, 0, i, 240, 1, 0x33283448);
                GFX_drawLine(0, i, 240, i, 1, 0x33283448);
            }
            break;
        }
        case static_cast<int>(BackgroundTheme::CyberDojo): {
            GFX_drawRectangle(0, 0, 240, 240, 0xFF140A22);
            // Cyber border
            GFX_drawRectangle(2, 2, 236, 236, 0x44FF0055);
            GFX_drawRectangle(6, 6, 228, 228, 0xFF1E1035);
            GFX_drawLine(0, 0, 240, 240, 1, 0x2200FFFF);
            GFX_drawLine(240, 0, 0, 240, 1, 0x2200FFFF);
            break;
        }
        case static_cast<int>(BackgroundTheme::EngageChamber): {
            GFX_drawRectangle(0, 0, 240, 240, 0xFF201205);
            GFX_drawRectangle(8, 8, 224, 224, 0xFF352010);
            GFX_drawRectangle(16, 16, 208, 208, 0x66FF8800);
            break;
        }
        default: {
            GFX_drawRectangle(0, 0, 240, 240, 0xFF1A1A26);
            break;
        }
    }
}

void FighterDrawer::drawCharacter(const FighterCharacter &c, int slot, int angle) {
    if (!c.active || c.health.health <= 0.0f) {
        return;
    }

    float lx = 0.0f;
    float ly = 0.0f;
    float r = c.collider.radius;

    // Transform cube world space to this screen's local space
    CubeSpace::WorldToLocal(slot, angle, c.pos.x, c.pos.y, lx, ly);

    // Visibility test
    if (lx + r < 0.0f || lx - r > CubeSpace::kCell || ly + r < 0.0f || ly - r > CubeSpace::kCell) {
        return;
    }

    int32_t cx = static_cast<int32_t>(lx);
    int32_t cy = static_cast<int32_t>(ly);
    int32_t rad = static_cast<int32_t>(r);

    // Render character via Anm2 Player & Renderer
    Anm2::RenderOptions animOpts;
    animOpts.colorTint = c.look.color;
    animOpts.customRotation = c.facingAngle * (180.0f / 3.14159265f);
    animOpts.flipX = (std::cos(c.facingAngle) < -0.1f);
    animOpts.screenSlot = slot;

    if (c.animPlayer.getActor() != nullptr) {
        Anm2::Renderer::render(c.animPlayer, static_cast<float>(cx), static_cast<float>(cy), animOpts);
    } else {
        // Fallback or decorative fighter body rendering
        if (c.spriteAsset != nullptr) {
            uint32_t spriteId = GFX_getAssetId(c.spriteAsset);
            if (spriteId != 0xFFFFFFFF) {
                DrawSpriteCompat(cx - rad, cy - rad, spriteId);
            } else {
                GFX_drawCircle(cx, cy, rad, 1, c.look.color);
            }
        } else {
            GFX_drawCircle(cx, cy, rad, 1, c.look.color);
        }
    }

    // Outer aura ring based on state
    if (c.state == FighterState::Attacking) {
        GFX_drawCircle(cx, cy, rad + 4, 2, 0x88FF2222);
    } else if (c.state == FighterState::Dashing) {
        GFX_drawCircle(cx, cy, rad + 3, 2, 0x8800FFFF);
    } else if (c.state == FighterState::Parrying) {
        GFX_drawCircle(cx, cy, rad + 5, 2, 0xAAFFFFFF);
    }

    // Direction indicator
    float dirX = std::cos(c.facingAngle);
    float dirY = std::sin(c.facingAngle);
    int32_t pointerX = cx + static_cast<int32_t>(dirX * (r + 6.0f));
    int32_t pointerY = cy + static_cast<int32_t>(dirY * (r + 6.0f));
    GFX_drawLine(cx, cy, pointerX, pointerY, 1, 0xFFFFFFFF);

    // Health bar above fighter
    if (c.maxHealth > 0.0f) {
        int32_t barW = 36;
        int32_t barH = 4;
        int32_t barX = cx - (barW / 2);
        int32_t barY = cy - rad - 8;

        // Health background
        GFX_drawRectangle(barX, barY, barW, barH, 0xFF330000);

        // Health fill
        float healthPct = c.health.health / c.maxHealth;
        if (healthPct < 0.0f) healthPct = 0.0f;
        if (healthPct > 1.0f) healthPct = 1.0f;

        int32_t fillW = static_cast<int32_t>(barW * healthPct);
        uint32_t healthColor = 0xFF00FF44;
        if (healthPct < 0.3f) {
            healthColor = 0xFFFF2222;
        } else if (healthPct < 0.6f) {
            healthColor = 0xFFFFAA00;
        }
        GFX_drawRectangle(barX, barY, fillW, barH, healthColor);

        // Ultimate energy meter
        if (c.maxUltimate > 0.0f && c.ultimate.ultimate > 0.0f) {
            float ultPct = c.ultimate.ultimate / c.maxUltimate;
            if (ultPct > 1.0f) ultPct = 1.0f;
            int32_t ultFillW = static_cast<int32_t>(barW * ultPct);
            GFX_drawRectangle(barX, barY + barH + 1, ultFillW, 2, 0xFF00DDFF);
        }
    }
}

void FighterDrawer::drawCharacters(const FighterData &data, int slot, int angle) {
    for (const auto &character : data.characters) {
        drawCharacter(character, slot, angle);
    }
}

void FighterDrawer::drawUI(const FighterData &data, int slot, int angle) {
    (void)angle;

    if (data.scene == SceneId::Battle) {
        // Subtle corner markers on slots 0, 8, 12, 16, 20, 4 (face centers)
        if (slot % 4 == 0) {
            GFX_drawRectangle(2, 2, 8, 2, 0x88FFFFFF);
            GFX_drawRectangle(2, 2, 2, 8, 0x88FFFFFF);
            GFX_drawRectangle(230, 2, 8, 2, 0x88FFFFFF);
            GFX_drawRectangle(236, 2, 2, 8, 0x88FFFFFF);
        }
    } else if (data.scene == SceneId::CharacterSelect) {
        // Display selection frame on top screens
        GFX_drawRectangle(10, 10, 220, 30, 0x66000000);
        GFX_drawRectangle(10, 10, 220, 2, 0xFFFFCC00);
    } else if (data.scene == SceneId::Results) {
        // Winner celebratory banner on screen 0
        if (slot == 0) {
            GFX_drawRectangle(20, 90, 200, 60, 0xCC111122);
            GFX_drawRectangle(20, 90, 200, 3, 0xFFFFDD00);
            GFX_drawRectangle(20, 147, 200, 3, 0xFFFFDD00);
        }
    }
}

void FighterDrawer::draw(const FighterData &data, int slot, int angle) {
    // 1. Background layer
    drawBackground(data.background, slot, angle);

    // 2. Character entities across game screens
    drawCharacters(data, slot, angle);

    // 3. UI and overlay elements
    drawUI(data, slot, angle);
}

}  // namespace Fighter
