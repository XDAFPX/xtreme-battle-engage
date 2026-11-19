#pragma once

#include <cstdint>

#include "CubeSpace.h"
#include "ScreenMap.h"

struct Soul
{
    uint32_t screen;
    uint32_t module;
    float x;
    float y;
    float radius;
    int hits;
    uint32_t invulnUntil;

    bool IsOn(uint32_t currentModule, int screenId) const
    {
        return currentModule == module && (uint32_t)screenId == screen;
    }

    void WorldPosition(const ScreenMap &map, float &wx, float &wy) const
    {
        CubeSpace::LocalToWorld(map.Slot((int)screen), map.Angle((int)screen), x, y, wx, wy);
    }

    bool Vulnerable(uint32_t now) const
    {
        return now >= invulnUntil;
    }

    void Hit(uint32_t now)
    {
        ++hits;
        invulnUntil = now + 1000;
    }
};
