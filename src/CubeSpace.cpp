#include <cmath>

#include "CubeSpace.h"

namespace CubeSpace
{
    namespace
    {
        const float kBeltTop = 480.0f;
        const float kBeltBottom = 960.0f;
        const float kDegToRad = 0.0174532925f;
        const float kAngleSign = 1.0f;

        const int kSlotX[kSlotCount] = {3, 2, 2, 3, 3, 3, 2, 2, 4, 4, 5, 5, 7, 7, 6, 6, 0, 1, 1, 0, 2, 3, 3, 2};
        const int kSlotY[kSlotCount] = {3, 3, 2, 2, 4, 5, 5, 4, 3, 2, 2, 3, 2, 3, 3, 2, 2, 2, 3, 3, 0, 0, 1, 1};
        const int kFaceRot[kFaceCount] = {0, -90, 90, -90, 180, 180};
        const int kBeltFace[4] = {4, 0, 2, 3};

        void WrapBelt(float &x, float y)
        {
            if (y >= kBeltTop && y < kBeltBottom)
            {
                while (x < 0.0f)
                {
                    x += kWorldW;
                }
                while (x >= kWorldW)
                {
                    x -= kWorldW;
                }
            }
        }

        bool CrossEdge(int from, float &x, float &y, float &vx, float &vy)
        {
            float nx = x;
            float ny = y;
            float nvx = vx;
            float nvy = vy;

            if (from == 5 && x < 480.0f)
            {
                nx = y;
                ny = 960.0f - x;
                nvx = vy;
                nvy = -vx;
            }
            else if (from == 5 && x >= 960.0f)
            {
                nx = 1440.0f - y;
                ny = x - 480.0f;
                nvx = -vy;
                nvy = vx;
            }
            else if (from == 5 && y < 0.0f)
            {
                nx = 2400.0f - x;
                ny = 480.0f - y;
                nvx = -vx;
                nvy = -vy;
            }
            else if (from == 1 && x < 480.0f)
            {
                nx = 1440.0f - y;
                ny = x + 480.0f;
                nvx = -vy;
                nvy = vx;
            }
            else if (from == 1 && x >= 960.0f)
            {
                nx = y;
                ny = 1920.0f - x;
                nvx = vy;
                nvy = -vx;
            }
            else if (from == 1 && y >= kWorldH)
            {
                nx = 2400.0f - x;
                ny = 2400.0f - y;
                nvx = -vx;
                nvy = -vy;
            }
            else if (from == 4 && y < kBeltTop)
            {
                nx = 960.0f - y;
                ny = x;
                nvx = -vy;
                nvy = vx;
            }
            else if (from == 4 && y >= kBeltBottom)
            {
                nx = y - 480.0f;
                ny = 1440.0f - x;
                nvx = vy;
                nvy = -vx;
            }
            else if (from == 2 && y < kBeltTop)
            {
                nx = y + 480.0f;
                ny = 1440.0f - x;
                nvx = vy;
                nvy = -vx;
            }
            else if (from == 2 && y >= kBeltBottom)
            {
                nx = 1920.0f - y;
                ny = x;
                nvx = -vy;
                nvy = vx;
            }
            else if (from == 3 && y < kBeltTop)
            {
                nx = 2400.0f - x;
                ny = 480.0f - y;
                nvx = -vx;
                nvy = -vy;
            }
            else if (from == 3 && y >= kBeltBottom)
            {
                nx = 2400.0f - x;
                ny = 2400.0f - y;
                nvx = -vx;
                nvy = -vy;
            }
            else
            {
                return false;
            }

            x = nx;
            y = ny;
            vx = nvx;
            vy = nvy;
            return true;
        }
    }

    int SlotOf(int face, int position)
    {
        return face * kPositionsPerFace + position;
    }

    int FaceAt(float x, float y)
    {
        if (x < 0.0f || y < 0.0f || x >= kWorldW || y >= kWorldH)
        {
            return -1;
        }

        int cx = (int)(x / kCell);
        int cy = (int)(y / kCell);

        if (cy == 2 || cy == 3)
        {
            return kBeltFace[cx / 2];
        }

        if (cx == 2 || cx == 3)
        {
            return cy < 2 ? 5 : 1;
        }

        return -1;
    }

    void WorldToLocal(int slot, int angle, float wx, float wy, float &lx, float &ly)
    {
        float dx = wx - (kSlotX[slot] * kCell + kCell * 0.5f);
        float dy = wy - (kSlotY[slot] * kCell + kCell * 0.5f);
        float a = (kAngleSign * angle - kFaceRot[slot / kPositionsPerFace]) * kDegToRad;
        float c = cosf(a);
        float s = sinf(a);

        lx = kCell * 0.5f + dx * c - dy * s;
        ly = kCell * 0.5f + dx * s + dy * c;
    }

    void LocalToWorld(int slot, int angle, float lx, float ly, float &wx, float &wy)
    {
        float dx = lx - kCell * 0.5f;
        float dy = ly - kCell * 0.5f;
        float a = (kFaceRot[slot / kPositionsPerFace] - kAngleSign * angle) * kDegToRad;
        float c = cosf(a);
        float s = sinf(a);

        wx = kSlotX[slot] * kCell + kCell * 0.5f + dx * c - dy * s;
        wy = kSlotY[slot] * kCell + kCell * 0.5f + dx * s + dy * c;
    }

    bool Advance(float &x, float &y, float &vx, float &vy, float dt)
    {
        int from = FaceAt(x, y);

        x += vx * dt;
        y += vy * dt;

        WrapBelt(x, y);

        if (FaceAt(x, y) >= 0)
        {
            return true;
        }

        return CrossEdge(from, x, y, vx, vy) && FaceAt(x, y) >= 0;
    }
}
