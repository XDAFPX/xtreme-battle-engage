#include "AppManager.h"
#include "BulletDrawer.h"
#include "CubeSpace.h"

using namespace Cubios;

void BulletDrawer::Draw(const Game::BulletStore &store, int slot, int angle)
{
    for (int i = 0; i < store.count; ++i)
    {
        float lx;
        float ly;
        float r = store.collider[i].radius;

        CubeSpace::WorldToLocal(slot, angle, store.position[i].x, store.position[i].y, lx, ly);

        if (lx + r < 0.0f || lx - r > CubeSpace::kCell || ly + r < 0.0f || ly - r > CubeSpace::kCell)
        {
            continue;
        }

        GFX_drawRectangle((int32_t)(lx - r), (int32_t)(ly - r), (int32_t)(2.0f * r), (int32_t)(2.0f * r), store.look[i].color);
    }
}
