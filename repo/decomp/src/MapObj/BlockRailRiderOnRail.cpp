#include "MapObj/BlockRailRider.hpp"
#include "Types.hpp"

bool BlockRailRider::isOnRail()
{
    s32 rail = (s32)mRail;
    if (rail != 0) rail = 1;
    return rail;
}
