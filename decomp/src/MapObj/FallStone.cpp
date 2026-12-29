#include "MapObj/FallStone.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/FallStoneNrvFall.hpp"
#include "Library/Nerve/FallStoneNrvWait.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern s32 data_003BDA60;
extern s32 data_003BDA64;

void FallStone::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functor;
    al::initNerve(this, &sFallStoneNrvWait, 0);
    al::initActorWithArchiveName(this, info, "FallStone", NULL);
    al::tryGetArg0(&mWaitTime, info);
    al::tryGetArg1(&mFallTime, info);
    al::tryGetArg2(&mFallSpeed, info);
    if (al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info)) {
        s32 functorAdjust = data_003BDA64;
        functor.mFunction = data_003BDA60;
        functor.mFunctionAdjustment = functorAdjust;
        field<s32>(&functor, 0x0) = (s32)data_003D5EAC;
        functor.mObject = this;
        al::listenStageSwitchOnAppear(&((al::IUseStageSwitch&)*this), functor);
    }
    al::tryStartAction(this, "Wait");
    al::hideModel(this);
    al::onDrawClipping(this);
    makeActorDead();
}

FallStone::FallStone(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mFallTime = 0x12C;
    mWaitTime = 0;
    mFallSpeed = 30.0f;
}

void FallStoneNrvFall::execute(al::NerveKeeper* a1)
{
    FallStone* host = (FallStone*)a1->mHost;
    f32* transY = &al::getTransPtr(host)->y;
    *transY -= host->mFallSpeed;
    if (!al::isGreaterEqualStep(host, host->mFallTime)) return;
    host->kill();
}

void FallStoneNrvWait::execute(al::NerveKeeper* a1)
{
    FallStone* host = (FallStone*)a1->mHost;
    if (al::isGreaterEqualStep(host, host->mWaitTime)) {
        al::showModel(host);
        al::setNerve(host, &sFallStoneNrvFall);
        s32 fallKind = getRandom(3);
        if (fallKind == 0) {
            al::tryStartAction(host, "FallA");
            return;
        }
        if (fallKind == 1) {
            al::tryStartAction(host, "FallB");
            return;
        }
        if (fallKind == 2) al::tryStartAction(host, "FallC");
    }
}
