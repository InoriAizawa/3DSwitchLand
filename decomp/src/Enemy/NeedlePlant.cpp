#include "Enemy/NeedlePlant.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NeedlePlantNrvBlowDown.hpp"
#include "Library/Nerve/NeedlePlantNrvBreak.hpp"
#include "Library/Nerve/NeedlePlantNrvReaction.hpp"
#include "Library/Nerve/NeedlePlantNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool NeedlePlant::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v3;
    if (!al::isNerve(this, &sNeedlePlantNrvBreak) && !al::isNerve(this, &sNeedlePlantNrvBlowDown)) {
        if (!al::isMsg9(msg)) {
            if (!al::isMsgPlayerFireBallAttack(msg)) {
                v3 = rp::isMsgBlowDown(msg);
                if (!v3) return v3;
                if (al::isInWater(al::getTrans(this))) {
                    mStateBlowDown->mActionName = "SwimBlowDown";
                    al::setEffectInWater(&((al::IUseEffectKeeper&)*this), true);
                }
                al::onCollide(this);
                rp::startBlowDownByMsg(msg, other, self, mStateBlowDown);
                al::setNerve(this, &sNeedlePlantNrvBlowDown);
                if (al::isMsgPlayerInvincibleAttack(msg)) return false;
            } else {
                if (!al::isInWater(al::getTrans(this))) {
                    al::tryStartAction(this, "BreakFireLand");
                } else {
                    al::tryStartAction(this, "BreakFireWater");
                }
                al::setNerve(this, &sNeedlePlantNrvBreak);
            }
        } else {
            al::tryStartAction(this, "Break");
            al::setNerve(this, &sNeedlePlantNrvBreak);
            rp::startHitReactionBlowHitByMsg(msg, this);
        }
        v3 = true;
        return v3;
    }
    return false;
}

void NeedlePlant::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sNeedlePlantNrvBreak)) {
        if (al::isSensorPlayer(other)) al::sendMsg41(other, self);
        if (!al::isNerve(this, &sNeedlePlantNrvBlowDown)) al::sendMsgEnemyAttack(other, self);
    }
}

void NeedlePlant::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &sNeedlePlantNrvWait, 1);
    EnemyStateBlowDown* p = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = p;
    al::initNerveState(this, (al::NerveStateBase*)p, &sNeedlePlantNrvBlowDown, "[State] \220\201\202\301\224\362\202\321" /* [State] 吹っ飛び */);
    rp::initItemCoin(this, info, 1);
    al::offCollide(this);
    makeActorAppeared();
    rp::initShadowByArg4AndArg5(this, info, NULL);
    al::tryStartAction(this, "Wait");
}

NeedlePlant::NeedlePlant(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateBlowDown = NULL;
}

void NeedlePlantNrvBlowDown::execute(al::NerveKeeper* a1)
{
    NeedlePlant* host = (NeedlePlant*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void NeedlePlantNrvWait::execute(al::NerveKeeper* a1)
{
    NeedlePlant* host = (NeedlePlant*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void NeedlePlantNrvBreak::execute(al::NerveKeeper* a1)
{
    NeedlePlant* host = (NeedlePlant*)a1->mHost;
    if (!al::isActionEnd(host)) return;
    rp::appearPopCoinAbove(host);
    host->kill();
}

void NeedlePlantNrvReaction::execute(al::NerveKeeper* a1)
{
    NeedlePlant* host = (NeedlePlant*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Reaction");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sNeedlePlantNrvWait);
}
