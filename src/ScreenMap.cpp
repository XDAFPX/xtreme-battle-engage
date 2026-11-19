#include "AppManager.h"
#include "ScreenMap.h"
#include "CubeSpace.h"

using namespace Cubios;

ScreenMap::ScreenMap()
{
    this->slot.fill(0);
    this->angle.fill(0);
}

void ScreenMap::Refresh(uint32_t module)
{
    for (uint32_t s = 0; s < 3; ++s)
    {
        TOPOLOGY_place_t place;
        TOPOLOGY_getPlace(module, s, TOPOLOGY_orientation_mode_t::ORIENTATION_MODE_MENU, &place);

        if (place.face < 0 || place.face >= CubeSpace::kFaceCount || place.position < 0 || place.position >= CubeSpace::kPositionsPerFace)
        {
            continue;
        }

        this->slot[s] = CubeSpace::SlotOf(place.face, place.position);
        this->angle[s] = TOPOLOGY_getAngle(module, s, TOPOLOGY_orientation_mode_t::ORIENTATION_MODE_MENU);
    }
}

int ScreenMap::Slot(int screenId) const
{
    if (screenId < 0 || screenId >= 3)
    {
        return 0;
    }

    return this->slot[screenId];
}

int ScreenMap::Angle(int screenId) const
{
    if (screenId < 0 || screenId >= 3)
    {
        return 0;
    }

    return this->angle[screenId];
}
