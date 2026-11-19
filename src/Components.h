#pragma once

#include <cstdint>

namespace Game
{
    struct Position
    {
        float x;
        float y;
    };

    struct Motion
    {
        float vx;
        float vy;
    };

    struct Collider
    {
        float radius;
    };

    struct Look
    {
        uint32_t color;
    };

    struct Bullet
    {
        Position position;
        Motion motion;
        Collider collider;
        Look look;
    };
}
