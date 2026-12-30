#include "MapObj/BlockStateItemReceiveMsg.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Item/ItemType.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BlockStateItemNrvEnd.hpp"
#include "Library/Nerve/BlockStateItemNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/BlockStateCoin10.hpp"
#include "MapObj/BlockStateCoinRandom10.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/SnowCover.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Types.hpp"

bool BlockStateItem::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    const char* actionName;
    al::LiveActor* actor;
    if (!al::isMsgUpperPunch(msg) && !rp::isMsgHipDrop5Or8(msg) && !al::isMsg34(msg) && !al::isMsg21(msg) && !rp::isMsgPlayerTailAttackBelow(msg, other, self, 0.0f) && (!mIsHitByRolling || !al::isMsgPlayerRollingAttack(msg))) {
        isReceived = false;
    } else {
        ItemType itemType = mItemType;
        if (itemType == cItemType_Coin10 || itemType == cItemType_CoinInfinity) {
            SnowCover* snowCoverCoin10 = mSnowCover;
            if (snowCoverCoin10) rp::tryBreakSnow(snowCoverCoin10);
            return mStateCoin10->receiveMsg(msg, other, self);
        }
        if (itemType == cItemType_CoinRandom10) {
            SnowCover* snowCoverCoinRandom = mSnowCover;
            if (snowCoverCoinRandom) rp::tryBreakSnow(snowCoverCoinRandom);
            return mStateCoinRandom10->receiveMsg(msg, other, self);
        }
        s32 isHipDrop = rp::isMsgHipDrop5Or8(msg);
        isReceived = al::isNerve((al::LiveActor*)this, &sBlockStateItemNrvWait);
        if (isReceived) {
            if (isHipDrop != 0 && al::isExistAction(mActor, "ReactionHipDrop")) {
                actionName = "ReactionHipDrop";
                actor = mActor;
            } else {
                actionName = "Reaction";
                actor = mActor;
            }
            al::tryStartAction(actor, actionName);
            if (mItemType == cItemType_Propeller && isHipDrop != 0) mPropellerBlock->mIsAppearHipDrop = true;
            appearItem(isHipDrop);
            al::IUseStageSwitch* switchUser = (al::IUseStageSwitch*)(void*)mActor;
            if (switchUser) switchUser = (al::IUseStageSwitch*)((u8*)switchUser + 0xC);
            al::tryOnStageSwitchA(switchUser);
            al::setNerve((al::LiveActor*)this, &sBlockStateItemNrvEnd);
            rp::tryStartHitReactionByTailAttack(msg, self, other);
            SnowCover* snowCoverItem = mSnowCover;
            if (snowCoverItem) rp::tryBreakSnow(snowCoverItem);
            return true;
        }
    }
    return isReceived;
}
