#pragma once

#include <cstdint>

#include "BulletStore.h"

namespace Game
{
    void MovementSystem(BulletStore &store, uint32_t deltaTime);
    bool CollisionSystem(const BulletStore &store, float px, float py, float pr);
}
