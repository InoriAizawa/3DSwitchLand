#include "Player/PlayerActionWallHit.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerActionBrakeAnim.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionSizeChanger.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerGravityAdd.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PuppetControl.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionWallHit::setup()
{
    ((PlayerActionBrakeAnim*)this)->PlayerActionBrakeAnim::setup();
    mCollisionSizeChanger->startSquat();
    PlayerProperty* property = mParts->mProperty;
    property->mVelocity.x = 0.0f;
    property->mVelocity.y = 0.0f;
    property->mVelocity.z = 0.0f;
    if (mParts->mCollision->isTouchFrontWall()) {
        PlayerCollisionHit wallHit;
        wallHit.mNormal.x = 0.0f;
        wallHit.mNormal.y = 0.0f;
        wallHit.mNormal.z = 0.0f;
        wallHit.mFloorCode = 0;
        wallHit.mWallCode = 0;
        wallHit.mSoundCode = 0;
        wallHit.mCollisionParts = NULL;
        mParts->mCollision->getFrontWallHit(&wallHit);
        sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
        PlayerConst* playerConst = rp::getPlayerConst();
        sead::Vector3f hitVelocity;
        hitVelocity.setMul(wallHit.mNormal, playerConst->getWallHitSpeed());
        velocity->setAdd(*velocity, hitVelocity);
    }
}

void PlayerActionWallHit::end()
{
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->endSquat();
}

PlayerActionWallHit::PlayerActionWallHit(PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger)
    : PlayerActionBrakeAnim(parts, "WallHit", 1.0f)
{
    mCollisionSizeChanger = collisionSizeChanger;
}

void PlayerActionBrakeAnim::setup()
{
    s32 actionName[3];
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)actionName)) sead::SafeString(mAnimName);
    animator->startAnim((*(sead::SafeString*)actionName));
}

void PlayerActionWallHit::move()
{
    ((PlayerActionBrakeAnim*)this)->PlayerActionBrakeAnim::move();
}

void PlayerActionBrakeAnim::move()
{
    sead::Vector3f velocityH;
    PlayerProperty* property = mParts->mProperty;
    al::verticalizeVec(&velocityH, property->mOppositeGravity, property->mVelocity);
    sead::Vector3f* vector3f = &mParts->mProperty->mVelocity;
    vector3f->setSub(*vector3f, velocityH);
    velocityH.setMul(velocityH, mBrakeRate);
    sead::Vector3f* vector3f2 = &mParts->mProperty->mVelocity;
    vector3f2->setAdd(*vector3f2, velocityH);
    rp::addPlayerGravity(mParts->mProperty);
}
