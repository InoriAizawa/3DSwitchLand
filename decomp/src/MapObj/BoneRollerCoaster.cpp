#include "MapObj/BoneRollerCoaster.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Area/SwitchKeepOnAreaGroup.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/LiveActor/HitReactionStartOnly.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/BoneRollerCoasterNrvFall.hpp"
#include "Library/Nerve/BoneRollerCoasterNrvOnto.hpp"
#include "Library/Nerve/BoneRollerCoasterNrvRun.hpp"
#include "Library/Nerve/BoneRollerCoasterNrvStop.hpp"
#include "Library/Nerve/BoneRollerCoasterNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BlockRailRider.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/SwitchOnAreaGroup.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

bool BoneRollerCoaster::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f addVelocity;
    sead::Vector3f vector;
    bool isReceived;
    if (!al::isNerve(this, &sBoneRollerCoasterNrvWait) || !al::isMsgPlayerFloorTouch(msg)) {
        if (!al::isMsg60(msg)) {
            isReceived = rp::isMsgHipDrop5Or8(msg);
            if (!isReceived) return isReceived;
            al::tryStartAction(this, "HipDropReaction");
        } else {
            if (al::isNerve(this, &sBoneRollerCoasterNrvRun)) al::setNerve(this, &sBoneRollerCoasterNrvFall);
            vector.setMul(sead::Vector3f::ey, 4.0f);
            addVelocity = vector;
            mFallVelocity.setAdd(mFallVelocity, addVelocity);
        }
        return true;
    }
    al::setNerve(this, &sBoneRollerCoasterNrvOnto);
    isReceived = true;
    return isReceived;
}

void BoneRollerCoasterNrvRun::execute(al::NerveKeeper* a1)
{
    sead::Vector3f newWheelOffsetR;
    sead::Vector3f newWheelOffsetL;
    sead::Vector3f wheelMoveR;
    sead::Vector3f wheelOffsetR;
    sead::Vector3f frontDir;
    sead::Vector3f wheelMoveL;
    sead::Vector3f railDir;
    sead::Vector3f wheelOffsetL;
    sead::Vector3f upDir;
    sead::Vector3f prevTrans;
    sead::Vector3f wheelPosL;
    sead::Vector3f wheelPosR;
    sead::Vector3f newWheelPosL;
    sead::Vector3f newWheelPosR;
    f32 y;
    BoneRollerCoaster* host = (BoneRollerCoaster*)a1->mHost;
    wheelOffsetL.x = 200.0f;
    wheelOffsetL.y = 0.0f;
    wheelOffsetL.z = 0.0f;
    al::multVecPose(&wheelPosL, host, wheelOffsetL);
    wheelOffsetR.x = -200.0f;
    wheelOffsetR.y = 0.0f;
    wheelOffsetR.z = 0.0f;
    al::multVecPose(&wheelPosR, host, wheelOffsetR);
    f32 accel = host->mAccel + 2.0f;
    host->mAccel = accel;
    if (accel > 4.0f) accel = 4.0f;
    s32 v5 = host->unk8C;
    s32 v6 = host->unk90;
    host->mAccel = accel;
    if (v6 != v5) al::startHitReactionStart(host);
    if (al::isActionEnd(host)) al::tryStartAction(host, "BoneRollerCoasterParts");
    host->mSpeed = (host->mSpeed + host->mAccel * 0.25f * 1.15f) * 0.94f;
    if (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*host)) && al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) host->mSpeed = 10.0f;
    if (al::isValidStageSwitchB(&((al::IUseStageSwitch&)*host)) && al::isOnStageSwitchB(&((al::IUseStageSwitch&)*host))) host->mSpeed = 30.0f;
    sead::Vector3f* trans = &al::getTrans(host);
    f32 x38 = trans->x;
    y = trans->y;
    prevTrans.z = trans->z;
    prevTrans.x = x38;
    prevTrans.y = y;
    railDir = *&sead::Vector3f::ez;
    sead::Vector3f* transPtr = al::getTransPtr(host);
    host->mBlockRailRider->move(transPtr, &railDir, host->mSpeed);
    sead::Vector3f* gravity = &al::getGravity(host);
    host->mSpeed = host->mSpeed + (railDir.x * gravity->x + railDir.y * gravity->y + railDir.z * gravity->z) * 6.0f;
    frontDir = *&sead::Vector3f::ez;
    al::verticalizeVec(&frontDir, al::getGravity(host), railDir);
    if (!al::normalizeOrZero(&frontDir)) {
        sead::Vector3f* gravity2 = &al::getGravity(host);
        f32 x63 = -gravity2->z;
        f32 x64 = -gravity2->y;
        upDir.x = -gravity2->x;
        upDir.y = x64;
        upDir.z = x63;
        al::makeQuatFrontUp(al::getQuatPtr(host), frontDir, upDir);
    }
    newWheelOffsetL.x = 200.0f;
    newWheelOffsetL.y = 0.0f;
    newWheelOffsetL.z = 0.0f;
    al::multVecPose(&newWheelPosL, host, newWheelOffsetL);
    newWheelOffsetR.x = -200.0f;
    newWheelOffsetR.y = 0.0f;
    newWheelOffsetR.z = 0.0f;
    al::multVecPose(&newWheelPosR, host, newWheelOffsetR);
    wheelMoveL.setSub(newWheelPosL, wheelPosL);
    host->mWheelRotateSpeedL = (railDir.x * wheelMoveL.x + railDir.y * wheelMoveL.y + railDir.z * wheelMoveL.z) * 0.01f * 57.295776f;
    wheelMoveR.setSub(newWheelPosR, wheelPosR);
    host->mWheelRotateSpeedR = (railDir.x * wheelMoveR.x + railDir.y * wheelMoveR.y + railDir.z * wheelMoveR.z) * 0.01f * 57.295776f;
    host->mFallVelocity.setSub(al::getTrans(host), prevTrans);
    if (!host->mBlockRailRider->isOnRail()) {
        al::setNerve(host, &sBoneRollerCoasterNrvFall);
        return;
    }
    f32 speed = host->mSpeed;
    f32 x97 = speed * 0.033333335f;
    if (0.0f > x97) {
        x97 = 0.0f;
    } else if (x97 > 1.15f) {
        x97 = 1.15f;
    }
    f32 volume = x97;
    f32 pitch = 0.65f + speed * 0.011111111f;
    if (pitch < 0.65f) {
        pitch = 0.65f;
    } else if (pitch > 1.5f) {
        pitch = 1.5f;
    }
    al::holdSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*host), "SeOjLvBoneRollerCoasterMove", pitch, volume);
    if (volume > 0.9f) al::holdSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*host), "SeOjLvBoneRollerCoasterMoveAdd", 1.0f, 1.0f);
    if (host->mBlockRailRider->mIsReachedTerminater) {
        al::startHitReaction(host, "\217\111\222\133\220\332\220\107" /* 終端接触 */);
        host->mSpeed = 0.0f;
        al::setNerve(host, &sBoneRollerCoasterNrvStop);
    }
}

