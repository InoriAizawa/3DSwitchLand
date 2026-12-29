#include "Player/PlayerActionSwimJump.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionSwimJump::setup()
{
    sead::Vector3f frontVelocity3;
    sead::Vector3f jumpVelocity;
    sead::Vector3f frontVelocity2;
    sead::Vector3f verticalVelocity;
    sead::Vector3f frontVelocity;
    s32 animName[2];
    sead::Vector3f vector;
    PlayerProperty* property = mParts->mProperty;
    f32 frontSpeed = property->mVelocity.x * property->mFrontVec.x + property->mVelocity.y * property->mFrontVec.y + property->mVelocity.z * property->mFrontVec.z;
    if (frontSpeed < 0.0f) {
        vector.setMul(property->mFrontVec, frontSpeed);
        frontVelocity = vector;
        property->mVelocity.setSub(property->mVelocity, frontVelocity);
    }
    PlayerProperty* property2 = mParts->mProperty;
    frontVelocity2.setMul(property2->mOppositeGravity, property2->mVelocity.x * property2->mOppositeGravity.x + property2->mVelocity.y * property2->mOppositeGravity.y + property2->mVelocity.z * property2->mOppositeGravity.z);
    verticalVelocity = frontVelocity2;
    property2->mVelocity.setSub(property2->mVelocity, verticalVelocity);
    PlayerProperty* property3 = mParts->mProperty;
    PlayerConst* playerConst = rp::getPlayerConst();
    frontVelocity3.setMul(property3->mOppositeGravity, playerConst->getSwimJumpUpSpeed());
    jumpVelocity = frontVelocity3;
    property3->mVelocity.setAdd(property3->mVelocity, jumpVelocity);
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)animName)) sead::SafeString("Jump");
    animator->startAnim((*(sead::SafeString*)animName));
    PlayerCollision* collision = mParts->mCollision;
    collision->clearInertia();
    PlayerActionAir::setup();
}

PlayerActionSwimJump::PlayerActionSwimJump(PlayerActionParts* parts, PlayerActionFlag_4* flag)
    : PlayerActionAir(parts, flag)
{

}
