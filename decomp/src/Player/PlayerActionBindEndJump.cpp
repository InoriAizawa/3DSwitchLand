#include "Player/PlayerActionBindEndJump.hpp"

#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerBindEndParam.hpp"
#include "Player/PlayerBindPuppetInfo.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerActionBindEndJump::setup()
{
    s32 animNameString[2];
    PlayerBindPuppetInfo* bindPuppetInfo = mBindPuppetInfo;
    PlayerBindEndParam* bindEndParam = bindPuppetInfo->getBindEndParam();
    const char* animName = bindEndParam->mAnimName;
    if (animName) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new (((sead::SafeString*)animNameString)) sead::SafeString(animName);
        animator->startAnim((*(sead::SafeString*)animNameString));
    }
    if (bindEndParam->mIsUseInput) {
        mIgnoreInputFrame = bindEndParam->mIgnoreInputFrame;
        mIsIgnoreInput = false;
    } else {
        mIsIgnoreInput = true;
    }
    mIsInvalidSideMove = !bindEndParam->mIsValidSideMove ? 1 : 0;
    mIsInvalidTurn = !bindEndParam->mIsValidTurn ? 1 : 0;
    mIsInvalidBackMove = !bindEndParam->mIsValidBackMove ? 1 : 0;
    PlayerActionAir::setup();
}

PlayerActionBindEndJump::PlayerActionBindEndJump(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerBindPuppetInfo* bindPuppetInfo)
    : PlayerActionAir(parts, flag)
{
    mBindPuppetInfo = bindPuppetInfo;
}

f32 PlayerActionBindEndJump::getGravityAccel()
{
    PlayerBindPuppetInfo* bindPuppetInfo = mBindPuppetInfo;
    PlayerBindEndParam* bindEndParam = bindPuppetInfo->getBindEndParam();
    if (bindEndParam->mGravityAccel < 0.0f) {
        PlayerConst* playerConst = rp::getPlayerConst();
        return playerConst->getGravityAccel();
    }
    PlayerBindPuppetInfo* bindPuppetInfo2 = mBindPuppetInfo;
    PlayerBindEndParam* bindEndParam7 = bindPuppetInfo2->getBindEndParam();
    return bindEndParam7->mGravityAccel;
}
