#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BlockRail.hpp"
#include "MapObj/BlockRailRider.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool BlockRailRider::calcPosAndDir(sead::Vector3f* pos, sead::Vector3f* dir)
{
    f32 rate;
    s32 rail = (s32)mRail;
    if (rail != 0) {
        f32 railLength = vcall<f32>(rail, 0x64);
        if (al::isNearZero(railLength, 0.001f)) {
            rate = 0.0f;
        } else {
            rate = mCoord / railLength;
        }
        BlockRail* posRail = mRail;
        posRail->calcPos(pos, rate);
        BlockRail* dirRail = mRail;
        dirRail->calcDir(dir, rate);
        if (!mIsForward) {
            f32 dirY = -dir->y;
            f32 x17 = -dir->z;
            dir->x = -dir->x;
            dir->y = dirY;
            dir->z = x17;
        }
        rail = 1;
    }
    return rail;
}
