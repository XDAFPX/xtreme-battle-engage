#pragma once

class DebugDrawer
{
public:
    static void SlotLabel(int slot, int angle);
    static void Axes(int slot, int angle);
    static void Twist(int angle);
    static void Hits(int hits);
};
