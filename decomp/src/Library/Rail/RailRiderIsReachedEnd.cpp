#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Rail/Rail.hpp"
#include "MapObj/BalanceTruckTilt.hpp"

bool al::RailRider::isReachedEnd()
{
    al::Rail* rail = mRail;
    if (rail->mIsClosed) return false;
    return al::isNearZero(mCoord - rail->getTotalLength(), 0.001f);
}
