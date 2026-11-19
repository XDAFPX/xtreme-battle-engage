#pragma once

namespace CubeSpace
{
    constexpr float kCell = 240.0f;
    constexpr float kWorldW = 1920.0f;
    constexpr float kWorldH = 1440.0f;
    constexpr int kFaceCount = 6;
    constexpr int kPositionsPerFace = 4;
    constexpr int kSlotCount = 24;

    int SlotOf(int face, int position);
    int FaceAt(float x, float y);

    void WorldToLocal(int slot, int angle, float wx, float wy, float &lx, float &ly);
    void LocalToWorld(int slot, int angle, float lx, float ly, float &wx, float &wy);

    bool Advance(float &x, float &y, float &vx, float &vy, float dt);
}