void BoneRollerCoaster::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    al::initNerve(this, &sBoneRollerCoasterNrvWait, 0);
    mBlockRailRider = new BlockRailRider();
    al::initJointLocalXRotator(this, &mWheelAngleL, "WheelL");
    al::initJointLocalXRotator(this, &mWheelAngleR, "WheelR");
    sead::Quatf* quat = &al::getQuat(this);
    mStartQuat.x = quat->x;
    mStartQuat.y = quat->y;
    mStartQuat.z = quat->z;
    mStartQuat.w = quat->w;
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchB(&((al::IUseStageSwitch&)*this), info);
    mSwitchKeepOnAreaGroup = al::createSwitchKeepOnAreaGroup(this, info);
    mSwitchOnAreaGroup = al::createSwitchOnAreaGroup(this, info);
    al::trySyncStageSwitchAppear(this);
}

void BoneRollerCoaster::control()
{
    if (!al::isNerve(this, &sBoneRollerCoasterNrvStop)) {
        if (mSwitchKeepOnAreaGroup) {
            sead::Vector3f* trans = &al::getTrans(this);
            mSwitchKeepOnAreaGroup->update(*trans);
        }
        if (mSwitchOnAreaGroup) {
            sead::Vector3f* trans2 = &al::getTrans(this);
            mSwitchOnAreaGroup->update(*trans2);
        }
        f32 angleL = mWheelAngleL + mWheelRotateSpeedL;
        f32 angleR = mWheelAngleR + mWheelRotateSpeedR;
        mWheelAngleL = angleL;
        mWheelAngleR = angleR;
        mWheelAngleL = al::modf(angleL + 360.0f, 360.0f);
        mWheelAngleR = al::modf(mWheelAngleR + 360.0f, 360.0f);
        f32 speed = mSpeed;
        f32 volume = speed * 0.020833334f;
        if (volume < 0.0f) {
            volume = 0.0f;
        } else if (volume > 1.7f) {
            volume = 1.7f;
        }
        f32 pitch = 0.4f + speed * 0.016666668f;
        if (pitch < 0.4f) {
            pitch = 0.4f;
        } else if (pitch > 3.0f) {
            pitch = 3.0f;
        }
        if (volume > 0.1f) al::holdSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*this), "SeOjLvBoneRollerCoasterMoveNoise", pitch, volume);
    }
}

void BoneRollerCoasterNrvFall::execute(al::NerveKeeper* a1)
{
    ((BoneRollerCoaster*)a1->mHost)->exeFall();
}

BoneRollerCoaster::BoneRollerCoaster(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y;
    f32 z;
    mBlockRailRider = NULL;
    mSwitchKeepOnAreaGroup = NULL;
    mSwitchOnAreaGroup = NULL;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mStartQuat.x = sead::Quatf::unit.x;
    mStartQuat.y = x5;
    mStartQuat.z = x6;
    mStartQuat.w = x7;
    f32 x8 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mAccel = 0.0f;
    mFallVelocity.x = x8;
    mFallVelocity.y = y;
    mFallVelocity.z = z;
    unk90 = 0;
    unk8C = 1;
    mSpeed = 0.0f;
    mWheelAngleL = 0.0f;
    mWheelAngleR = 0.0f;
    mWheelRotateSpeedL = 0.0f;
    mWheelRotateSpeedR = 0.0f;
    mIsFirstFall = true;
}

void BoneRollerCoasterNrvWait::execute(al::NerveKeeper* a1)
{

}

void BoneRollerCoasterNrvOnto::execute(al::NerveKeeper* a1)
{
    BoneRollerCoaster* host = (BoneRollerCoaster*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::invalidateClipping(host);
        al::tryStartAction(host, "Onto");
    }
    if (!al::isActionEnd(host)) return;
    al::tryStartAction(host, "StartBark");
    al::startMclAnim(host, "StartEye");
    al::setNerve(host, &sBoneRollerCoasterNrvFall);
}

void BoneRollerCoasterNrvStop::execute(al::NerveKeeper* a1)
{
    BoneRollerCoaster* host = (BoneRollerCoaster*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::validateClipping(host);
    al::tryStartAction(host, "ChinStop");
}
