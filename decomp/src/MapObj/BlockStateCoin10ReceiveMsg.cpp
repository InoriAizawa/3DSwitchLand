#include "MapObj/BlockStateCoin10ReceiveMsg.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/BlockStateCoin10NrvReaction.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BlockStateCoin10.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool BlockStateCoin10::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 isCoinLeft;
    al::LiveActor* actor;
    const char* actionName;
    s32 hitInterval;
    if (al::isNerve((al::LiveActor*)this, &sBlockStateCoin10NrvReaction)) {
        if (al::isGreaterStep((al::IUseNerve*)this, mHitInterval)) {
            s32 maxCoinNum = mMaxCoinNum;
            if (maxCoinNum >= 0) {
                if (mTimer > 0x4B) {
                    isCoinLeft = 0;
                    goto L19;
                }
                if (mCoinNum >= maxCoinNum) return false;
            }
            isCoinLeft = 1;
        L19:;
            if (isCoinLeft != 0) goto L1B;
        }
        return false;
    }
L1B:;
    if (rp::isMsgHipDrop5Or8(msg) && al::isExistAction(mActor, "ReactionHipDrop")) {
        actor = mActor;
        actionName = "ReactionHipDrop";
    } else {
        actor = mActor;
        actionName = "Reaction";
    }
    al::tryStartAction(actor, actionName);
    if (al::isMsgPlayerTailAttack(msg)) {
        hitInterval = 7;
    } else {
        hitInterval = 3;
    }
    mHitInterval = hitInterval;
    al::FunctorBase* appearFunctor = mAppearFunctor;
    if (appearFunctor) {
        vcall<void>(appearFunctor, 0x0);
        mCoinNum++;
    }
    rp::tryStartHitReactionByTailAttack(msg, self, other);
    al::setNerve((al::LiveActor*)this, &sBlockStateCoin10NrvReaction);
    return true;
}
