#include "Demo/DemoSwitch.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/DemoSwitchNrvOff.hpp"
#include "Library/Nerve/DemoSwitchNrvOffDelay.hpp"
#include "Library/Nerve/DemoSwitchNrvOn.hpp"
#include "Library/Nerve/DemoSwitchNrvOnDelay.hpp"
#include "Library/Nerve/DemoSwitchNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Player/PuppetControl.hpp"
#include "System/SafeString.hpp"

void DemoSwitch::init(const al::ActorInitInfo& info)
{
    al::initExecutor(this, info, "\203\146\203\202[Movement]" /* デモ[Movement] */);
    al::tryGetArg0(&mDelay0, info);
    al::tryGetArg1(&mDelay1, info);
    al::tryGetArg2(&unkA8.unk0, info);
    al::tryGetArg3(&unkAC.unk0, info);
    al::tryGetArg7(&mStateAfterDemo, info);
    al::initStageSwitchWriteA(&((al::IUseStageSwitch&)*this), info);
    al::initNerve(this, &sDemoSwitchNrvWait, 0);
    makeActorAppeared();
}

DemoSwitch::DemoSwitch(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mDelay = 0;
    mDelay0 = 0;
    mDelay1 = 0;
    unkA8.unk0 = 0;
    unkAC.unk0 = 0;
    mStateAfterDemo = -1;
}

void DemoSwitchNrvOnDelay::execute(al::NerveKeeper* a1)
{
    DemoSwitch* host = (DemoSwitch*)a1->mHost;
    if (al::isFirstStep(host)) al::offStageSwitchA(&((al::IUseStageSwitch&)*host));
    if (!al::isStep(host, host->mDelay)) return;
    al::onStageSwitchA(&((al::IUseStageSwitch&)*host));
}

void DemoSwitchNrvOffDelay::execute(al::NerveKeeper* a1)
{
    DemoSwitch* host = (DemoSwitch*)a1->mHost;
    if (al::isFirstStep(host)) al::onStageSwitchA(&((al::IUseStageSwitch&)*host));
    if (!al::isStep(host, host->mDelay)) return;
    al::offStageSwitchA(&((al::IUseStageSwitch&)*host));
}

void DemoSwitchNrvWait::execute(al::NerveKeeper* a1)
{

}

void DemoSwitchNrvOn::execute(al::NerveKeeper* a1)
{
    DemoSwitch* host = (DemoSwitch*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::onStageSwitchA(&((al::IUseStageSwitch&)*host));
}

void DemoSwitchNrvOff::execute(al::NerveKeeper* a1)
{
    DemoSwitch* host = (DemoSwitch*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::offStageSwitchA(&((al::IUseStageSwitch&)*host));
}
