#include "BulletSystems.h"
#include "CubeSpace.h"

namespace Game
{
    namespace
    {
        const uint32_t kMaxStepMs = 100;
    }

    void MovementSystem(BulletStore &store, uint32_t deltaTime)
    {
        if (deltaTime > kMaxStepMs)
        {
            deltaTime = kMaxStepMs;
        }

        float dt = deltaTime * 0.001f;
        int i = 0;

        while (i < store.count)
        {
            Position &p = store.position[i];
            Motion &m = store.motion[i];

            if (CubeSpace::Advance(p.x, p.y, m.vx, m.vy, dt))
            {
                ++i;
            }
            else
            {
                store.Remove(i);
            }
        }
    }

    bool CollisionSystem(const BulletStore &store, float px, float py, float pr)
    {
        for (int i = 0; i < store.count; ++i)
        {
            float dx = store.position[i].x - px;
            float dy = store.position[i].y - py;
            float reach = store.collider[i].radius + pr;

            if (dx * dx + dy * dy <= reach * reach)
            {
                return true;
            }
        }

        return false;
    }
}
