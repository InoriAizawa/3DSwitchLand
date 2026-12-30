#include "MapObj/Burner.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsKeeperOctree.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/TurnQuatDirectionH.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimEnd.hpp"
#include "Library/Nerve/BurnerNrvDelay.hpp"
#include "Library/Nerve/BurnerNrvEnd.hpp"
#include "Library/Nerve/BurnerNrvLoop.hpp"
#include "Library/Nerve/BurnerNrvStandBy.hpp"
#include "Library/Nerve/BurnerNrvStart.hpp"
#include "Library/Nerve/BurnerNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BridgePukupukuBreakBridge.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BD2A4;
extern s32 data_003BD2A8;
extern u8 data_003BD2AC[];

bool Burner::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f coinTrans;
    sead::Vector3f vector;
    bool isReceived;
    if (mFlags.mIsDead) {
        isReceived = false;
    } else {
        isReceived = al::isMsg8(msg);
        if (isReceived) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            vector.setAdd(al::getTrans(this), sBurnerCoinOffset);
            coinTrans = vector;
            rp::appearCountUpCoin(this, coinTrans);
            al::startHitReactionDeath(this);
            kill();
            isReceived = true;
        }
    }
    return isReceived;
}

void Burner::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f fireOffset;
    sead::Vector3f vector2;
    sead::Vector3f fireStart;
    sead::Vector3f fireEnd;
    sead::Vector3f frontDir;
    sead::Vector3f vector;
    if (al::isSensorPlayer(other) || al::isSensorEnemy(other)) {
        al::calcFrontDirByQuat(&frontDir, this);
        sead::Vector3f* vector3f = &al::getTrans(this);
        f32 x5 = vector3f->x;
        f32 y = vector3f->y;
        fireStart.z = vector3f->z;
        fireStart.x = x5;
        fireStart.y = y;
        fireStart.y = y + mFireScale.x * 40.0f;
        vector.setMul(frontDir, 620.0f);
        vector2 = vector;
        vector3.setMul(vector2, mFireScale.x);
        fireOffset = vector3;
        vector4.setAdd(fireStart, fireOffset);
        fireEnd = vector4;
        if (al::checkHitSegmentSphere(other->mPosition, fireStart, fireEnd, NULL, other->mRadius + mFireScale.x * 20.0f, NULL) && al::isNerve(this, &sBurnerNrvLoop)) al::sendMsg50(other, self);
    }
}

void Burner::init(const al::ActorInitInfo& info)
{
    sead::Vector3f clippingTrans;
    sead::Vector3f fireOffset3;
    sead::Vector3f fireOffset2;
    al::FunctorBase stopFunctor;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    al::FunctorBase startFunctor;
    sead::Vector3f fireOffset;
    sead::Vector3f frontDir;
    sead::Vector3f vector;
    al::initActor(this, info);
    al::initNerve(this, &sBurnerNrvStandBy, 0);
    al::tryGetArg0(&mWaitStep, info);
    al::tryGetArg1(&mFireStep, info);
    al::tryGetArg2(&mDelayStep, info);
    if (al::tryGetScale(&mFireScale, info)) {
        sead::Vector3f* vector3f = &al::getSensorFollowPosOffset(this, "Fire");
        vector.setMul(*vector3f, mFireScale.x);
        fireOffset = vector;
        al::setSensorFollowPosOffset(this, "Fire", fireOffset);
        f32 fireRadius = al::getSensorRadius(this, "Fire");
        al::setSensorRadius(this, "Fire", fireRadius * mFireScale.x);
    }
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    copy<2>(&stopFunctor.mFunction, (void*)data_003BD2AC);
    field<s32>(&stopFunctor, 0x0) = (s32)data_003D5DEC;
    stopFunctor.mObject = this;
    s32 v21 = data_003BD2A4;
    s32 v22 = data_003BD2A8;
    field<s32>(&startFunctor, 0x0) = (s32)data_003D5DEC;
    startFunctor.mObject = this;
    startFunctor.mFunction = v21;
    startFunctor.mFunctionAdjustment = v22;
    if (!al::listenStageSwitchOnOffA(&((al::IUseStageSwitch&)*this), startFunctor, stopFunctor) && al::isNerve(this, &sBurnerNrvStandBy)) al::setNerve(this, &sBurnerNrvDelay);
    al::calcFrontDirByQuat(&frontDir, this);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    fireOffset2.setMul(frontDir, 230.0f);
    vector2 = fireOffset2;
    fireOffset3.setMul(vector2, mFireScale.z);
    vector3 = fireOffset3;
    clippingTrans.setAdd(*vector3f2, vector3);
    mClippingTrans = clippingTrans;
    al::setClippingInfo(this, &mClippingTrans, mFireScale.z * 450.0f);
    rp::initItemCountUpCoin(this, info, 1);
    makeActorAppeared();
}

Burner::Burner(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mDelayStep = 0;
    mFireStep = 0x3C;
    mWaitStep = 0xF;
    mClippingTrans = *&sead::Vector3f::zero;
}

void BurnerNrvLoop::execute(al::NerveKeeper* a1)
{
    Burner* host = (Burner*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Loop");
    if (!al::isGreaterStep(host, host->mFireStep) || host->mWaitStep <= 0) return;
    al::setNerve(host, &sBurnerNrvEnd);
}

void BurnerNrvWait::execute(al::NerveKeeper* a1)
{
    Burner* host = (Burner*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterStep(host, host->mWaitStep)) return;
    al::setNerve(host, &sBurnerNrvStart);
}

void BurnerNrvEnd::execute(al::NerveKeeper* a1)
{
    Burner* host = (Burner*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "End");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sBurnerNrvWait);
}

void BurnerNrvDelay::execute(al::NerveKeeper* a1)
{
    Burner* host = (Burner*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterStep(host, host->mDelayStep)) return;
    al::setNerve(host, &sBurnerNrvStart);
}

void BurnerNrvStart::execute(al::NerveKeeper* a1)
{
    Burner* host = (Burner*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Start");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sBurnerNrvLoop);
}
