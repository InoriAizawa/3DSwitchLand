#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Rail/Rail.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

al::RailRider::RailRider(al::Rail* rail)
{
    mRail = rail;
    mPosition = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mDirection.z = sead::Vector3f::zero.z;
    mDirection.x = x;
    mDirection.y = y;
    mCoord = 0.0f;
    mSpeed = 0.0f;
    mIsGoingToEnd = true;
    f32 startCoord = mRail->normalizeLength(mCoord);
    mCoord = startCoord;
    mRail->calcPosDir(&mPosition, &mDirection, startCoord);
}
