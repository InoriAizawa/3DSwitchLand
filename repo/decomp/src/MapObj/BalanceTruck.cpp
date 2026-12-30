#include "MapObj/BalanceTruck.hpp"

#include "Effect/EffectObjLiftLiner.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/SwitchKeepOnAreaGroup.hpp"
#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BalanceTruckNrvFall.hpp"
#include "Library/Nerve/BalanceTruckNrvOnGround.hpp"
#include "Library/Nerve/BalanceTruckNrvRail.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "MapObj/BlockRailRider.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/SwitchOnAreaGroup.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool BalanceTruck::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 b40[11];
    bool isReceived;
    bool isFloorTouch = al::isMsgPlayerFloorTouch(msg);
    if (!isFloorTouch) {
        isReceived = al::isMsg60(msg);
        if (isReceived) {
            bool isOnGround = al::isNerve(this, &sBalanceTruckNrvOnGround);
            if (isOnGround) al::setNerve(this, &sBalanceTruckNrvFall);
            ((sead::Vector3f*)((s32)b40 + 16))->setMul(sead::Vector3f::ey, 4.0f);
            copy<3>((void*)((s32)b40 + 4), (void*)((s32)b40 + 16));
            mFallVelocity.setAdd(mFallVelocity, *(sead::Vector3f*)((s32)b40 + 4));
            return true;
        }
    } else {
        bool isMyself = al::isMySensor(self, this);
        if (!isMyself) {
            sead::Vector3f* riderTrans = &al::getActorTrans(self);
            field<s32>(b40, 0x1C) = bits(riderTrans->x);
            field<s32>(b40, 0x20) = bits(riderTrans->y);
            field<s32>(b40, 0x24) = bits(riderTrans->z);
        } else {
            field<s32>(b40, 0x1C) = bits(other->mPosition.x);
            field<s32>(b40, 0x20) = bits(other->mPosition.y);
            field<s32>(b40, 0x24) = bits(other->mPosition.z);
        }
        al::calcFrontDirByQuat((sead::Vector3f*)b40, this);
        ((sead::Vector3f*)((s32)b40 + 16))->setSub(*(sead::Vector3f*)((s32)b40 + 0x1C), al::getTrans(this));
        f32 riderDiffY = field<f32>(b40, 0x14);
        f32 riderDiffZ = field<f32>(b40, 0x18);
        f32 rideOffsetX = field<f32>(b40, 0x0) * field<f32>(b40, 0x10);
        f32 frontY = field<f32>(b40, 0x4);
        f32 frontZ = field<f32>(b40, 0x8);
        mRideFrame = 3;
        f32 rideOffset = rideOffsetX + frontY * riderDiffY + frontZ * riderDiffZ;
        f32 absRideOffset = rideOffset;
        if (!(rideOffset > 0.0f)) absRideOffset = -absRideOffset;
        if (absRideOffset > 25.0f || mRideSideBefore == 0) mRideSide = rideOffset > 0.0f ? 1 : -1;
        isReceived = true;
    }
    return isReceived;
}

void BalanceTruckNrvOnGround::execute(al::NerveKeeper* a1)
{
    ((BalanceTruck*)a1->mHost)->exeOnGround();
}

void BalanceTruck::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    al::initNerve(this, &sBalanceTruckNrvRail, 0);
    if (!al::isExistRail(info)) {
        mBlockRailRider = new BlockRailRider();
        al::invalidateClipping(this);
        al::setNerve(this, &sBalanceTruckNrvFall);
    } else {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
    }
    if (al::isExistJoint(this, "WheelL")) al::initJointLocalXRotator(this, &mWheelAngleL, "WheelL");
    if (al::isExistJoint(this, "WheelR")) al::initJointLocalXRotator(this, &mWheelAngleR, "WheelR");
    if (al::isExistJoint(this, "Board")) al::initJointLocalXRotator(this, &mBoardAngle, "Board");
    rp::trySetShadowLengthByArg(this, info, 0, false);
    mSwitchKeepOnAreaGroup = al::createSwitchKeepOnAreaGroup(this, info);
    mSwitchOnAreaGroup = al::createSwitchOnAreaGroup(this, info);
    sead::Quatf* quat = &al::getQuat(this);
    mInitQuat.x = quat->x;
    mInitQuat.y = quat->y;
    mInitQuat.z = quat->z;
    mInitQuat.w = quat->w;
    al::tryStartAction(this, "Wait");
    makeActorAppeared();
}

