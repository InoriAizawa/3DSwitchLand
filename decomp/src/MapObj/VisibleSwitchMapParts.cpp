#include "MapObj/VisibleSwitchMapParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/VisibleSwitchMapPartsNrvOff.hpp"
#include "Library/Nerve/VisibleSwitchMapPartsNrvOn.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchDirector.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Library/Stage/StageSwitchListener.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/VisibleSwitchMapPartsFunctor.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern s32 data_003BF9AC;
extern s32 data_003BF9B0;
extern s32 data_003BF9B4;
extern s32 data_003BF9B8;

void VisibleSwitchMapParts::init(const al::ActorInitInfo& info)
{
    al::FunctorBase setOffFunctorB;
    al::FunctorBase setOnFunctorB;
    al::FunctorBase setOffFunctor;
    al::FunctorBase setOnFunctor;
    al::initMapPartsActor(this, info);
    al::initNerve(this, &sVisibleSwitchMapPartsNrvOn, 0);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    s32 v7 = data_003BF9B4;
    s32 v8 = data_003BF9B8;
    setOffFunctor.mObject = this;
    field<s32>(&setOffFunctor, 0x0) = (s32)data_003D5DAC;
    setOffFunctor.mFunction = v7;
    setOffFunctor.mFunctionAdjustment = v8;
    s32 v9 = data_003BF9AC;
    s32 v10 = data_003BF9B0;
    setOnFunctor.mObject = this;
    field<s32>(&setOnFunctor, 0x0) = (s32)data_003D5DAC;
    setOnFunctor.mFunction = v9;
    setOnFunctor.mFunctionAdjustment = v10;
    al::listenStageSwitchOnOffA(&((al::IUseStageSwitch&)*this), setOnFunctor, setOffFunctor);
    al::initStageSwitchB(&((al::IUseStageSwitch&)*this), info);
    s32 v15 = data_003BF9AC;
    s32 v16 = data_003BF9B0;
    setOnFunctorB.mObject = this;
    field<s32>(&setOnFunctorB, 0x0) = (s32)data_003D5DAC;
    setOnFunctorB.mFunction = v15;
    setOnFunctorB.mFunctionAdjustment = v16;
    s32 v17 = data_003BF9B4;
    s32 v18 = data_003BF9B8;
    setOffFunctorB.mObject = this;
    setOffFunctorB.mFunction = v17;
    setOffFunctorB.mFunctionAdjustment = v18;
    field<s32>(&setOffFunctorB, 0x0) = (s32)data_003D5DAC;
    if (al::listenStageSwitchOnOffB(&((al::IUseStageSwitch&)*this), setOffFunctorB, setOnFunctorB)) al::setNerve(this, &sVisibleSwitchMapPartsNrvOff);
    makeActorAppeared();
}

VisibleSwitchMapParts::VisibleSwitchMapParts(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}

bool al::listenStageSwitchOnOffB(al::IUseStageSwitch* user, const al::FunctorBase& onSwitchOn, const al::FunctorBase& onSwitchOff)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchListener* listener;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_B);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (stageSwitchAccesser) stageSwitchAccesser2->isTypeKillDeadOn();
    }
    if (!stageSwitchAccesser || !stageSwitchAccesser->FUN_0024e734()) return false;
    listener = new al::StageSwitchListener();
    (listener)->setOnFunctor(onSwitchOn);
    (listener)->setOffFunctor(onSwitchOff);
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mStageSwitchDirector->registerListener(listener, stageSwitchAccesser);
    return true;
}
