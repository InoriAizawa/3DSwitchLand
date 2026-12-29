#include "Player/PlayerActionBrake.hpp"

#include "Library/Math/MomentRollBall.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionBrake::moveCollision()
{
    PlayerCollision* collision = mCollision;
    collision->moveOnGround();
}

void PlayerActionBrake::setup()
{
    s32 string[3];
    mFrame = 0;
    IUsePlayerAnimator* animator = mAnimator;
    new (((sead::SafeString*)string)) sead::SafeString("Brake");
    animator->startAnim((*(sead::SafeString*)string));
}

void PlayerActionBrake::move()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f groundVelocity;
    sead::Vector3f gravity;
    sead::Vector3f upVelocity;
    sead::Vector3f vector;
    PlayerConst* playerConst = rp::getPlayerConst();
    s32 brakeStopFrame = playerConst->getBrakeStopFrame();
    s32 frame = mFrame;
    if ((u32)frame < (u32)brakeStopFrame) mFrame = frame + 1;
    PlayerProperty* property = mProperty;
    f32 x = (f32)(u32)mFrame;
    f32 y = property->mVelocity.y;
    f32 z = property->mVelocity.z;
    upVelocity.x = property->mVelocity.x;
    upVelocity.y = y;
    upVelocity.z = z;
    f32 rate = x / (f32)(u32)brakeStopFrame;
    al::parallelizeVec(&upVelocity, mProperty->mUpVec, upVelocity);
    vector2.setSub(mProperty->mVelocity, upVelocity);
    groundVelocity = vector2;
    f32 speedRate = 1.0f - rate * rate;
    groundVelocity.setMul(groundVelocity, speedRate);
    sead::Vector3f* vector3f = &mProperty->mUpVec;
    PlayerConst* playerConst2 = rp::getPlayerConst();
    vector.setMul(*vector3f, -playerConst2->getGravityAccel());
    gravity = vector;
    upVelocity.setAdd(upVelocity, gravity);
    PlayerProperty* property2 = mProperty;
    vector3.setAdd(groundVelocity, upVelocity);
    property2->mVelocity = vector3;
}

PlayerActionBrake::PlayerActionBrake(IUsePlayerAnimator* animator, PlayerProperty* property, PlayerCollision* collision)
{
    mAnimator = animator;
    mProperty = property;
    mCollision = collision;
}