void BalanceTruck::control()
{
    if (mSwitchKeepOnAreaGroup) {
        sead::Vector3f* trans = &al::getTrans(this);
        mSwitchKeepOnAreaGroup->update(*trans);
    }
    if (mSwitchOnAreaGroup) {
        sead::Vector3f* trans2 = &al::getTrans(this);
        mSwitchOnAreaGroup->update(*trans2);
    }
    f32 wheelAngleL = mWheelAngleL + mWheelSpeedL;
    f32 wheelAngleR = mWheelAngleR + mWheelSpeedR;
    mWheelAngleL = wheelAngleL;
    mWheelAngleR = wheelAngleR;
    mWheelAngleL = al::modf(wheelAngleL + 360.0f, 360.0f);
    mWheelAngleR = al::modf(mWheelAngleR + 360.0f, 360.0f);
    f32 speed = mSpeed;
    f32 absSpeed = speed;
    if (!(speed > 0.0f)) absSpeed = -absSpeed;
    if (absSpeed >= 0.2f) {
        f32 absSpeed2 = speed;
        if (!(speed > 0.0f)) absSpeed2 = -absSpeed2;
        f32 moveVolumeTmp = absSpeed2 * 0.033333335f;
        if (moveVolumeTmp < 0.05f) {
            moveVolumeTmp = 0.05f;
        } else if (moveVolumeTmp > 1.5f) {
            moveVolumeTmp = 1.5f;
        }
        f32 wheelSpeedL = mWheelSpeedL;
        f32 moveVolume = moveVolumeTmp;
        f32 leftVolumeTmp = (!(wheelSpeedL > 0.0f) ? -wheelSpeedL : wheelSpeedL) * 0.1f;
        if (leftVolumeTmp < 0.05f) {
            leftVolumeTmp = 0.05f;
        } else if (leftVolumeTmp > 1.4f) {
            leftVolumeTmp = 1.4f;
        }
        f32 wheelSpeedR = mWheelSpeedR;
        f32 leftVolume = leftVolumeTmp;
        f32 absWheelSpeedR = wheelSpeedR;
        if (!(wheelSpeedR > 0.0f)) absWheelSpeedR = -absWheelSpeedR;
        f32 rightVolume = absWheelSpeedR * 0.1f;
        if (rightVolume < 0.05f) {
            rightVolume = 0.05f;
        } else if (rightVolume > 1.4f) {
            rightVolume = 1.4f;
        }
        f32 x25 = speed;
        if (!(speed > 0.0f)) x25 = -x25;
        f32 x26 = 0.2f + x25 * 0.04f;
        if (x26 < 0.1f) {
            x26 = 0.1f;
        } else if (x26 > 4.4f) {
            x26 = 4.4f;
        }
        f32 x27 = x26;
        f32 x28 = 0.2f + (!(wheelSpeedL > 0.0f) ? -wheelSpeedL : wheelSpeedL) * 0.11111111f;
        if (x28 < 0.1f) {
            x28 = 0.1f;
        } else if (x28 > 4.4f) {
            x28 = 4.4f;
        }
        f32 x29 = wheelSpeedR;
        if (!(wheelSpeedR > 0.0f)) x29 = -x29;
        f32 x30 = 0.2f + x29 * 0.11111111f;
        if (x30 < 0.1f) {
            x30 = 0.1f;
        } else if (x30 > 4.4f) {
            x30 = 4.4f;
        }
        if (!(speed > 0.0f)) speed = -speed;
        f32 movePitchTmp = 0.2f + speed * 0.028571429f;
        if (movePitchTmp < 0.05f) {
            movePitchTmp = 0.05f;
        } else if (movePitchTmp > 3.4f) {
            movePitchTmp = 3.4f;
        }
        f32 movePitch = movePitchTmp;
        if (!(wheelSpeedL > 0.0f)) wheelSpeedL = -wheelSpeedL;
        f32 leftPitchTmp = 0.8f + wheelSpeedL * 0.04f;
        f32 leftPitch = leftPitchTmp;
        if (leftPitchTmp < 0.05f) {
            leftPitch = 0.05f;
        } else if (leftPitch > 1.4f) {
            leftPitch = 1.4f;
        }
        if (!(wheelSpeedR > 0.0f)) wheelSpeedR = -wheelSpeedR;
        f32 rightPitch = 0.8f + wheelSpeedR * 0.04f;
        if (rightPitch < 0.05f) {
            rightPitch = 0.05f;
        } else if (rightPitch > 1.4f) {
            rightPitch = 1.4f;
        }
        if (moveVolume > 0.1f) {
            al::Se* moveSe = al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeOjLvBalanceTruckMove", 2);
            al::setSeVolume((al::SoundVolumeControl*)moveSe, moveVolume);
            al::setSePitch(moveSe, movePitch);
            moveSe->mTempoRatio = x27;
        }
        if (leftVolume > 0.1f) {
            al::Se* leftWheelSe = al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeOjLvBalanceTruckMoveLeftWheel", 2);
            al::setSeVolume((al::SoundVolumeControl*)leftWheelSe, leftVolume);
            al::setSePitch(leftWheelSe, leftPitch);
            leftWheelSe->mTempoRatio = x28;
            al::Se* rightWheelSe = al::holdSeByName(&((al::IUseAudioKeeper&)*this), "SeOjLvBalanceTruckMoveRightWheel", 2);
            al::setSeVolume((al::SoundVolumeControl*)rightWheelSe, rightVolume);
            al::setSePitch(rightWheelSe, rightPitch);
            rightWheelSe->mTempoRatio = x30;
        }
    }
    f32 fallX = mFallVelocity.x;
    f32 fallY = mFallVelocity.y;
    f32 fallZ = mFallVelocity.z;
    f32 fallSpeed = __builtin_sqrtf(fallX * fallX + fallY * fallY + fallZ * fallZ);
    if (!(fallSpeed > 0.0f)) fallSpeed = -fallSpeed;
    f32 windVolume = fallSpeed * 0.025f - 0.7f;
    if (!(windVolume < 0.05f)) {
        if (windVolume > 1.2f) {
            windVolume = 1.2f;
        } else if (windVolume <= 0.1f) {
            goto L149;
        }
        al::holdSeByNameWithVolumePitch(&((al::IUseAudioKeeper&)*this), "SeOjLvBalanceTruckMoveWind", windVolume, 1.0f);
    }
L149:;
    s32 rideSide = mRideSide;
    s32 rideFrame = mRideFrame - 1;
    mRideFrame = rideFrame;
    mRideSideBefore = rideSide;
    if (rideFrame <= 0) {
        mRideFrame = 0;
        mRideSide = 0;
    }
}

