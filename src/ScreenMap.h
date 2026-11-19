#pragma once

#include <array>
#include <cstdint>

class ScreenMap
{
public:
    ScreenMap();

    void Refresh(uint32_t module);
    int Slot(int screenId) const;
    int Angle(int screenId) const;

private:
    std::array<int, 3> slot;
    std::array<int, 3> angle;
};
