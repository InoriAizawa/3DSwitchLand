#include "Player/PlayerCollisionContact.hpp"

#include "Enemy/BombHei.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

s32 PlayerCollisionContact::getFloorCode()
{
    return mFloorCode;
}

s32 PlayerCollisionContact::getWallCode()
{
    return mWallCode;
}

s32 PlayerCollisionContact::getSoundCode()
{
    return mSoundCode;
}

bool PlayerCollisionContact::isCollided()
{
    return mIsCollided;
}

al::CollisionParts* PlayerCollisionContact::getCollisionParts()
{
    return mCollisionParts;
}

sead::Vector3f& PlayerCollisionContact::getNormal()
{
    return mNormal;
}
