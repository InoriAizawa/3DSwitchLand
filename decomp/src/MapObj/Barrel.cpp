#include "MapObj/Barrel.hpp"

#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/BreakModelTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Nerve/BarrelNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

bool Barrel::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f vector;
    sead::Matrix34f matrix;
    bool v;
    if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgPlayerStatueTouch(msg)) {
        if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangBreak(msg)) {
            v = al::isMsgKickKouraBreak(msg);
            if (!v) return v;
        }
        rp::startHitReactionAttackerByMsg(msg, self, other);
        return true;
    }
    sead::Vector3f* vector3f = &al::getTrans(this);
    sead::Vector3f* vector3f2 = &al::getVelocity(this);
    sead::Vector3f* vector3f3 = &al::getGravity(this);
    f32 x13 = -vector3f3->x;
    f32 x14 = -vector3f3->y;
    vector.z = -vector3f3->z;
    vector.x = x13;
    vector.y = x14;
    al::makeMtxUpSidePos(&matrix, vector, *vector3f2, *vector3f);
    al::updatePoseMtx(this, &matrix);
    al::BreakModel* breakModel = mBreakModel;
    breakModel->appear();
    al::startHitReactionBreak(this);
    kill();
    if (al::isMsgPlayerInvincibleAttack(msg)) {
        v = false;
    } else {
        v = true;
    }
    return v;
}

void Barrel::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other)) return;
    al::sendMsgEnemyAttack(other, self);
    al::sendMsg42(other, self);
}

void Barrel::init(const al::ActorInitInfo& info)
{
    al::initNerveAction(this, "Wait", &sBarrelNerveActionCollector, 0);
    al::initActorWithArchiveName(this, info, "Barrel", NULL);
    al::BreakModel* p = new al::BreakModel(this, "\222\115\211\363\202\352\203\202\203\146\203\213" /* 樽壊れモデル */, "BarrelBreak", NULL, "Break");
    mBreakModel = p;
    vcall<void>(p, 0x4, (s32)&info);
    al::initSubActorKeeperNoFile(this, info, 1);
    al::registerSubActorSyncClipping(this, mBreakModel);
    al::offCollide(this);
    makeActorDead();
}

void Barrel::control()
{
    if (!al::isNerve(this, &sBarrelNrvWait)) {
        s32 v2 = mThrownStep + 1;
        mThrownStep = v2;
        if (v2 > 0x10E) kill();
    }
}

void BarrelNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Matrix34f matrix4;
    sead::Matrix34f matrix3;
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    Barrel* barrel = (Barrel*)a1->mHost;
    f32 x = sBarrelHoldRotateDegree.y * 0.017453292f;
    f32 x2 = sBarrelHoldRotateDegree.z * 0.017453292f;
    vector2.x = sBarrelHoldRotateDegree.x * 0.017453292f;
    vector2.y = x;
    vector2.z = x2;
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    al::makeMtxRT(&matrix4, vector2, vector);
    vector3.x = 0.0f;
    vector3.y = 0.0f;
    vector3.z = 0.0f;
    al::makeMtxRT(&matrix3, vector3, *barrel->mHoldOffset);
    al::multMtx(&matrix2, matrix3, matrix4);
    al::multMtx(&matrix, *barrel->mHoldMtx, matrix2);
    al::updatePoseMtx(barrel, &matrix);
}

Barrel::Barrel(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mSpeed = 8.0f;
    mThrownStep = 0;
    mHoldMtx = NULL;
    mHoldOffset = NULL;
    mBreakModel = NULL;
}

const char* BarrelNrvWait::vf08()
{
    return "Wait";
}
