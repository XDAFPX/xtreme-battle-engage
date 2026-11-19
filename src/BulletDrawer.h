#pragma once

#include "BulletStore.h"

class BulletDrawer
{
public:
    static void Draw(const Game::BulletStore &store, int slot, int angle);
};
