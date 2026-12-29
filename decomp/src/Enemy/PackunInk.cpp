#include "Enemy/PackunInk.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/PackunInkBullet.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/Ceil.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PackunInkBulletNrvFly.hpp"
#include "Library/Nerve/PackunInkBulletNrvFlyToTarget.hpp"
#include "Library/Nerve/PackunInkNrvAttack.hpp"
#include "Library/Nerve/PackunInkNrvAttackSign.hpp"
#include "Library/Nerve/PackunInkNrvBlowDown.hpp"
#include "Library/Nerve/PackunInkNrvPressDown.hpp"
#include "Library/Nerve/PackunInkNrvStandBy.hpp"
#include "Library/Nerve/PackunInkNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern s32 data_003BC088;
extern s32 data_003BC08C;
extern u8 data_003D6640[];

void PackunInkBullet::setDir(const sead::Vector3f& dir)
{
    sead::Vector3f up;
    mDir.x = dir.x;
    mDir.y = dir.y;
    mDir.z = dir.z;
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 x5 = -gravity->y;
    f32 x6 = -gravity->z;
    up.x = -gravity->x;
    up.y = x5;
    up.z = x6;
    if (al::isParallelDirection(dir, up, 0.01f)) up = sead::Vector3f::ez;
    al::makeQuatFrontUp(al::getQuatPtr(this), dir, up);
}

void PackunInkBullet::shoot()
{
    appear();
    if (!mIsShootToTarget) {
        al::setNerve(this, &sPackunInkBulletNrvFly);
        return;
    }
    al::setNerve(this, &sPackunInkBulletNrvFlyToTarget);
}

void PackunInkBullet::setTargetTrans(const sead::Vector3f& trans)
{
    mTargetTrans.x = trans.x;
    mTargetTrans.y = trans.y;
    mTargetTrans.z = trans.z;
}

void PackunInkBullet::setStartTrans(const sead::Vector3f& trans)
{
    mStartTrans.x = trans.x;
    mStartTrans.y = trans.y;
    mStartTrans.z = trans.z;
}

void PackunInkBullet::setTargetStep(f32 step)
{
    mTargetStep = toInt(step);
}

bool PackunInk::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (mFlags.mIsDead || al::isNerve(this, &sPackunInkNrvPressDown) || al::isNerve(this, &sPackunInkNrvBlowDown) || (!al::isSensorName(self, "Body") && !al::isSensorName(self, "Root")) || (!rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, &sPackunInkNrvPressDown) && !rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sPackunInkNrvBlowDown))) return false;
    return true;
}

void PackunInk::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (mFlags.mIsDead || al::isNerve(this, &sPackunInkNrvPressDown) || al::isNerve(this, &sPackunInkNrvBlowDown) || !al::isSensorName(self, "Attack")) return;
    al::sendMsg41(other, self);
    rp::sendMsgEnemyAttackUnlessTrampled(other, self);
}

void PackunInk::init(const al::ActorInitInfo& info)
{
    s32 shootDegree3[2];
    s32 shootDegree2[2];
    f32 shootDegree;
    al::FunctorBase attackFunctor;
    void* bullet;
    al::initActor(this, info);
    al::initNerve(this, &sPackunInkNrvStandBy, 1);
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    mBlowDownState = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sPackunInkNrvBlowDown, "state:BlowDown");
    al::tryGetArg0(&mBulletSpeed, info);
    shootDegree = 45.0f;
    if (al::tryGetArg1(&shootDegree, info)) {
        mShootDir.y = sinF(shootDegree * 0.017453292f);
        mShootDir.z = cosF(shootDegree * 0.017453292f);
    }
    al::tryGetArg2(&mInkStep, info);
    al::tryGetArg3(&mTargetStep, info);
    al::tryGetArg4(&mWaitStep, info);
    al::tryGetArg5(&mJumpHeight, info);
    if (al::tryGetArg6(&mIsUseTrace, info)) mIsUseTrace = false;
    if (al::calcLinkChildNum(info) > 0) {
        al::tryGetChildTrans(&mTargetTrans, info, 0);
        mIsShootToTarget = true;
    }
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    s32 v29 = data_003BC08C;
    attackFunctor.mFunction = data_003BC088;
    attackFunctor.mFunctionAdjustment = v29;
    field<s32>(&attackFunctor, 0x0) = (s32)data_003D5E4C;
    attackFunctor.mObject = this;
    if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), attackFunctor) && al::isNerve(this, &sPackunInkNrvStandBy)) al::setNerve(this, &sPackunInkNrvAttackSign);
    s32 bulletNum = toInt(ceilF(90.0f / (f32)(mWaitStep + 0x50)));
    void* bulletGroup = operator new(0x14);
    if (bulletGroup) {
        new (bulletGroup) al::LiveActorGroup("BulletGroup", bulletNum);
        field<s32>(bulletGroup, 0x0) = (s32)data_003D6640;
    }
    void* p4 = bulletGroup;
    mBulletGroup = (al::LiveActorGroup*)bulletGroup;
    s32 i = 0;
    if (field<s32>(bulletGroup, 0x8) > 0) {
        do {
            void* p5 = operator new(0xA0);
            if (!p5) {
                bullet = NULL;
            } else {
                new (((sead::SafeString*)shootDegree2)) sead::SafeString("PackunInkBullet");
                new (p5) PackunInkBullet((*(sead::SafeString*)shootDegree2));
                bullet = p5;
            }
            al::initCreateActorNoPlacementInfo((al::LiveActor*)bullet, info);
            vcall<void>(p4, 0x0, (s32)bullet);
            i++;
        } while (field<s32>(p4, 0x8) > i);
    }
    for (s32 j = 0; mBulletGroup->mActorNum > j; j++) {
        al::LiveActor* actors = mBulletGroup->mActors[j];
        field<s32>(actors, 0x74) = mInkStep;
        field<u8>(actors, 0x78) = mIsShootToTarget;
        field<s32>(actors, 0x70) = 0x5A;
        ((PackunInkBullet*)actors)->setTargetTrans(mTargetTrans);
        field<f32>(actors, 0x98) = mJumpHeight;
    }
    if (mIsUseTrace) {
        void* trace = operator new(0x70);
        if (trace) {
            new (((sead::SafeString*)shootDegree3)) sead::SafeString("PackunInkTrace");
            new (trace) PackunTrace((*(sead::SafeString*)shootDegree3));
        }
        mTrace = (PackunTrace*)trace;
        vcall<void>(trace, 0x4, (s32)&info);
    }
    rp::initItemCoin(this, info, 1);
    makeActorAppeared();
    al::offCollide(this);
}

