#include "Player/PlayerActionConditionFaceWall.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerProperty.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerActionConditionFaceWall::isMet()
{
    PlayerCollisionHit playerCollisionHit;
    PlayerCollision* collision = mCollision;
    s32 result = collision->isTouchFrontWall();
    if (result != 0) {
        playerCollisionHit.mNormal.x = 0.0f;
        playerCollisionHit.mNormal.y = 0.0f;
        playerCollisionHit.mNormal.z = 0.0f;
        playerCollisionHit.mFloorCode = 0;
        playerCollisionHit.mWallCode = 0;
        playerCollisionHit.mSoundCode = 0;
        playerCollisionHit.mCollisionParts = NULL;
        PlayerCollision* collision2 = mCollision;
        collision2->getFrontWallHit(&playerCollisionHit);
        sead::Vector3f* frontVec = &mProperty->mFrontVec;
        result = (u32)(s32)(s32)0xBF7F069E <= (u32)bits(frontVec->x * playerCollisionHit.mNormal.x + frontVec->y * playerCollisionHit.mNormal.y + frontVec->z * playerCollisionHit.mNormal.z) ? 1 : 0;
    }
    return result;
}

PlayerActionConditionFaceWall::PlayerActionConditionFaceWall(PlayerProperty* property, PlayerCollision* collision)
{
    mProperty = property;
    mCollision = collision;
}
