#include "MapObj/NeedleFloor.hpp"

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
#include "Library/Nerve/NeedleFloorNrvAttack.hpp"
#include "Library/Nerve/NeedleFloorNrvDelay.hpp"
#include "Library/Nerve/NeedleFloorNrvEnd.hpp"
#include "Library/Nerve/NeedleFloorNrvSign.hpp"
#include "Library/Nerve/NeedleFloorNrvStop.hpp"
#include "Library/Nerve/NeedleFloorNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/NeedleBlock.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BE8F0;
extern s32 data_003BE8F4;
extern s32 data_003BE8F8;
extern s32 data_003BE8FC;

void NeedleFloor::makeActorDead()
{
    al::LiveActor::makeActorDead();
    al::LiveActor* needleCollision = mNeedleCollision;
    needleCollision->makeActorDead();
}

void NeedleFloor::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::LiveActor* needleCollision = mNeedleCollision;
    needleCollision->makeActorAppeared();
}

void NeedleFloor::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase2;
    al::FunctorBase functorBase;
    const char* objectName;
    void* needleCollisionObj;
    objectName = NULL;
    if (al::tryGetObjectName(&objectName, info)) {
        al::initActorWithArchiveName(this, info, objectName, NULL);
        if (!al::isEqualString(objectName, "NeedleFloorInside")) {
            if (!al::isEqualString(objectName, "NeedleFloorOutside")) goto L4F;
            needleCollisionObj = operator new(0x60);
            void* p2 = needleCollisionObj;
            if (p2) {
                new (p2) al::CollisionObj(info, "ObjectData/NeedleFloorOutside", "ColNeedle", al::getJointMtxPtr(this, "ColPos"));
                needleCollisionObj = p2;
            }
        } else {
            needleCollisionObj = operator new(0x60);
            void* p4 = needleCollisionObj;
            if (p4) {
                new (p4) al::CollisionObj(info, "ObjectData/NeedleFloorInside", "ColNeedle", al::getJointMtxPtr(this, "ColPos"));
                needleCollisionObj = p4;
            }
        }
        mNeedleCollision = (al::LiveActor*)needleCollisionObj;
        al::initNerve(this, &sNeedleFloorNrvStop, 0);
        al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
        s32 v18 = data_003BE8F0;
        s32 v19 = data_003BE8F4;
        functorBase.mObject = this;
        field<s32>(&functorBase, 0x0) = (s32)data_003D5B1C;
        functorBase.mFunction = v18;
        functorBase.mFunctionAdjustment = v19;
        if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase) && al::isNerve(this, &sNeedleFloorNrvStop)) al::setNerve(this, &sNeedleFloorNrvDelay);
        al::initStageSwitchB(&((al::IUseStageSwitch&)*this), info);
        s32 v26 = data_003BE8F8;
        s32 v27 = data_003BE8FC;
        functorBase2.mObject = this;
        field<s32>(&functorBase2, 0x0) = (s32)data_003D5B1C;
        functorBase2.mFunction = v26;
        functorBase2.mFunctionAdjustment = v27;
        if (al::listenStageSwitchOnB(&((al::IUseStageSwitch&)*this), functorBase2)) al::setNerve(this, &sNeedleFloorNrvStop);
        al::tryGetArg0(&mWaitStep, info);
        al::tryGetArg1(&mAttackStep, info);
        al::tryGetArg2(&mStartDelay, info);
        al::initCreateActorNoPlacementInfo(mNeedleCollision, info);
        al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
        al::trySyncStageSwitchAppear(this);
        al::tryStartAction(this, "Wait");
        return;
    }
L4F:;
    kill();
}

NeedleFloor::NeedleFloor(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mNeedleCollision = NULL;
    mWaitStep = 0x3C;
    mStartDelay = 0;
    mAttackStep = 0x3C;
}

void NeedleFloorNrvEnd::execute(al::NerveKeeper* a1)
{
    NeedleFloor* host = (NeedleFloor*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::invalidateCollisionParts(host->mNeedleCollision);
        al::tryStartAction(host, "End");
    }
    if (!al::isActionEnd(host)) return;
    al::validateCollisionParts(host->mNeedleCollision);
    al::setNerve(host, &sNeedleFloorNrvWait);
}

void NeedleFloorNrvSign::execute(al::NerveKeeper* a1)
{
    NeedleFloor* host = (NeedleFloor*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Sign");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sNeedleFloorNrvAttack);
}

void NeedleFloorNrvWait::execute(al::NerveKeeper* a1)
{
    NeedleFloor* host = (NeedleFloor*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterStep(host, host->mWaitStep)) return;
    al::setNerve(host, &sNeedleFloorNrvSign);
}

void NeedleFloorNrvAttack::execute(al::NerveKeeper* a1)
{
    NeedleFloor* host = (NeedleFloor*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Attack");
    if (!al::isGreaterStep(host, host->mAttackStep)) return;
    al::setNerve(host, &sNeedleFloorNrvEnd);
}

void NeedleFloorNrvStop::execute(al::NerveKeeper* a1)
{
    NeedleFloor* host = (NeedleFloor*)a1->mHost;
    if (al::isSklAnimPlaying(host, "Sign", 0) && al::isGreaterStep(host, 5)) al::tryStartAction(host, "SignEnd");
    if (!al::isSklAnimPlaying(host, "Attack", 0) || !al::isActionEnd(host)) return;
    al::tryStartAction(host, "End");
}

void NeedleFloorNrvDelay::execute(al::NerveKeeper* a1)
{
    NeedleFloor* host = (NeedleFloor*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterStep(host, host->mStartDelay)) return;
    al::setNerve(host, &sNeedleFloorNrvSign);
}
