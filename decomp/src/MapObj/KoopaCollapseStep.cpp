#include "MapObj/KoopaCollapseStep.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchInitKill.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/KoopaCollapseStepFunctor.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern s32 data_003BE464;
extern s32 data_003BE468;
extern s32 data_003BE46C;
extern s32 data_003BE470;

void KoopaCollapseStep::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase2;
    al::FunctorBase functorBase;
    al::initNerveAction(this, "Wait", &sKoopaCollapseStepNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    al::tryGetArg2(&mDelayFrame, info);
    if (al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info)) {
        s32 v10 = data_003BE464;
        s32 v11 = data_003BE468;
        functorBase.mObject = this;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5CDC;
        functorBase.mFunction = v10;
        functorBase.mFunctionAdjustment = v11;
        al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase);
    }
    if (al::initStageSwitchB(&((al::IUseStageSwitch&)*this), info)) {
        s32 v15 = data_003BE46C;
        s32 v16 = data_003BE470;
        functorBase2.mObject = this;
        field<s32>(&functorBase2, 0x0) = (s32)data_003D5CDC;
        functorBase2.mFunction = v15;
        functorBase2.mFunctionAdjustment = v16;
        al::listenStageSwitchOnB(&((al::IUseStageSwitch&)*this), functorBase2);
    }
    if (al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info)) al::trySyncStageSwitchAppearOnly(this);
    if (al::initStageSwitchKill(&((al::IUseStageSwitch&)*this), info)) al::trySyncStageSwitchKill(this);
    makeActorAppeared();
}

KoopaCollapseStep::KoopaCollapseStep(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mFallFrame = 5;
    mDelayFrame = 0;
    mSinkFrame = 5;
}
