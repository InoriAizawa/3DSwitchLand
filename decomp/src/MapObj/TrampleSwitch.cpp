#include "MapObj/TrampleSwitch.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/TrampleSwitchNrvOffWait.hpp"
#include "Library/Nerve/TrampleSwitchNrvOnWait.hpp"
#include "Library/Nerve/TrampleSwitchNrvReaction.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

bool TrampleSwitch::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v = al::isNerve(this, &sTrampleSwitchNrvOffWait);
    if (v) {
        if (!al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg)) {
            if (rp::isMsgItemGet(msg)) {
                sead::Vector3f* vector3f = rp::getPlayerVelocity();
                if (0.0f > vector3f->y && rp::isPlayerBodySensor(other)) {
                    al::setNerve(this, &sTrampleSwitchNrvReaction);
                    return true;
                }
            }
            v = al::isMsgPlayerFireBallAttack(msg);
            if (!v) return v;
            rp::startHitReactionAttackerByMsg(msg, self, other);
            return true;
        }
        v = false;
    }
    return v;
}

void TrampleSwitch::initAfterPlacement()
{
    sead::Vector3f vector3;
    sead::Vector3f upOffset;
    sead::Vector3f upDir;
    sead::Vector3f vector2;
    sead::Vector3f startPos;
    sead::Vector3f arrow;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    upDir.x = 0.0f;
    upDir.y = 1.0f;
    upDir.z = 0.0f;
    al::calcUpDirByQuat(&upDir, this);
    vector.setMul(upDir, -200.0f);
    arrow = vector;
    sead::Vector3f* vector3f = &al::getTrans(this);
    upOffset.setMul(upDir, 50.0f);
    vector2 = upOffset;
    vector3.setAdd(*vector3f, vector2);
    startPos = vector3;
    al::attachMtxConnectorToCollision(mMtxConnector, this, startPos, arrow);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    f32 x19 = vector3f2->x;
    y = vector3f2->y;
    mConnectedTrans.z = vector3f2->z;
    mConnectedTrans.x = x19;
    mConnectedTrans.y = y;
    sead::Quatf* quatf = &al::getQuat(this);
    f32 x24 = quatf->x;
    f32 y2 = quatf->y;
    z = quatf->z;
    mConnectedQuat.w = quatf->w;
    mConnectedQuat.x = x24;
    mConnectedQuat.y = y2;
    mConnectedQuat.z = z;
}

void TrampleSwitch::init(const al::ActorInitInfo& info)
{
    s32 isShowShadow[1];
    al::initActor(this, info);
    field<u8>(isShowShadow, 0x0) = 1;
    al::tryGetArg0((bool*)isShowShadow, info);
    if (field<u8>(isShowShadow, 0x0) == 0) al::hideShadow(this);
    void* p = operator new(0x60);
    void* p2 = p;
    if (p2) {
        new (p2) al::CollisionObj(info, "ObjectData/TrampleSwitch", "OffWait", al::getJointMtxPtr(this, "Head"));
        p = p2;
    }
    mOffCollision = (al::CollisionObj*)p;
    al::initCreateActorNoPlacementInfo((al::LiveActor*)p, info);
    al::CollisionObj* offCollision = mOffCollision;
    offCollision->makeActorAppeared();
    mMtxConnector = new al::MtxConnector();
    al::initNerve(this, &sTrampleSwitchNrvOffWait, 0);
    makeActorAppeared();
    al::invalidateCollisionParts(this);
}

void TrampleSwitch::control()
{
    al::setTrans(this, mConnectedTrans);
    al::setQuat(this, mConnectedQuat);
    al::connectPoseQT(this, mMtxConnector);
}

TrampleSwitch::TrampleSwitch(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mOffCollision = NULL;
    mMtxConnector = NULL;
    mConnectedTrans = *&sead::Vector3f::zero;
    mConnectedQuat = *&sead::Quatf::unit;
}

void TrampleSwitchNrvOnWait::execute(al::NerveKeeper* a1)
{
    TrampleSwitch* host = (TrampleSwitch*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "OnWait");
    if (!al::isStep(host, 4)) return;
    al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*host));
}

void TrampleSwitchNrvOffWait::execute(al::NerveKeeper* a1)
{
    TrampleSwitch* host = (TrampleSwitch*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "OffWait");
}

void TrampleSwitchNrvReaction::execute(al::NerveKeeper* a1)
{
    TrampleSwitch* host = (TrampleSwitch*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Reaction");
    if (!al::isActionEnd(host)) return;
    al::CollisionObj* offCollision = host->mOffCollision;
    offCollision->makeActorDead();
    al::validateCollisionParts(host);
    al::setNerve(host, &sTrampleSwitchNrvOnWait);
}
