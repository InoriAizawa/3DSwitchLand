#include "Player/PlayerCollision.hpp"
#include "System/Container.hpp"

sead::PtrArrayImpl* PlayerCollision::getGroundParts()
{
    return mGroundParts;
}

sead::PtrArrayImpl* PlayerCollision::getFrontWallParts()
{
    return mFrontWallParts;
}

sead::PtrArrayImpl* PlayerCollision::getCeilingParts()
{
    return mCeilingParts;
}

sead::PtrArrayImpl* PlayerCollision::getWallParts()
{
    return mWallParts;
}
