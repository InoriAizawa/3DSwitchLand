#include "Player/PlayerActionWallSlideFall.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionFall.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerWallTouchInfo.hpp"
#include "Types.hpp"

void PlayerActionWallSlideFall::setup()
{
    PlayerCollisionHit wallHit;
    PlayerActionFall::setup();
    PlayerCollision* collision = mParts->mCollision;
    if (!collision->isTouchBackWall()) {
        PlayerProperty* property = mParts->mProperty;
        mWallTouchInfo->set(property, property->mFrontVec);
        return;
    }
    wallHit.mNormal.x = 0.0f;
    wallHit.mNormal.y = 0.0f;
    wallHit.mNormal.z = 0.0f;
    wallHit.mFloorCode = 0;
    wallHit.mWallCode = 0;
    wallHit.mSoundCode = 0;
    wallHit.mCollisionParts = NULL;
    PlayerCollision* collision2 = mParts->mCollision;
    collision2->getBackWallHit(&wallHit);
    mWallTouchInfo->set(mParts->mProperty, *(sead::Vector3f*)&wallHit);
}

void PlayerActionWallSlideFall::end()
{
    PlayerActionAir::end();
    mWallTouchInfo->mIsTouch = false;
}

PlayerActionWallSlideFall::PlayerActionWallSlideFall(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerWallTouchInfo* wallTouchInfo)
    : PlayerActionFall(parts, flag)
{
    mWallTouchInfo = wallTouchInfo;
}
