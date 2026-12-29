#include "MapObj/PatanBox.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/LimitVelocityDirVH.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatanBoxNrvOpen.hpp"
#include "Library/Nerve/PatanBoxNrvOpenWait.hpp"
#include "Library/Nerve/PatanBoxNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003BECD8[];

bool PatanBox::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isMsgPlayerFloorTouch(msg) || !al::isNerve(this, &sPatanBoxNrvWait)) return false;
    al::invalidateClipping(this);
    al::setNerve(this, &sPatanBoxNrvOpen);
    return true;
}

void PatanBox::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functor;
    al::initActor(this, info);
    al::initNerve(this, &sPatanBoxNrvWait, 0);
    copy<2>(&functor.mFunction, (void*)data_003BECD8);
    field<s32>(&functor, 0x0) = (s32)data_003D5E2C;
    functor.mObject = this;
    al::listenStageSwitchOffA(&((al::IUseStageSwitch&)*this), functor);
    makeActorAppeared();
}

void PatanBox::control()
{
    s32 timer = mTimer;
    if (timer > 0) mTimer = timer - 1;
}

PatanBox::PatanBox(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mTimer = 0;
}

void PatanBoxNrvOpen::execute(al::NerveKeeper* a1)
{
    PatanBox* host = (PatanBox*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::invalidateCollisionParts(host);
        al::tryStartAction(host, "Open");
    }
    if (!al::isActionEnd(host)) return;
    al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*host));
    al::setNerve(host, &sPatanBoxNrvOpenWait);
}

void PatanBoxNrvWait::execute(al::NerveKeeper* a1)
{
    PatanBox* host = (PatanBox*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::validateClipping(host);
    al::validateCollisionParts(host);
    al::tryStartAction(host, "Wait");
}
