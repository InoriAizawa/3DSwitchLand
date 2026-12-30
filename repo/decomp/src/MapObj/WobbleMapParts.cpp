#include "MapObj/WobbleMapParts.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WobbleMapPartsNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

bool WobbleMapParts::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 b64[17];
    bool isFloorTouch = al::isMsgPlayerFloorTouch(msg);
    if (isFloorTouch) {
        if (!al::isMySensor(self, this)) {
            sead::Vector3f* vector3f = &al::getActorTrans(self);
            field<s32>(b64, 0x18) = bits(vector3f->x);
            field<s32>(b64, 0x1C) = bits(vector3f->y);
            field<s32>(b64, 0x20) = bits(vector3f->z);
        } else {
            field<s32>(b64, 0x18) = bits(other->mPosition.x);
            field<s32>(b64, 0x1C) = bits(other->mPosition.y);
            field<s32>(b64, 0x20) = bits(other->mPosition.z);
        }
        ((sead::Vector3f*)((s32)b64 + 0x30))->setSub(*(sead::Vector3f*)((s32)b64 + 0x18), al::getTrans(this));
        copy<3>((void*)((s32)b64 + 0x24), (void*)((s32)b64 + 0x30));
        al::verticalizeVec((sead::Vector3f*)((s32)b64 + 0xC), mInitUpDir, *(sead::Vector3f*)((s32)b64 + 0x24));
        f32 x9 = field<f32>(b64, 0xC);
        f32 x10 = field<f32>(b64, 0x10);
        f32 x11 = field<f32>(b64, 0x14);
        f32 distance = __builtin_sqrtf(x9 * x9 + x10 * x10 + x11 * x11);
        f32 angleRate = al::normalize(distance, 0.0f, 100.0f);
        if (!al::isNearZero(distance, 0.001f)) {
            ((sead::Vector3f*)((s32)b64 + 0xC))->setMul(*(sead::Vector3f*)((s32)b64 + 0xC), sinF(mAngleMax * angleRate * 0.017453292f) / distance);
        } else {
            field<s32>(b64, 0xC) = bits(sead::Vector3f::zero.x);
            field<s32>(b64, 0x10) = bits(sead::Vector3f::zero.y);
            field<s32>(b64, 0x14) = bits(sead::Vector3f::zero.z);
        }
        ((sead::Vector3f*)((s32)b64 + 0x34))->setMul(mInitUpDir, cosF(mAngleMax * angleRate * 0.017453292f));
        copy<3>(b64, (void*)((s32)b64 + 0x34));
        ((sead::Vector3f*)((s32)b64 + 0x34))->setAdd(*(sead::Vector3f*)b64, *(sead::Vector3f*)((s32)b64 + 0xC));
        copy<3>(&mTargetUpDir, (void*)((s32)b64 + 0x34));
        isFloorTouch = true;
    }
    return isFloorTouch;
}

void WobbleMapParts::init(const al::ActorInitInfo& info)
{
    f32 y;
    f32 z;
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    sead::Quatf* quatf = &al::getQuat(this);
    mInitQuat.x = quatf->x;
    mInitQuat.y = quatf->y;
    mInitQuat.z = quatf->z;
    mInitQuat.w = quatf->w;
    mTiltQuat = mInitQuat;
    mTiltQuat.w = mInitQuat.w;
    al::calcUpDirByQuat(&mInitUpDir, mInitQuat);
    y = mInitUpDir.y;
    z = mInitUpDir.z;
    mTargetUpDir.x = mInitUpDir.x;
    mTargetUpDir.y = y;
    mTargetUpDir.z = z;
    al::tryGetArg0(&mAngleMax, info);
    rp::createChildSteps(info, this);
    al::initNerve(this, &sWobbleMapPartsNrvWait, 0);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

void WobbleMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    ((WobbleMapParts*)a1->mHost)->exeWait();
}

WobbleMapParts::WobbleMapParts(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    f32 y;
    f32 z;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mInitQuat.x = sead::Quatf::unit.x;
    mInitQuat.y = x5;
    mInitQuat.z = x6;
    mInitQuat.w = x7;
    f32 x8 = flt((s32)data_004305D8);
    f32 x9 = data_004305DC;
    mInitUpDir.x = sead::Vector3f::ey.x;
    mInitUpDir.y = x8;
    mInitUpDir.z = x9;
    f32 x10 = flt((s32)data_00430504);
    f32 x11 = data_00430508;
    f32 x12 = flt((s32)data_0043050C);
    mTiltQuat.x = sead::Quatf::unit.x;
    mTiltQuat.y = x10;
    mTiltQuat.z = x11;
    mTiltQuat.w = x12;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mAngleVelocity.x = sead::Vector3f::zero.x;
    mAngleVelocity.y = y;
    mAngleVelocity.z = z;
    f32 x13 = sead::Vector3f::ey.x;
    f32 x14 = flt((s32)data_004305D8);
    f32 x15 = data_004305DC;
    mAngleMax = 45.0f;
    mTargetUpDir.x = x13;
    mTargetUpDir.y = x14;
    mTargetUpDir.z = x15;
    mIsAtLimit = false;
}
