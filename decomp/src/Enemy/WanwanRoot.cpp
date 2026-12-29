#include "Enemy/WanwanRoot.hpp"

#include "Enemy/HitSensor.hpp"
#include "Enemy/Wanwan.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WanwanRootNrvPressDown.hpp"
#include "Library/Nerve/WanwanRootNrvWait.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool WanwanRoot::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!rp::isMsgHipDrop5Or8(msg) || !al::isNerve(this, &sWanwanRootNrvWait)) return false;
    al::invalidateCollisionParts(this);
    al::startHitReactionBreak(this);
    al::tryStartAction(this, "PressDown");
    al::setNerve(this, &sWanwanRootNrvPressDown);
    return true;
}

void WanwanRoot::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "WanwanRoot", NULL);
    al::initNerve(this, &sWanwanRootNrvWait, 0);
    makeActorAppeared();
}

WanwanRoot::WanwanRoot(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{

}

void WanwanRootNrvWait::execute(al::NerveKeeper* a1)
{
    WanwanRoot* host = (WanwanRoot*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void WanwanRootNrvPressDown::execute(al::NerveKeeper* a1)
{
    WanwanRoot* host = (WanwanRoot*)a1->mHost;
    if (!al::isGreaterEqualStep(host, 0x28)) return;
    host->kill();
}
