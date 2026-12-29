#include "Player/PlayerActionJumpBroad.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerJumpBroadParam.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSwimVelocity.hpp"
#include "Player/PuppetControl.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionJumpBroad::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveInAir();
}

// Turns the speed along the ground into the jump's own and adds the way up.
void PlayerActionJumpBroad::setup()
{
    sead::Vector3f frontVelocity;
    al::parallelizeVec(&frontVelocity, mParts->mProperty->mFrontVec, mParts->mProperty->mVelocity);
    al::verticalizeVec(&frontVelocity, mParts->mProperty->mOppositeGravity, frontVelocity);
    if (al::isNearZero(frontVelocity, 0.001f)) frontVelocity = mParts->mProperty->mFrontVec;

    f32 frontSpeed = mParam->getFrontSpeed();
    f32 length = __builtin_sqrtf(frontVelocity.x * frontVelocity.x + frontVelocity.y * frontVelocity.y + frontVelocity.z * frontVelocity.z);
    if (length > 0.0f) {
        f32 scale = frontSpeed / length;
        frontVelocity.x *= scale;
        frontVelocity.y *= scale;
        frontVelocity.z *= scale;
    }

    sead::Vector3f upVelocity;
    f32 upSpeed = al::parallelizeVec(&upVelocity, mParts->mProperty->mOppositeGravity, mParts->mProperty->mVelocity);
    PlayerProperty* property = mParts->mProperty;
    sead::Vector3f result;
    result.setMul(property->mOppositeGravity, mParam->getUpSpeed(upSpeed));
    sead::Vector3f jumpVelocity = result;
    result.setAdd(upVelocity, jumpVelocity);
    sead::Vector3f sum = result;
    result.setAdd(sum, frontVelocity);
    property->mVelocity = result;

    mParts->mAnimator->startAnim(sead::SafeString("JumpBroad"));
    mParts->mCollision->takeOverGroundVelocity();
    mParts->mAttack->validate();
}

void PlayerActionJumpBroad::move()
{
    PlayerConst* playerConst = rp::getPlayerConst();

    sead::Vector3f horizontalVelocity;
    al::verticalizeVec(&horizontalVelocity, mParts->mProperty->mOppositeGravity, mParts->mProperty->mVelocity);
    f32 sideAccel = playerConst->getJumpBroadSideAccel();
    f32 frontSpeedMin = playerConst->getJumpBroadFrontSpeedMin();
    f32 brakeAccel = playerConst->getJumpBroadBrakeAccel();
    rp::updatePlayerVelocityByInput(&horizontalVelocity, mParts->mProperty, mParts->mInput, brakeAccel, frontSpeedMin, sideAccel);

    sead::Vector3f verticalVelocity;
    f32 upSpeed = al::parallelizeVec(&verticalVelocity, mParts->mProperty->mOppositeGravity, mParts->mProperty->mVelocity);
    const sead::Vector3f& up = mParts->mProperty->mOppositeGravity;
    sead::Vector3f fall;
    fall.setMul(up, mParam->getGravityAccel(upSpeed));
    verticalVelocity.setSub(verticalVelocity, fall);
    const sead::Vector3f& newUp = mParts->mProperty->mOppositeGravity;
    f32 newUpSpeed = verticalVelocity.x * newUp.x + verticalVelocity.y * newUp.y + verticalVelocity.z * newUp.z;
    if (newUpSpeed < -playerConst->getFallSpeedMax()) {
        f32 fallSpeedMax = playerConst->getFallSpeedMax();
        f32 speed = __builtin_sqrtf(verticalVelocity.x * verticalVelocity.x + verticalVelocity.y * verticalVelocity.y + verticalVelocity.z * verticalVelocity.z);
        if (speed > 0.0f) {
            f32 rate = fallSpeedMax / speed;
            verticalVelocity.x *= rate;
            verticalVelocity.y *= rate;
            verticalVelocity.z *= rate;
        }
    }
    mParts->mProperty->mVelocity.setAdd(verticalVelocity, horizontalVelocity);

    // On the ground without any input nothing of the speed along it stays.
    if (mParts->mProperty->mVelocity.y < 0.0f && mParts->mCollision->isOnGround() && al::isNearZero(mParts->mInput->getMoveInput(), 0.001f) &&
        !mParts->mInput->isHoldSquat()) {
        al::parallelizeVec(&mParts->mProperty->mVelocity, mParts->mProperty->mUpVec, mParts->mProperty->mVelocity);
    }
}

void PlayerActionJumpBroad::end()
{
    PlayerAttack* attack = mParts->mAttack;
    attack->invalidate();
}

PlayerActionJumpBroad::PlayerActionJumpBroad(PlayerActionParts* parts, PlayerJumpBroadParam* param)
{
    mParts = parts;
    mParam = param;
}