void BalanceTruckNrvFall::execute(al::NerveKeeper* a1)
{
    ((BalanceTruck*)a1->mHost)->exeFall();
}

void BalanceTruckNrvRail::execute(al::NerveKeeper* a1)
{
    sead::Vector3f wheelOffsetR2;
    sead::Vector3f wheelOffsetL2;
    sead::Vector3f wheelMoveR;
    sead::Vector3f wheelOffsetR;
    sead::Vector3f frontDir;
    sead::Vector3f wheelMoveL;
    sead::Vector3f railDir;
    sead::Vector3f wheelOffsetL;
    sead::Vector3f lastWheelPosL;
    sead::Vector3f lastWheelPosR;
    sead::Vector3f wheelPosL;
    sead::Vector3f wheelPosR;
    sead::Vector3f upVec;
    BalanceTruck* host = (BalanceTruck*)a1->mHost;
    host->updateTilt();
    wheelOffsetL.x = 200.0f;
    wheelOffsetL.y = 0.0f;
    wheelOffsetL.z = 0.0f;
    al::multVecPose(&lastWheelPosL, host, wheelOffsetL);
    wheelOffsetR.x = -200.0f;
    wheelOffsetR.y = 0.0f;
    wheelOffsetR.z = 0.0f;
    al::multVecPose(&lastWheelPosR, host, wheelOffsetR);
    host->mSpeed = (host->mSpeed + host->mTilt * 0.25f * 1.15f) * 0.94f;
    railDir = *&sead::Vector3f::ez;
    if (al::isExistRail(host)) {
        al::moveSyncRail(host, host->mSpeed);
        if ((al::isRailReachedStart(host) && 0.0f > host->mSpeed) || (al::isRailReachedEnd(host) && host->mSpeed > 0.0f)) host->mSpeed = 0.0f;
        sead::Vector3f* railDirPtr = &al::getRailDir(host);
        railDir.x = railDirPtr->x;
        railDir.y = railDirPtr->y;
        railDir.z = railDirPtr->z;
    }
    frontDir = *&sead::Vector3f::ez;
    al::verticalizeVec(&frontDir, al::getGravity(host), railDir);
    if (!al::normalizeOrZero(&frontDir)) {
        sead::Vector3f* gravity = &al::getGravity(host);
        f32 upZ = -gravity->z;
        f32 upY = -gravity->y;
        upVec.x = -gravity->x;
        upVec.y = upY;
        upVec.z = upZ;
        al::makeQuatFrontUp(al::getQuatPtr(host), frontDir, upVec);
    }
    wheelOffsetL2.x = 200.0f;
    wheelOffsetL2.y = 0.0f;
    wheelOffsetL2.z = 0.0f;
    al::multVecPose(&wheelPosL, host, wheelOffsetL2);
    wheelOffsetR2.x = -200.0f;
    wheelOffsetR2.y = 0.0f;
    wheelOffsetR2.z = 0.0f;
    al::multVecPose(&wheelPosR, host, wheelOffsetR2);
    wheelMoveL.setSub(wheelPosL, lastWheelPosL);
    host->mWheelSpeedL = (railDir.x * wheelMoveL.x + railDir.y * wheelMoveL.y + railDir.z * wheelMoveL.z) * 0.01f * 57.295776f;
    wheelMoveR.setSub(wheelPosR, lastWheelPosR);
    host->mWheelSpeedR = (railDir.x * wheelMoveR.x + railDir.y * wheelMoveR.y + railDir.z * wheelMoveR.z) * 0.01f * 57.295776f;
}

BalanceTruck::BalanceTruck(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mBlockRailRider = NULL;
    mSwitchKeepOnAreaGroup = NULL;
    mSwitchOnAreaGroup = NULL;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mInitQuat.x = sead::Quatf::unit.x;
    mInitQuat.y = x5;
    mInitQuat.z = x6;
    mInitQuat.w = x7;
    mFallVelocity = *&sead::Vector3f::zero;
    mTilt = 0.0f;
    mBoardAngle = 0.0f;
    mRideSide = 0;
    mRideSideBefore = 0;
    mSpeed = 0.0f;
    mWheelAngleL = 0.0f;
    mWheelAngleR = 0.0f;
    mWheelSpeedL = 0.0f;
    mWheelSpeedR = 0.0f;
    mTiltFrame = 0;
}

bool al::isRailReachedStart(al::LiveActor* actor)
{
    return actor->mRailKeeper->mRailRider->isReachedStart();
}
