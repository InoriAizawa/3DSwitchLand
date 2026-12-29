#include "Math/Vector.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerGroundFollower.hpp"

bool PlayerCollision::isExistFrontWall()
{
    return mFrontWallInfo->mIsExist;
}

sead::Vector3f& PlayerCollision::getFrontWallNormal()
{
    return mFrontWallInfo->mNormal;
}
