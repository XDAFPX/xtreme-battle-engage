#include <cstdio>

#include "AppManager.h"
#include "Gfx.h"
#include "DebugDrawer.h"
#include "CubeSpace.h"

using namespace Cubios;
using namespace Cubios::Gfx;

void DebugDrawer::SlotLabel(int slot, int angle)
{
    char label[16];
    snprintf(label, sizeof(label), "%d.%d", slot / CubeSpace::kPositionsPerFace, slot % CubeSpace::kPositionsPerFace);
    GFX_drawText(120, 200, 20, angle, text_align_t::TEXT_ALIGN_CENTER, Colors::cyan, label);
}

void DebugDrawer::Axes(int slot, int angle)
{
    float cx;
    float cy;
    float ox;
    float oy;
    float rx;
    float ry;
    float dx;
    float dy;

    CubeSpace::LocalToWorld(slot, angle, CubeSpace::kCell * 0.5f, CubeSpace::kCell * 0.5f, cx, cy);

    CubeSpace::WorldToLocal(slot, angle, cx, cy, ox, oy);
    CubeSpace::WorldToLocal(slot, angle, cx + 60.0f, cy, rx, ry);
    CubeSpace::WorldToLocal(slot, angle, cx, cy - 60.0f, dx, dy);

    GFX_drawLine((int32_t)ox, (int32_t)oy, (int32_t)rx, (int32_t)ry, 4, 0xFFFF0000);
    GFX_drawLine((int32_t)ox, (int32_t)oy, (int32_t)dx, (int32_t)dy, 4, 0xFF00FF00);
}

void DebugDrawer::Twist(int angle)
{
    TOPOLOGY_twistInfo_t lastTwist;
    TOPOLOGY_getTwist(&lastTwist);

    char label[16];
    snprintf(label, sizeof(label), "%d.%d", lastTwist.direction, lastTwist.screen);
    GFX_drawText(120, 200, 20, angle, text_align_t::TEXT_ALIGN_BOTTOM_CENTER, Colors::yellow, label);
}

void DebugDrawer::Hits(int hits)
{
    char text[16];
    snprintf(text, sizeof(text), "%d", hits);
    GFX_drawText(120, 40, 20, 0, text_align_t::TEXT_ALIGN_CENTER, Colors::white, text);
}
