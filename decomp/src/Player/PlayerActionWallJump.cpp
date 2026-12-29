#include "Player/PlayerActionWallJump.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerGroundFollower.hpp"
#include "Player/PlayerJumpHeight.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerWallTouchInfo.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionWallJump::setup()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    PlayerCollisionHit wallHit;
    s32 animName[2];
    sead::Vector3f vector;
    f32 y;
    f32 z;
    wallHit.mNormal.x = 0.0f;
    wallHit.mNormal.y = 0.0f;
    wallHit.mNormal.z = 0.0f;
    wallHit.mFloorCode = 0;
    wallHit.mWallCode = 0;
    wallHit.mSoundCode = 0;
    wallHit.mCollisionParts = NULL;
    PlayerCollision* collision = mParts->mCollision;
    collision->getBackWallHit(&wallHit);
    mWallTouchInfo->set(mParts->mProperty, *(sead::Vector3f*)&wallHit);
    PlayerJumpHeight* jumpHeight = mJumpHeight;
    jumpHeight->start();
    PlayerActionWallSlide_4* wallSlide = mWallSlide;
    wallSlide->calcJumpDir(&mParts->mProperty->mFrontVec);
    PlayerProperty* property = mParts->mProperty;
    PlayerConst* playerConst = rp::getPlayerConst();
    vector.setMul(property->mFrontVec, playerConst->getWallJumpFrontSpeed());
    f32 x13 = vector.x;
    y = vector.y;
    z = vector.z;
    vector2.x = x13;
    vector2.y = y;
    vector2.z = z;
    property->mVelocity.x = x13;
    property->mVelocity.y = y;
    property->mVelocity.z = z;
    sead::Vector3f* oppositeGravity = &mParts->mProperty->mOppositeGravity;
    PlayerConst* playerConst2 = rp::getPlayerConst();
    f32 upSpeed = playerConst2->getWallJumpUpSpeed();
    sead::Vector3f* velocity = &mParts->mProperty->mVelocity;
    vector3.setMul(*oppositeGravity, upSpeed);
    vector2 = vector3;
    velocity->setAdd(*velocity, vector2);
    PlayerConst* playerConst3 = rp::getPlayerConst();
    mIgnoreInputFrame = playerConst3->getWallJumpIgnoreInputFrame();
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)animName)) sead::SafeString("WallJump");
    animator->startAnim((*(sead::SafeString*)animName));
    PlayerCollision* collision2 = mParts->mCollision;
    collision2->takeOverGroundVelocity();
    PlayerActionAir::setup();
}

void PlayerActionWallJump::move()
{
    s32 wallJumpAnimName[2];
    s32 fallAnimName[3];
    s32 isWallJumpAnimEnd;
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)wallJumpAnimName)) sead::SafeString("WallJump");
    if (animator->isAnim((*(sead::SafeString*)wallJumpAnimName))) {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        if (animator2->isAnimEnd()) {
            isWallJumpAnimEnd = 1;
            goto L18;
        }
    }
    isWallJumpAnimEnd = 0;
L18:;
    if (isWallJumpAnimEnd != 0) {
        IUsePlayerAnimator* animator3 = mParts->mAnimator;
        new (((sead::SafeString*)fallAnimName)) sead::SafeString("Fall");
        animator3->startAnim((*(sead::SafeString*)fallAnimName));
    }
    PlayerActionAir::move();
}

void PlayerActionWallJump::end()
{
    mWallTouchInfo->mIsTouch = false;
    PlayerJumpHeight* jumpHeight = mJumpHeight;
    jumpHeight->end();
    PlayerActionAir::end();
}

PlayerActionWallJump::PlayerActionWallJump(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerActionWallSlide_4* wallSlide, PlayerWallTouchInfo* wallTouchInfo, PlayerJumpHeight* jumpHeight)
    : PlayerActionAir(parts, flag)
{
    mWallSlide = wallSlide;
    mWallTouchInfo = wallTouchInfo;
    mJumpHeight = jumpHeight;
}

f32 PlayerActionWallJump::getGravityAccel()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    return playerConst->getWallJumpGravityAccel();
}
