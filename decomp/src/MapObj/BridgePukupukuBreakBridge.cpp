#include "MapObj/BridgePukupukuBreakBridge.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/BridgePukupukuBreakBridgeNrvBreak.hpp"
#include "Library/Nerve/BridgePukupukuBreakBridgeNrvWait.hpp"
#include "Library/Nerve/BurnerNrvDelay.hpp"
#include "Library/Nerve/BurnerNrvStandBy.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/Burner.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

bool BridgePukupukuBreakBridge::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v2;
    if (al::isNerve(this, &sBridgePukupukuBreakBridgeNrvBreak)) {
        v2 = false;
    } else {
        v2 = rp::isMsgEnemyAttack(msg);
        if (v2) {
            al::setNerve(this, &sBridgePukupukuBreakBridgeNrvBreak);
            v2 = true;
        }
    }
    return v2;
}

void BridgePukupukuBreakBridge::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &sBridgePukupukuBreakBridgeNrvWait, 0);
    makeActorAppeared();
}

BridgePukupukuBreakBridge::BridgePukupukuBreakBridge(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mCollisionOffStep = 5;
}

void Burner::stop()
{
    if (al::isNerve(this, &sBurnerNrvStandBy)) return;
    al::tryStartAction(this, "End");
    al::setNerve(this, &sBurnerNrvStandBy);
}

// Called when switch A goes on.
void Burner::start()
{
    if (!al::isNerve(this, &sBurnerNrvStandBy)) return;
    al::setNerve(this, &sBurnerNrvDelay);
}

void BurnerNrvStandBy::execute(al::NerveKeeper* a1)
{

}

void BridgePukupukuBreakBridgeNrvWait::execute(al::NerveKeeper* a1)
{
    BridgePukupukuBreakBridge* host = (BridgePukupukuBreakBridge*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "BridgePukupukuBreakBridge");
    al::setSklAnimFrameRate(host, 0, 0.0f);
}

void BridgePukupukuBreakBridgeNrvBreak::execute(al::NerveKeeper* a1)
{
    BridgePukupukuBreakBridge* host = (BridgePukupukuBreakBridge*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "BridgePukupukuBreakBridge");
        al::startHitReaction(host, "\224\152\211\363" /* 破壊 */);
    }
    if (al::isStep(host, host->mCollisionOffStep)) al::invalidateCollisionParts(host);
    if (!al::isActionEnd(host)) return;
    host->kill();
}
