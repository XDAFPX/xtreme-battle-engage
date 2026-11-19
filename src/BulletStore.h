#pragma once

#include <array>

#include "Components.h"

namespace Game
{
    constexpr int kMaxBullets = 1024;

    struct BulletStore
    {
        std::array<Position, kMaxBullets> position;
        std::array<Motion, kMaxBullets> motion;
        std::array<Collider, kMaxBullets> collider;
        std::array<Look, kMaxBullets> look;
        int count = 0;

        bool Spawn(const Bullet &bullet)
        {
            if (count >= kMaxBullets)
            {
                return false;
            }

            int i = count++;

            position[i] = bullet.position;
            motion[i] = bullet.motion;
            collider[i] = bullet.collider;
            look[i] = bullet.look;

            return true;
        }

        void Remove(int index)
        {
            int last = --count;

            position[index] = position[last];
            motion[index] = motion[last];
            collider[index] = collider[last];
            look[index] = look[last];
        }
    };
}
