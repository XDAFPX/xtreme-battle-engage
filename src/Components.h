#pragma once

#include <cstdint>

namespace Game
{
    struct Position
    {
        float x;
        float y;

        Position(float px = 0.0f, float py = 0.0f) : x(px), y(py)
        {
        }
    };


    struct Motion
    {
        float vx;
        float vy;

        Motion(float x = 0.0f, float y = 0.0f) : vx(x), vy(y)
        {
        }
    };

    struct Collider
    {
        float radius;

        Collider(float r = 0.0f) : radius(r)
        {
        }
    };

    struct Ultimate
    {
        float ultimate;

        Ultimate(float u = 0.0f) : ultimate(u)
        {
        }
    };
    struct Health
    {
        float health;

        Health(float h = 0.0f) : health(h)
        {
        }
    };

    struct Look
    {
        uint32_t color;

        Look(uint32_t c = 0xFFFFFFFF) : color(c)
        {
        }
    };

    struct SpriteAsset
    {
        std::string spriteID;

        SpriteAsset(std::string u = "null") : spriteID(u)
        {
        }
    };

    struct Bullet
    {
        Position position;
        Motion motion;
        Collider collider;
        Look look;
    };
}
