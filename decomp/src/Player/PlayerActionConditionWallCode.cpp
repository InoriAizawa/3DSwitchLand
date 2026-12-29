#include "Player/PlayerActionConditionWallCode.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Types.hpp"

bool PlayerActionConditionWallCode::isMet()
{
    PlayerCollisionHit playerCollisionHit;
    PlayerCollision* collision = mCollision;
    s32 wallCode = collision->isTouchFrontWall();
    if (wallCode != 0) {
        playerCollisionHit.mNormal.x = 0.0f;
        playerCollisionHit.mNormal.y = 0.0f;
        playerCollisionHit.mNormal.z = 0.0f;
        playerCollisionHit.mFloorCode = 0;
        playerCollisionHit.mWallCode = 0;
        playerCollisionHit.mSoundCode = 0;
        playerCollisionHit.mCollisionParts = NULL;
        PlayerCollision* collision2 = mCollision;
        collision2->getFrontWallHit(&playerCollisionHit);
        wallCode = playerCollisionHit.mWallCode;
        if (wallCode != 1) wallCode = 0;
    }
    return wallCode;
}

PlayerActionConditionWallCode::PlayerActionConditionWallCode(PlayerCollision* collision)
{
    mCollision = collision;
}
