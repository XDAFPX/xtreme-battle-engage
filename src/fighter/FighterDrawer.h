#pragma once

#include "Gfx.h"
#include "FighterData.h"

namespace Fighter {

class FighterDrawer 
{
public:
    static void draw(const FighterData &data, int slot, int angle);
    static void drawBackground(int backgroundTheme, int slot, int angle);
    static void drawCharacters(const FighterData &data, int slot, int angle);
    static void drawUI(const FighterData &data, int slot, int angle);
    static void drawCharacter(const FighterCharacter &character, int slot, int angle);

private:
    static const char* getWallAssetForSlot(int slot);
};

}  // namespace Fighter