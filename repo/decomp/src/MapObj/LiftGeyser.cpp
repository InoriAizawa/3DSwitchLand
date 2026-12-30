#include "MapObj/LiftGeyser.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/HitReactionStartOnly.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/LiftGeyserNrvEmit.hpp"
#include "Library/Nerve/LiftGeyserNrvEmitSign.hpp"
#include "Library/Nerve/LiftGeyserNrvFall.hpp"
#include "Library/Nerve/LiftGeyserNrvSwitchWait.hpp"
#include "Library/Nerve/LiftGeyserNrvWait.hpp"
#include "Library/Nerve/LiftGeyserStepNrvStandBy.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/LiftGeyserFunctor.hpp"
#include "MapObj/LiftGeyserStep.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern s32 data_003BE700;
extern s32 data_003BE704;

void LiftGeyser::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functor;
    al::initActor(this, info);
    al::initNerve(this, &sLiftGeyserNrvWait, 0);
    al::calcUpDir(&mUpDir, this);
    al::tryGetArg0(&mMaxHeight, info);
    al::tryGetArg1(&mWaitStep, info);
    al::tryGetArg2(&mEmitStep, info);
    al::initJointLocalTransController(this, &mTopTrans, "Top");
    mHeight = 0.0f;
    s32 v15 = data_003BE704;
    functor.mFunction = data_003BE700;
    functor.mFunctionAdjustment = v15;
    field<s32>(&functor, 0x0) = (s32)data_003D5A5C;
    functor.mObject = this;
    if (al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functor)) al::setNerve(this, &sLiftGeyserNrvSwitchWait);
    makeActorAppeared();
}

void LiftGeyser::control()
{
    mTopTrans.y = mHeight;
}

LiftGeyser::LiftGeyser(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mTopTrans.x = sead::Vector3f::zero.x;
    mTopTrans.y = y;
    mTopTrans.z = z;
    f32 x5 = flt((s32)data_004305D8);
    f32 x6 = data_004305DC;
    mUpDir.x = sead::Vector3f::ey.x;
    mUpDir.y = x5;
    mUpDir.z = x6;
    mWaitStep = 0x5A;
    mEmitStep = 0x3C;
    mHeight = 0.0f;
    mMaxHeight = 600.0f;
    mIsHit = false;
}

void LiftGeyserStep::startBySwitch()
{
    if (!al::isNerve(this, &sLiftGeyserStepNrvStandBy)) return;
    al::startHitReactionStart(this);
    al::startNerveAction(this, "SwitchOn");
}

void LiftGeyserNrvEmit::execute(al::NerveKeeper* a1)
{
    LiftGeyser* host = (LiftGeyser*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Emit");
        host->mIsHit = false;
    }
    f32 maxHeight = host->mMaxHeight;
    f32 newHeight = host->mHeight + 40.0f;
    host->mHeight = newHeight;
    if (newHeight > maxHeight) newHeight = maxHeight;
    host->mHeight = newHeight;
    host->updateHit(true);
    if (!al::isGreaterEqualStep(host, host->mEmitStep)) return;
    al::setNerve(host, &sLiftGeyserNrvFall);
}

void LiftGeyserNrvWait::execute(al::NerveKeeper* a1)
{
    LiftGeyser* host = (LiftGeyser*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        host->mHeight = 0.0f;
    }
    if (!al::isGreaterEqualStep(host, host->mWaitStep)) return;
    al::setNerve(host, &sLiftGeyserNrvEmitSign);
}

void LiftGeyserNrvFall::execute(al::NerveKeeper* a1)
{
    LiftGeyser* host = (LiftGeyser*)a1->mHost;
    if (al::isFirstStep(host)) host->mFallSpeed = 0.0f;
    f32 height = host->mHeight;
    f32 fallSpeed = (host->mFallSpeed - 3.0f) * 0.995f;
    host->mFallSpeed = fallSpeed;
    host->mHeight = height + fallSpeed;
    if (!(height + fallSpeed < 0.0f)) {
        host->updateHit(false);
        return;
    }
    host->mHeight = 0.0f;
    host->updateHit(false);
    al::setNerve(host, &sLiftGeyserNrvWait);
}

void LiftGeyserNrvEmitSign::execute(al::NerveKeeper* a1)
{
    LiftGeyser* host = (LiftGeyser*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "EmitSign");
    if (!al::isGreaterEqualStep(host, 0xF)) return;
    al::setNerve(host, &sLiftGeyserNrvEmit);
}

void LiftGeyserNrvSwitchWait::execute(al::NerveKeeper* a1)
{
    LiftGeyser* host = (LiftGeyser*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        host->mHeight = 0.0f;
    }
}
