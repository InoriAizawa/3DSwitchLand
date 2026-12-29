#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyAttackCylinder.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ChildHitActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "MapObj/LiftGeyserStep.hpp"
#include "MapObj/LiftGeyserStepFunctor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

extern s32 data_003BE780;
extern s32 data_003BE784;

void LiftGeyserStep::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isHitCylinderSensor(other, self, sead::Vector3f::ey, 80.0f)) return;
    al::sendMsgEnemyAttack(other, self);
}

void LiftGeyserStep::init(const al::ActorInitInfo& info)
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    al::FunctorBase functorBase;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 clippingRadius;
    sead::Vector3f* clippingCenter;
    al::LiveActor* geyserModel2;
    al::initNerveAction(this, "Wait", &sLiftGeyserStepNerveActionCollector, 0);
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x13 = vector3f->x;
    f32 y = vector3f->y;
    mStartTrans.z = vector3f->z;
    mStartTrans.x = x13;
    mStartTrans.y = y;
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    f32 x14 = vector3f2->x;
    f32 y2 = vector3f2->y;
    mSensorPos.z = vector3f2->z;
    mSensorPos.x = x14;
    mSensorPos.y = y2;
    al::tryGetArg0(&mHeight, info);
    al::tryGetArg1(&mWaitStep, info);
    al::tryGetArg2(&mUpStep, info);
    al::tryGetArg3(&mKeepStep, info);
    al::tryGetArg4(&mSwitchOnDelayStep, info);
    mGeyserModel = new ChildHitActor("\212\324\214\207\220\362\203\202\203\146\203\213" /* 間欠泉モデル */, this);
    al::initActorWithArchiveName(mGeyserModel, info, "LiftGeyserLava", NULL);
    al::initJointLocalTransController(mGeyserModel, &mGeyserTopOffset, "Top");
    al::LiveActor* geyserModel = mGeyserModel;
    geyserModel->makeActorAppeared();
    al::setHitSensorPosPtr(mGeyserModel, "Damage", &mSensorPos);
    if (!(mHeight > 0.0f)) {
        sead::Vector3f* vector3f3 = &al::getTrans(this);
        clippingRadius = 400.0f;
        mClippingCenter.x = vector3f3->x;
        mClippingCenter.y = vector3f3->y;
        clippingCenter = &mClippingCenter;
        mClippingCenter.z = vector3f3->z;
        geyserModel2 = mGeyserModel;
    } else {
        sead::Vector3f* vector3f5 = &al::getTrans(this);
        f32 x33 = sead::Vector3f::ey.x;
        f32 s_001EBDCC = flt((s32)data_004305D8);
        vector2.z = data_004305DC;
        vector2.x = x33;
        vector2.y = s_001EBDCC;
        vector.setMul(vector2, mHeight);
        vector3 = vector;
        vector5.setDiv(vector3, 2.0f);
        vector4 = vector5;
        vector6.setAdd(*vector3f5, vector4);
        mClippingCenter = vector6;
        clippingCenter = &mClippingCenter;
        geyserModel2 = mGeyserModel;
        clippingRadius = 150.0f + mHeight * 0.5f;
    }
    al::setClippingInfo(geyserModel2, clippingCenter, clippingRadius);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    s32 v32 = data_003BE784;
    functorBase.mFunction = data_003BE780;
    functorBase.mFunctionAdjustment = v32;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5BCC;
    functorBase.mObject = this;
    if (al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), functorBase)) al::startNerveAction(this, "StandBy");
    al::trySyncStageSwitchAppear(this);
}

void LiftGeyserStep::control()
{
    f32 currentHeight = mCurrentHeight;
    mSensorPos.y = mStartTrans.y + currentHeight * 0.5f;
    al::setSensorRadius(mGeyserModel, "Damage", currentHeight * 0.5f);
    sead::Vector3f* vector3f = al::getTransPtr(this);
    vector3f->y = mStartTrans.y + mCurrentHeight;
    mGeyserTopOffset.y = mCurrentHeight;
}

LiftGeyserStep::LiftGeyserStep(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mStartTrans.x = sead::Vector3f::zero.x;
    mStartTrans.y = y;
    mStartTrans.z = z;
    mHeight = 600.0f;
    mWaitStep = 0x3C;
    mKeepStep = 0x3C;
    mSwitchOnDelayStep = 0;
    mUpStep = 0x1E;
    mCurrentHeight = 0.0f;
    mVelocityY = 0.0f;
    mGeyserModel = NULL;
    mGeyserTopOffset = *&sead::Vector3f::zero;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    mClippingCenter.z = sead::Vector3f::zero.z;
    mClippingCenter.x = x5;
    mClippingCenter.y = y2;
}
