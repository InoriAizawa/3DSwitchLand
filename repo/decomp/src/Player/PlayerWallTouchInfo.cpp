#include "Math/Vector.hpp"
#include "Player/PlayerWallTouchInfo.hpp"
#include "Types.hpp"

PlayerWallTouchInfo::PlayerWallTouchInfo()
{
    mIsTouch = false;
    mIsTouched = false;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mPosition.z = sead::Vector3f::zero.z;
    mPosition.x = x;
    mPosition.y = y;
    f32 x2 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    mWallNormal.z = sead::Vector3f::zero.z;
    mWallNormal.x = x2;
    mWallNormal.y = y2;
    f32 x3 = sead::Vector3f::zero.x;
    f32 y3 = sead::Vector3f::zero.y;
    mFirstPosition.z = sead::Vector3f::zero.z;
    mFirstPosition.x = x3;
    mFirstPosition.y = y3;
    f32 x4 = sead::Vector3f::zero.x;
    f32 y4 = sead::Vector3f::zero.y;
    mFirstWallNormal.z = sead::Vector3f::zero.z;
    mFirstWallNormal.x = x4;
    mFirstWallNormal.y = y4;
}

sead::Vector3f& PlayerWallTouchInfo::getWallNormal()
{
    return mWallNormal;
}

sead::Vector3f& PlayerWallTouchInfo::getFirstPosition()
{
    return mFirstPosition;
}

bool PlayerWallTouchInfo::isTouched()
{
    return mIsTouched;
}
