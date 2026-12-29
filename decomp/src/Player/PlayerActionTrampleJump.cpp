#include "Player/PlayerActionTrampleJump.hpp"

#include "Library/Sead/TextStreamFormat.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerFallDistance.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerTrampleJumpKind.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionTrampleJump::moveCollision()
{
    PlayerActionAir::moveCollision();
}

void PlayerActionTrampleJump::setup()
{
    s32 string13[2];
    s32 string12[2];
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    s32 string11[2];
    s32 string10[2];
    sead::Vector3f vector2;
    s32 string9[2];
    s32 string8[2];
    s32 string7[2];
    s32 string6[2];
    s32 string5[2];
    s32 string4[2];
    s32 string3[2];
    s32 string2[2];
    sead::Vector3f vector;
    s32 string[2];
    s32 kind;
    bool isBackJump;
    bool isRollingAnim;
    s32 isHoldJump;
    PlayerActionAir::setup();
    PlayerFallDistance* fallDistance = mFallDistance;
    fallDistance->reset();
    s32 isRising = 0;
    PlayerProperty* property = mParts->mProperty;
    f32 y = property->mVelocity.y;
    property->mVelocity.y = 0.0f;
    PlayerInput* input = mParts->mInput;
    if (y > 0.0f) isRising = 1;
    if (!input->isMove()) {
        PlayerProperty* property2 = mParts->mProperty;
        property2->mVelocity.x = 0.0f;
        property2->mVelocity.y = 0.0f;
        property2->mVelocity.z = 0.0f;
    } else if (isRising != 0) {
        sead::Vector3f* vector3f = &mParts->mProperty->mVelocity;
        PlayerConst* playerConst = rp::getPlayerConst();
        vector3f->setMul(*vector3f, playerConst->getTrampleRiseMoveRate());
    }
    PlayerInput* input2 = mParts->mInput;
    if (!input2->isHoldJump()) {
        PlayerInput* input3 = mParts->mInput;
        if (!input3->isJumpTriggeredRecently()) {
            isHoldJump = 0;
            goto L3C;
        }
    }
    isHoldJump = 1;
L3C:;
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string8)) sead::SafeString("HipDrop");
    if (!animator->isAnim((*(sead::SafeString*)string8))) {
        if ((isHoldJump & isRising) == 0) {
            if (isRising == 0) {
                sead::Vector3f* vector3f2 = &mParts->mProperty->mVelocity;
                if (isHoldJump == 0) {
                    PlayerConst* playerConst2 = rp::getPlayerConst();
                    f32 trampleJumpSpeed3 = playerConst2->getTrampleJumpSpeed();
                    vector.x = 0.0f;
                    vector.y = trampleJumpSpeed3;
                    vector.z = 0.0f;
                    vector3f2->setAdd(*vector3f2, vector);
                    mKind = cPlayerTrampleJumpKind_Normal;
                    goto LA4;
                }
                PlayerConst* playerConst3 = rp::getPlayerConst();
                f32 trampleHoldJumpSpeed3 = playerConst3->getTrampleHoldJumpSpeed();
                vector2.x = 0.0f;
                vector2.y = trampleHoldJumpSpeed3;
                vector2.z = 0.0f;
                vector3f2->setAdd(*vector3f2, vector2);
                kind = 1;
            } else {
                sead::Vector3f* vector3f3 = &mParts->mProperty->mVelocity;
                PlayerConst* playerConst4 = rp::getPlayerConst();
                f32 trampleRiseJumpSpeed3 = playerConst4->getTrampleRiseJumpSpeed();
                vector3.x = 0.0f;
                vector3.y = trampleRiseJumpSpeed3;
                vector3.z = 0.0f;
                vector3f3->setAdd(*vector3f3, vector3);
                kind = 2;
            }
        } else {
            sead::Vector3f* vector3f4 = &mParts->mProperty->mVelocity;
            PlayerConst* playerConst5 = rp::getPlayerConst();
            f32 trampleRiseHoldJumpSpeed3 = playerConst5->getTrampleRiseHoldJumpSpeed();
            vector4.x = 0.0f;
            vector4.y = trampleRiseHoldJumpSpeed3;
            vector4.z = 0.0f;
            vector3f4->setAdd(*vector3f4, vector4);
            kind = 3;
        }
    } else {
        sead::Vector3f* vector3f5 = &mParts->mProperty->mVelocity;
        PlayerConst* playerConst6 = rp::getPlayerConst();
        f32 trampleHipDropJumpSpeed3 = playerConst6->getTrampleHipDropJumpSpeed();
        vector5.x = 0.0f;
        vector5.y = trampleHipDropJumpSpeed3;
        vector5.z = 0.0f;
        vector3f5->setAdd(*vector3f5, vector5);
        kind = 4;
    }
    mKind = (PlayerTrampleJumpKind)kind;
