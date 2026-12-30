#include "Player/PlayerActionSquatSlide.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerActionRolling.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionSizeChanger.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerEffect.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerSound.hpp"
#include "Player/PlayerWaterFlowBlend.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionSquatSlide::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveOnGround();
}

void PlayerActionSquatSlide::setup()
{
    s32 string4[2];
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    s32 isStartWait;
    sead::Vector3f* vector3f = &mParts->mProperty->mVelocity;
    PlayerConst* playerConst = rp::getPlayerConst();
    vector3f->setMul(*vector3f, playerConst->getSquatSlideStartSpeedRate());
    if (!rp::tryStartPlayerSquatAnim(mParts->mAnimator)) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new (((sead::SafeString*)string3)) sead::SafeString("TailAttackSquatGround");
        if (!animator->isAnim((*(sead::SafeString*)string3))) {
            IUsePlayerAnimator* animator2 = mParts->mAnimator;
            new (((sead::SafeString*)string2)) sead::SafeString("TailAttackSquatAir");
            if (!animator2->isAnim((*(sead::SafeString*)string2))) {
                isStartWait = 1;
                goto L2B;
            }
        }
        isStartWait = 0;
    L2B:;
        if (isStartWait != 0) {
            IUsePlayerAnimator* animator3 = mParts->mAnimator;
            new (((sead::SafeString*)string)) sead::SafeString("SquatWait");
            animator3->startAnim((*(sead::SafeString*)string));
        }
    }
    PlayerEffect* effect = mParts->mEffect;
    effect->emit("SquatSlide");
    PlayerSound* sound = mParts->mSound;
    new (((sead::SafeString*)string4)) sead::SafeString("SePmSquatSlide");
    sound->startSe((*(sead::SafeString*)string4));
    PlayerConst* playerConst2 = rp::getPlayerConst();
    mBrakeInvalidFrame = playerConst2->getSquatSlideBrakeInvalidFrame();
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->startSquat();
}

void PlayerActionSquatSlide::move()
{
    s32 splitVelocity[13];
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    bool isTailAttackAnim;
    PlayerConst* playerConst = rp::getPlayerConst();
    PlayerCollision* collision = mParts->mCollision;
    if (collision->isOnGround()) mParts->mProperty->removeVerticalVelocity();
    new (splitVelocity) PlayerSplitVelocity(mParts->mProperty);
    s32 brakeInvalidFrame = mBrakeInvalidFrame;
    if (brakeInvalidFrame != 0) mBrakeInvalidFrame = brakeInvalidFrame - 1;
    PlayerCollision* collision2 = mParts->mCollision;
    if (collision2->isOnGround() && mBrakeInvalidFrame == 0) ((PlayerSplitVelocity*)splitVelocity)->scaleFront(playerConst->getSquatSlideBrakeRate());
    f32 x16 = field<f32>(splitVelocity, 0x10);
    f32 x17 = field<f32>(splitVelocity, 0x14);
    f32 x18 = field<f32>(splitVelocity, 0x18);
    f32 sideSpeedMax = __builtin_sqrtf(x16 * x16 + x17 * x17 + x18 * x18) * playerConst->getSquatSlideSideSpeedRate();
    f32 sideBrakeRate = playerConst->getSquatSlideSideBrakeRate();
    f32 sideAccel = playerConst->getSquatSlideSideAccel();
    ((PlayerSplitVelocity*)splitVelocity)->accelerateSide(mParts->mInput, sideAccel, sideBrakeRate, sideSpeedMax);
    ((PlayerSplitVelocity*)splitVelocity)->addGravity(playerConst->getGravityAccel());
    ((PlayerSplitVelocity*)splitVelocity)->apply();
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string3)) sead::SafeString("TailAttackSquatGround");
    if (!animator->isAnim((*(sead::SafeString*)string3))) {
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        new (((sead::SafeString*)string2)) sead::SafeString("TailAttackSquatAir");
        isTailAttackAnim = animator2->isAnim((*(sead::SafeString*)string2));
        if (!isTailAttackAnim) goto L64;
    }
    isTailAttackAnim = true;
L64:;
    if (isTailAttackAnim) {
        IUsePlayerAnimator* animator3 = mParts->mAnimator;
        if (animator3->getAnimFrame() > 1.0f) {
            IUsePlayerAnimator* animator4 = mParts->mAnimator;
            f32 animFrame8 = animator4->getAnimFrame();
            IUsePlayerAnimator* animator5 = mParts->mAnimator;
            f32 x41 = animFrame8 + 1.0f;
            if (!(animator5->getAnimFrameMax() <= x41)) return;
        }
        IUsePlayerAnimator* animator6 = mParts->mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString("SquatWait");
        animator6->startAnim((*(sead::SafeString*)string));
    }
}

void PlayerActionSquatSlide::end()
{
    PlayerCollisionSizeChanger* collisionSizeChanger = mCollisionSizeChanger;
    collisionSizeChanger->endSquat();
    PlayerEffect* effect = mParts->mEffect;
    effect->tryDelete("SquatSlide");
}

PlayerActionSquatSlide::PlayerActionSquatSlide(PlayerActionParts* parts, PlayerCollisionSizeChanger* collisionSizeChanger)
{
    mParts = parts;
    mCollisionSizeChanger = collisionSizeChanger;
}