void PackunInk::kill()
{
    sead::Vector3f up;
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 x5 = -gravity->z;
    f32 x6 = -gravity->y;
    up.x = -gravity->x;
    up.y = x6;
    up.z = x5;
    rp::appearPopCoin(this, al::getTrans(this), up, false);
    al::LiveActor::kill();
}

void PackunInkNrvAttack::execute(al::NerveKeeper* a1)
{
    sead::Vector3f startTrans;
    sead::Vector3f shootTrans;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f shootOffset;
    sead::Vector3f shootDir;
    sead::Vector3f upDir;
    sead::Vector3f vector2;
    sead::Vector3f frontDir;
    sead::Vector3f sideDir;
    sead::Vector3f vector;
    PackunInk* host = (PackunInk*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Attack");
        al::LiveActor* deadActor = host->mBulletGroup->getDeadActor();
        if (deadActor) {
            al::calcUpDirByQuat(&upDir, host);
            al::calcFrontDirByQuat(&frontDir, host);
            al::calcSideDirByQuat(&sideDir, host);
            vector2.setMul(sideDir, sPackunInkShootOffset.x);
            vector5 = vector2;
            vector8.setMul(upDir, sPackunInkShootOffset.y);
            vector4 = vector8;
            vector9.setAdd(vector5, vector4);
            vector6 = vector9;
            vector10.setMul(frontDir, sPackunInkShootOffset.z);
            vector3 = vector10;
            vector11.setAdd(vector6, vector3);
            shootOffset = vector11;
            if (!host->mIsShootToTarget) {
                vector.setAdd(al::getTrans(host), shootOffset);
                shootTrans = vector;
                al::setTrans(deadActor, shootTrans);
            } else {
                vector7.setAdd(al::getTrans(host), shootOffset);
                startTrans = vector7;
                ((PackunInkBullet*)deadActor)->setStartTrans(startTrans);
            }
            shootDir = host->mShootDir;
            al::normalize(&shootDir);
            ((PackunInkBullet*)deadActor)->setDir(shootDir);
            field<f32>(deadActor, 0x60) = host->mBulletSpeed;
            field<s32>(deadActor, 0x70) = 0x5A;
            ((PackunInkBullet*)deadActor)->setTargetStep((f32)host->mTargetStep);
            ((PackunInkBullet*)deadActor)->shoot();
        }
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPackunInkNrvWait);
}

PackunInk::PackunInk(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y;
    f32 z;
    mBulletSpeed = 50.0f;
    mShootDir.x = 0.0f;
    mShootDir.y = 1.0f;
    mShootDir.z = 1.0f;
    mInkStep = 0x3C;
    mIsShootToTarget = false;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mTargetTrans.x = sead::Vector3f::zero.x;
    mTargetTrans.y = y;
    mTargetTrans.z = z;
    mTargetStep = 0x5A;
    mWaitStep = 0x3C;
    mJumpHeight = 350.0f;
    mIsUseTrace = true;
    mTrace = NULL;
    mBlowDownState = NULL;
}

void PackunInkNrvWait::execute(al::NerveKeeper* a1)
{
    PackunInk* host = (PackunInk*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterStep(host, host->mWaitStep)) return;
    al::setNerve(host, &sPackunInkNrvAttackSign);
}

void PackunInkNrvStandBy::execute(al::NerveKeeper* a1)
{
    PackunInk* host = (PackunInk*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void PackunInkNrvBlowDown::execute(al::NerveKeeper* a1)
{
    PackunInk* host = (PackunInk*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::onCollide(host);
        if (host->mIsUseTrace) {
            PackunTrace* trace = host->mTrace;
            trace->appear();
        }
    }
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mBlowDownState);
    host->kill();
}

void PackunInkNrvPressDown::execute(al::NerveKeeper* a1)
{
    PackunInk* host = (PackunInk*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "PressDown");
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    if (host->mIsUseTrace) {
        PackunTrace* trace = host->mTrace;
        trace->appear();
    }
    al::startHitReactionDeath(host);
    host->kill();
}

void PackunInkNrvAttackSign::execute(al::NerveKeeper* a1)
{
    PackunInk* host = (PackunInk*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackSign");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPackunInkNrvAttack);
}
