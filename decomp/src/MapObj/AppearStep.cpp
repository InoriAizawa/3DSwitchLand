#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/FunctorV0M.hpp"
#include "MapObj/AppearStepNrvEndTypes.hpp"
#include "MapObj/AppearStepTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern s32 data_003BCD98;
extern s32 data_003BCD9C;
extern u8 data_003BCDA0[];

void AppearStep::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase2;
    al::FunctorBase functorBase;
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    al::initNerve(this, &sAppearStepNrvEnd, 0);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    copy<2>(&functorBase2.mFunction, (void*)data_003BCDA0);
    field<s32>(&functorBase2, 0x0) = (s32)data_003D5A3C;
    functorBase2.mObject = this;
    s32 v9 = data_003BCD98;
    s32 v10 = data_003BCD9C;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5A3C;
    functorBase.mObject = this;
    functorBase.mFunction = v9;
    functorBase.mFunctionAdjustment = v10;
    if (!al::listenStageSwitchOnOffAppear(&((al::IUseStageSwitch&)*this), functorBase, functorBase2)) {
        makeActorAppeared();
        return;
    }
    makeActorDead();
}

AppearStep::AppearStep(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{

}
