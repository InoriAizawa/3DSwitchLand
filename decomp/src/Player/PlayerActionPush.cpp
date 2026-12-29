#include "Player/PlayerActionPush.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PuppetControl.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionPush::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveOnGround();
}

void PlayerActionPush::setup()
{
    s32 string[2];
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string)) sead::SafeString("Push");
    animator->startAnim((*(sead::SafeString*)string));
    PlayerAttack* attack = mParts->mAttack;
    if (attack) attack->validate();
}

void PlayerActionPush::move()
{
    sead::Vector3f pushDir;
    sead::Vector3f wallNormal;
    PlayerCollisionHit playerCollisionHit;
    sead::Vector3f pushVelocity;
    sead::Vector3f vector;
    PlayerProperty* property = mParts->mProperty;
    f32 speedV = al::parallelizeVec(&property->mVelocity, property->mOppositeGravity, property->mVelocity);
    PlayerCollision* collision = mParts->mCollision;
    if (collision->isTouchFrontWall()) {
        playerCollisionHit.mNormal.x = 0.0f;
        playerCollisionHit.mNormal.y = 0.0f;
        playerCollisionHit.mNormal.z = 0.0f;
        playerCollisionHit.mFloorCode = 0;
        playerCollisionHit.mWallCode = 0;
        playerCollisionHit.mSoundCode = 0;
        playerCollisionHit.mCollisionParts = NULL;
        PlayerCollision* collision2 = mParts->mCollision;
        collision2->getFrontWallHit(&playerCollisionHit);
        wallNormal = playerCollisionHit.mNormal;
        al::verticalizeVec(&wallNormal, mParts->mProperty->mOppositeGravity, wallNormal);
        if (!al::normalizeOrZero(&wallNormal)) {
            sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
            f32 pushZ = -wallNormal.z;
            f32 pushY = -wallNormal.y;
            pushDir.x = -wallNormal.x;
            pushDir.y = pushY;
            pushDir.z = pushZ;
            vector.setMul(pushDir, 5.0f);
            pushVelocity = vector;
            velocity->setAdd(*velocity, pushVelocity);
            f32 frontX = -wallNormal.x;
            f32 frontY = -wallNormal.y;
            f32 frontZ = -wallNormal.z;
            PlayerProperty* property2 = mParts->mProperty;
            pushVelocity.x = frontX;
            pushVelocity.y = frontY;
            pushVelocity.z = frontZ;
            property2->mFrontVec.x = frontX;
            property2->mFrontVec.y = frontY;
            property2->mFrontVec.z = frontZ;
        }
    }
}

void PlayerActionPush::end()
{
    PlayerAttack* attack = mParts->mAttack;
    if (!attack) return;
    attack->invalidate();
}

PlayerActionPush::PlayerActionPush(PlayerActionParts* parts)
{
    mParts = parts;
}