LA4:;
    IUsePlayerAnimator* animator2 = mParts->mAnimator;
    new (((sead::SafeString*)string10)) sead::SafeString("JumpBack");
    if (!animator2->isAnim((*(sead::SafeString*)string10))) {
        IUsePlayerAnimator* animator3 = mParts->mAnimator;
        new (((sead::SafeString*)string7)) sead::SafeString("JumpBackHigh");
        if (!animator3->isAnim((*(sead::SafeString*)string7))) {
            IUsePlayerAnimator* animator4 = mParts->mAnimator;
            new (((sead::SafeString*)string6)) sead::SafeString("TrampleJumpBack");
            if (!animator4->isAnim((*(sead::SafeString*)string6))) {
                IUsePlayerAnimator* animator5 = mParts->mAnimator;
                new (((sead::SafeString*)string5)) sead::SafeString("SquatWalk");
                if (!animator5->isAnim((*(sead::SafeString*)string5))) {
                    IUsePlayerAnimator* animator6 = mParts->mAnimator;
                    new (((sead::SafeString*)string4)) sead::SafeString("SquatStart");
                    if (!animator6->isAnim((*(sead::SafeString*)string4))) {
                        IUsePlayerAnimator* animator7 = mParts->mAnimator;
                        new (((sead::SafeString*)string3)) sead::SafeString("SquatWait");
                        if (!animator7->isAnim((*(sead::SafeString*)string3))) {
                            IUsePlayerAnimator* animator8 = mParts->mAnimator;
                            new (((sead::SafeString*)string2)) sead::SafeString("JumpBackStart");
                            isBackJump = animator8->isAnim((*(sead::SafeString*)string2));
                            if (!isBackJump) goto LF2;
                        }
                    }
                }
            }
        }
    }
    isBackJump = true;
LF2:;
    IUsePlayerAnimator* animator9 = mParts->mAnimator;
    if (isBackJump) {
        new (((sead::SafeString*)string11)) sead::SafeString("TrampleJumpBack");
        animator9->startAnim((*(sead::SafeString*)string11));
        return;
    }
    new (((sead::SafeString*)string13)) sead::SafeString("RollingAir");
    if (!animator9->isAnim((*(sead::SafeString*)string13))) {
        IUsePlayerAnimator* animator10 = mParts->mAnimator;
        new (((sead::SafeString*)string12)) sead::SafeString("RollingAirShort");
        if (!animator10->isAnim((*(sead::SafeString*)string12))) {
            IUsePlayerAnimator* animator11 = mParts->mAnimator;
            new (((sead::SafeString*)string)) sead::SafeString("TrampleRollingAir");
            isRollingAnim = animator11->isAnim((*(sead::SafeString*)string));
            if (!isRollingAnim) goto L13D;
        }
    }
    isRollingAnim = true;
L13D:;
    IUsePlayerAnimator* animator12 = mParts->mAnimator;
    field<s32>(((sead::SafeString*)string9), 0x0) = (s32)data_003D9C3C;
    if (!isRollingAnim) {
        ((sead::SafeString*)string9)->mStringTop = "TrampleJump";
        animator12->startAnim((*(sead::SafeString*)string9));
        return;
    }
    ((sead::SafeString*)string9)->mStringTop = "TrampleRollingAir";
    animator12->startAnim((*(sead::SafeString*)string9));
}

void PlayerActionTrampleJump::move()
{
    PlayerActionAir::move();
}

PlayerActionTrampleJump::PlayerActionTrampleJump(PlayerActionParts* parts, PlayerActionFlag_4* a2, PlayerFallDistance* fallDistance)
    : PlayerActionAir(parts, a2)
{
    mKind = cPlayerTrampleJumpKind_Normal;
    mFallDistance = fallDistance;
}

f32 PlayerActionTrampleJump::getGravityAccel()
{
    PlayerTrampleJumpKind kind = mKind;
    if (kind == cPlayerTrampleJumpKind_HoldJump) {
        PlayerConst* playerConst = rp::getPlayerConst();
        return playerConst->getTrampleHoldJumpGravityAccel();
    }
    if (kind == cPlayerTrampleJumpKind_Rise) {
        PlayerConst* playerConst2 = rp::getPlayerConst();
        return playerConst2->getTrampleRiseGravityAccel();
    }
    if (kind == cPlayerTrampleJumpKind_RiseHoldJump) {
        PlayerConst* playerConst3 = rp::getPlayerConst();
        return playerConst3->getTrampleRiseHoldJumpGravityAccel();
    }
    if (kind == cPlayerTrampleJumpKind_HipDrop) {
        PlayerConst* playerConst4 = rp::getPlayerConst();
        return playerConst4->getTrampleHipDropGravityAccel();
    }
    PlayerConst* playerConst5 = rp::getPlayerConst();
    return playerConst5->getTrampleJumpGravityAccel();
}
