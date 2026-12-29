#include "Player/PlayerActionBindEndSwimStand.hpp"

#include "Player/IUsePlayerInputFrame.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerActionSwimStand.hpp"
#include "Player/PlayerAttack.hpp"
#include "Player/PlayerBindEndParam.hpp"
#include "Player/PlayerBindPuppetInfo.hpp"
#include "Player/PlayerBodyTilt.hpp"
#include "Player/PlayerModelHideRequest.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerVerticalLimitSkipFlag.hpp"
#include "Player/PlayerWaterFlow.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* data_003F0F60;

void PlayerActionBindEndSwimStand::setup()
{
    s32 animName2[2];
    s32 animName[2];
    PlayerBindPuppetInfo* bindPuppetInfo = mBindPuppetInfo;
    PlayerBindEndParam* playerBindEndParam = bindPuppetInfo->getBindEndParam();
    mStartAnimName = NULL;
    if (!playerBindEndParam) {
        IUsePlayerAnimator* animator = mParts->mAnimator;
        new (((sead::SafeString*)animName)) sead::SafeString(data_003F0F60);
        animator->startAnim((*(sead::SafeString*)animName));
        const char* defaultAnimName = data_003F0F60;
        mBindEndAnimName.copy(defaultAnimName);
    } else {
        const char* swimAnimName = playerBindEndParam->mSwimAnimName;
        if (!swimAnimName) goto L5C;
        IUsePlayerAnimator* animator2 = mParts->mAnimator;
        new (((sead::SafeString*)animName2)) sead::SafeString(swimAnimName);
        animator2->startAnim((*(sead::SafeString*)animName2));
        const char* newAnimName = playerBindEndParam->mSwimAnimName;
        mBindEndAnimName.copy(newAnimName);
    }
    mStartAnimName = mBindEndAnimName.cstr();
L5C:;
    IUsePlayerInputFrame* inputTriggerResetter = mParts->mInputTriggerResetter;
    inputTriggerResetter->resetTriggerFrames();
    PlayerActionSwimStand::setup();
}

PlayerActionBindEndSwimStand::PlayerActionBindEndSwimStand(PlayerActionParts* parts, PlayerAttack* attack, PlayerTrigger* trigger, PlayerWaterFlow* waterFlow, PlayerBodyTilt* bodyTilt, PlayerVerticalLimitSkipFlag* upperPunchFlag, PlayerBindPuppetInfo* bindPuppetInfo)
    : PlayerActionSwimStand(parts, attack, trigger, waterFlow, bodyTilt, upperPunchFlag)
{
    mBindPuppetInfo = bindPuppetInfo;
}
