#include "MapObj/NeedleTrap.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NeedleTrapNrvAttack.hpp"
#include "Library/Nerve/NeedleTrapNrvAttackEnd.hpp"
#include "Library/Nerve/NeedleTrapNrvAttackSign.hpp"
#include "Library/Nerve/NeedleTrapNrvDelay.hpp"
#include "Library/Nerve/NeedleTrapNrvSwitchWait.hpp"
#include "Library/Nerve/NeedleTrapNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/NeedleTrapFunctor.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern s32 data_003BEA30;
extern s32 data_003BEA34;

void NeedleTrap::makeActorDead()
{
    al::LiveActor::makeActorDead();
    al::CollisionObj* needleCollision = mNeedleCollision;
    needleCollision->makeActorDead();
}

void NeedleTrap::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::CollisionObj* needleCollision = mNeedleCollision;
    needleCollision->makeActorAppeared();
}

void NeedleTrap::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functor;
    al::initActor(this, info);
    al::initNerve(this, &sNeedleTrapNrvSwitchWait, 0);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    s32 v7 = data_003BEA34;
    functor.mFunction = data_003BEA30;
    functor.mFunctionAdjustment = v7;
    field<s32>(&functor, 0x0) = (s32)data_003D5A6C;
    functor.mObject = this;
    if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functor) && al::isNerve(this, &sNeedleTrapNrvSwitchWait)) al::setNerve(this, &sNeedleTrapNrvDelay);
    al::tryGetArg0(&mWaitStep, info);
    al::tryGetArg1(&mAttackStep, info);
    al::tryGetArg2(&mDelayStep, info);
    void* needleCollision = operator new(0x60);
    void* p2 = needleCollision;
    if (p2) {
        new (p2) al::CollisionObj(info, "ObjectData/NeedleTrap", "ColNeedle", al::getJointMtxPtr(this, "ColPos"));
        needleCollision = p2;
    }
    mNeedleCollision = (al::CollisionObj*)needleCollision;
    al::initCreateActorNoPlacementInfo((al::LiveActor*)needleCollision, info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
    al::invalidateCollisionParts(mNeedleCollision);
}

NeedleTrap::NeedleTrap(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mNeedleCollision = NULL;
    mWaitStep = 0x3C;
    mDelayStep = 0;
    mAttackStep = 0x3C;
}

void NeedleTrapNrvAttackEnd::execute(al::NerveKeeper* a1)
{
    NeedleTrap* host = (NeedleTrap*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "End");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sNeedleTrapNrvWait);
}

void NeedleTrapNrvAttackSign::execute(al::NerveKeeper* a1)
{
    NeedleTrap* host = (NeedleTrap*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Sign");
    if (!al::isGreaterStep(host, 0x1E)) return;
    al::setNerve(host, &sNeedleTrapNrvAttack);
}

void NeedleTrapNrvWait::execute(al::NerveKeeper* a1)
{
    NeedleTrap* host = (NeedleTrap*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterStep(host, host->mWaitStep)) return;
    al::setNerve(host, &sNeedleTrapNrvAttackSign);
}

void NeedleTrapNrvAttack::execute(al::NerveKeeper* a1)
{
    NeedleTrap* host = (NeedleTrap*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::validateCollisionParts(host->mNeedleCollision);
        al::tryStartAction(host, "Attack");
    }
    if (!al::isGreaterStep(host, host->mAttackStep)) return;
    al::invalidateCollisionParts(host->mNeedleCollision);
    al::setNerve(host, &sNeedleTrapNrvAttackEnd);
}

void NeedleTrapNrvSwitchWait::execute(al::NerveKeeper* a1)
{
    NeedleTrap* host = (NeedleTrap*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void NeedleTrapNrvDelay::execute(al::NerveKeeper* a1)
{
    NeedleTrap* host = (NeedleTrap*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterStep(host, host->mDelayStep)) return;
    al::setNerve(host, &sNeedleTrapNrvAttackSign);
}
