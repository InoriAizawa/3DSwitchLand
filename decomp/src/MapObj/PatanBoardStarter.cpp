#include "MapObj/PatanBoardStarter.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/LimitVelocityDirVH.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PatanBoardStarterNrvOffWait.hpp"
#include "Library/Nerve/PatanBoardStarterNrvOnWait.hpp"
#include "Library/Nerve/PatanBoardStarterNrvReaction.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003BEC6C[];

bool PatanBoardStarter::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isMsgPlayerFloorTouch(msg) || !al::isNerve(this, &sPatanBoardStarterNrvOffWait)) return false;
    al::invalidateClipping(this);
    al::setNerve(this, &sPatanBoardStarterNrvReaction);
    return true;
}

void PatanBoardStarter::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    al::initActor(this, info);
    al::initNerve(this, &sPatanBoardStarterNrvOffWait, 0);
    rp::trySetShadowLengthByArg(this, info, 0, false);
    copy<2>(&functorBase.mFunction, (void*)data_003BEC6C);
    field<s32>(&functorBase, 0x0) = (s32)data_003D5CEC;
    functorBase.mObject = this;
    al::listenStageSwitchOffA(&((al::IUseStageSwitch&)*this), functorBase);
    makeActorAppeared();
}

void PatanBoardStarter::control()
{
    s32 timer = mTimer;
    if (timer > 0) mTimer = timer - 1;
}

PatanBoardStarter::PatanBoardStarter(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mTimer = 0;
}

void PatanBoardStarterNrvReaction::execute(al::NerveKeeper* a1)
{
    PatanBoardStarter* host = (PatanBoardStarter*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Reaction");
    if (!al::isActionEnd(host)) return;
    al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*host));
    al::setNerve(host, &sPatanBoardStarterNrvOnWait);
}

void PatanBoardStarterNrvOnWait::execute(al::NerveKeeper* a1)
{
    PatanBoardStarter* host = (PatanBoardStarter*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "OnWait");
    al::validateClipping(host);
}

void PatanBoardStarterNrvOffWait::execute(al::NerveKeeper* a1)
{
    PatanBoardStarter* host = (PatanBoardStarter*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::validateClipping(host);
    al::tryStartAction(host, "OffWait");
}
