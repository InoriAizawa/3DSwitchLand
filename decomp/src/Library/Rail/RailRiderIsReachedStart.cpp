#include "Library/Rail/RailRiderIsReachedStart.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Rail/Rail.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Types.hpp"

bool al::RailRider::isReachedStart()
{
    if (mRail->mIsClosed) return false;
    return al::isNearZero(mCoord, 0.001f);
}

s64 nn::fs::FileInputStream::getSize()
{
    s64 size;
    s32 result = mFile.tryGetSize(&size);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    return size;
}
