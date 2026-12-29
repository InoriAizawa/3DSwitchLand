#include "Player/PlayerActionSwimDive.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSpeedConverge.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionSwimDive::end()
{

}

void PlayerActionSwimDive::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    bool v = collision->isOnGround();
    PlayerCollision* collision2 = mParts->mCollision;
    if (!v) {
        collision2->moveInAir();
        return;
    }
    collision2->moveOnGround();
}

void PlayerActionSwimDive::setup()
{
    s32 actionName[2];
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)actionName)) sead::SafeString("SwimDive");
    animator->startAnim((*(sead::SafeString*)actionName));
    mIsSlow = false;
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 swimDiveSpeedMax3 = playerConst->getSwimDiveSpeedMax();
    PlayerProperty* property = mParts->mProperty;
    f32 x5 = property->mVelocity.x;
    f32 y = property->mVelocity.y;
    f32 z = property->mVelocity.z;
    f32 speedSq = x5 * x5 + y * y + z * z;
    if (speedSq > swimDiveSpeedMax3 * swimDiveSpeedMax3 && __builtin_sqrtf(speedSq) > 0.0f) {
        f32 scale = swimDiveSpeedMax3 / __builtin_sqrtf(speedSq);
        f32 x8 = property->mVelocity.y * scale;
        f32 x9 = property->mVelocity.z * scale;
        property->mVelocity.x = x5 * scale;
        property->mVelocity.y = x8;
        property->mVelocity.z = x9;
    }
}

void PlayerActionSwimDive::move()
{
    sead::Vector3f newFallVelocity;
    sead::Vector3f vector2;
    sead::Vector3f fallVelocity;
    sead::Vector3f vector;
    PlayerProperty* property = mParts->mProperty;
    f32 fallSpeed = property->mVelocity.x * property->mGravity.x + property->mVelocity.y * property->mGravity.y + property->mVelocity.z * property->mGravity.z;
    vector.setMul(property->mGravity, fallSpeed);
    fallVelocity = vector;
    property->mVelocity.setSub(property->mVelocity, fallVelocity);
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerConst* playerConst2 = rp::getPlayerConst();
    f32 newFallSpeed = rp::convergeSpeed(fallSpeed, 0.0f, playerConst2->getSwimDiveBrakeAccel());
    PlayerProperty* property2 = mParts->mProperty;
    vector2.setMul(property2->mGravity, newFallSpeed);
    newFallVelocity = vector2;
    property2->mVelocity.setAdd(property2->mVelocity, newFallVelocity);
    if (playerConst->getSwimDiveEndSpeed() > newFallSpeed) mIsSlow = true;
}

PlayerActionSwimDive::PlayerActionSwimDive(PlayerActionParts* parts)
{
    mIsSlow = false;
    mParts = parts;
}
