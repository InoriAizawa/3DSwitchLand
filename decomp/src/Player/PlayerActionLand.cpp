#include "Player/PlayerActionLand.hpp"

#include "Library/Sead/TextStreamFormat.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCollision.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerProperty.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionLand::moveCollision()
{
    PlayerCollision* collision = mParts->mCollision;
    collision->moveOnGround();
}

void PlayerActionLand::setup()
{
    s32 string10[2];
    s32 string9[2];
    s32 string8[2];
    s32 string7[2];
    s32 string6[2];
    s32 string5[2];
    s32 string4[2];
    s32 string3[2];
    s32 string2[2];
    s32 string[2];
    bool isJumpBack;
    bool isRolling;
    IUsePlayerAnimator* animator = mParts->mAnimator;
    new (((sead::SafeString*)string9)) sead::SafeString("JumpTurn");
    s32 isJumpTurn = animator->isAnim((*(sead::SafeString*)string9));
    IUsePlayerAnimator* animator2 = mParts->mAnimator;
    field<s32>(((sead::SafeString*)string8), 0x0) = (s32)data_003D9C3C;
    if (isJumpTurn == 0) {
        ((sead::SafeString*)string8)->mStringTop = "JumpBack";
        if (!animator2->isAnim((*(sead::SafeString*)string8))) {
            IUsePlayerAnimator* animator3 = mParts->mAnimator;
            new (((sead::SafeString*)string7)) sead::SafeString("JumpBackHigh");
            if (!animator3->isAnim((*(sead::SafeString*)string7))) {
                IUsePlayerAnimator* animator4 = mParts->mAnimator;
                new (((sead::SafeString*)string6)) sead::SafeString("TrampleJumpBack");
                isJumpBack = animator4->isAnim((*(sead::SafeString*)string6));
                if (!isJumpBack) goto L37;
            }
        }
        isJumpBack = true;
    L37:;
        IUsePlayerAnimator* animator5 = mParts->mAnimator;
        field<s32>(((sead::SafeString*)string5), 0x0) = (s32)data_003D9C3C;
        if (!isJumpBack) {
            ((sead::SafeString*)string5)->mStringTop = "RollingAir";
            if (!animator5->isAnim((*(sead::SafeString*)string5))) {
                IUsePlayerAnimator* animator6 = mParts->mAnimator;
                new (((sead::SafeString*)string4)) sead::SafeString("RollingAirShort");
                if (!animator6->isAnim((*(sead::SafeString*)string4))) {
                    IUsePlayerAnimator* animator7 = mParts->mAnimator;
                    new (((sead::SafeString*)string3)) sead::SafeString("JumpBroad");
                    isRolling = animator7->isAnim((*(sead::SafeString*)string3));
                    if (!isRolling) goto L61;
                }
            }
            isRolling = true;
        L61:;
            IUsePlayerAnimator* animator8 = mParts->mAnimator;
            if (!isRolling) {
                new (((sead::SafeString*)string2)) sead::SafeString("WallHit");
                s32 isWallHit = animator8->isAnim((*(sead::SafeString*)string2));
                IUsePlayerAnimator* animator9 = mParts->mAnimator;
                field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_003D9C3C;
                if (isWallHit == 0) {
                    ((sead::SafeString*)string)->mStringTop = "Land";
                    animator9->startAnim((*(sead::SafeString*)string));
                } else {
                    ((sead::SafeString*)string)->mStringTop = "WallHitLand";
                    animator9->startAnim((*(sead::SafeString*)string));
                }
            } else {
                new (((sead::SafeString*)string10)) sead::SafeString("LandRolling");
                animator8->startAnim((*(sead::SafeString*)string10));
            }
        } else {
            ((sead::SafeString*)string5)->mStringTop = "SquatLand";
            animator5->startAnim((*(sead::SafeString*)string5));
        }
    } else {
        ((sead::SafeString*)string8)->mStringTop = "LandTurn";
        animator2->startAnim((*(sead::SafeString*)string8));
    }
    PlayerProperty* property = mParts->mProperty;
    property->mVelocity = sead::Vector3f::zero;
    if (mIsAttackValid) {
        PlayerAttack* attack = mParts->mAttack;
        attack->validate();
    }
}

void PlayerActionLand::move()
{

}

void PlayerActionLand::end()
{
    if (!mIsAttackValid) return;
    PlayerAttack* attack = mParts->mAttack;
    attack->invalidate();
}

PlayerActionLand::PlayerActionLand(PlayerActionParts* parts)
{
    mIsAttackValid = true;
    mParts = parts;
}
