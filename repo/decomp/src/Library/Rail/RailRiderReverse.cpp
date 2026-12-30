#include "Library/MapObj/MapObjActor.hpp"

void al::RailRider::reverse()
{
    mIsGoingToEnd = !mIsGoingToEnd ? 1 : 0;
}
