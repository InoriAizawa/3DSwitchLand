#include "Library/Camera/FollowCamera.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::FollowCamera::v3()
{
    sead::Vector3f* vector3f = al::getSceneCameraPos();
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    mPosition.z = vector3f->z;
    mPosition.x = x;
    mPosition.y = y;
}

void al::FollowCamera::calc()
{
    s32 bc0[40];
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    s32 upOffset = bits(mUpOffset);
    field<f32>(bc0, 0x70) = 0.0f;
    field<s32>(bc0, 0x74) = upOffset;
    field<f32>(bc0, 0x78) = 0.0f;
    ((sead::Vector3f*)((s32)bc0 + 0x7C))->setAdd(*playerTrans, *(sead::Vector3f*)((s32)bc0 + 0x70));
    copy<3>((void*)((s32)bc0 + 0x54), (void*)((s32)bc0 + 0x7C));
    ((sead::Vector3f*)((s32)bc0 + 0x48))->setSub(mPosition, *(sead::Vector3f*)((s32)bc0 + 0x54));
    copy<3>((void*)((s32)bc0 + 0x18), (void*)((s32)bc0 + 0x48));
    copy<3>((void*)((s32)bc0 + 0x30), (void*)&sead::Vector3f::ez);
    al::verticalizeVec((sead::Vector3f*)((s32)bc0 + 0x30), sead::Vector3f::ey, *(sead::Vector3f*)((s32)bc0 + 0x18));
    f32 x13 = field<f32>(bc0, 0x30);
    f32 pushDistance = mPushDistance;
    f32 x14 = field<f32>(bc0, 0x34);
    f32 x15 = field<f32>(bc0, 0x38);
    f32 distance = __builtin_sqrtf(x13 * x13 + x14 * x14 + x15 * x15);
    f32 pullDistance = mPullDistance;
    if (distance < pushDistance) {
        distance = pushDistance;
    } else if (distance > pullDistance) {
        distance = pullDistance;
    }
    f32 dot = field<f32>(bc0, 0x18) * x13 + field<f32>(bc0, 0x1C) * x14 + field<f32>(bc0, 0x20) * x15;
    crossProduct((sead::Vector3f*)((s32)bc0 + 0x7C), (sead::Vector3f*)((s32)bc0 + 0x18), (sead::Vector3f*)((s32)bc0 + 0x30));
    f32 x22 = field<f32>(bc0, 0x84);
    f32 x23 = field<f32>(bc0, 0x7C);
    f32 x24 = field<f32>(bc0, 0x80);
    f32 angle = atan2F(__builtin_sqrtf(x23 * x23 + x24 * x24 + x22 * x22), dot) * 57.295776f;
    f32 lowAngle = mLowAngle;
    f32 highAngle = mHighAngle;
    if (angle < lowAngle) {
        angle = lowAngle;
    } else if (angle > highAngle) {
        angle = highAngle;
    }
    al::rotateVecToVec((sead::Vector3f*)((s32)bc0 + 0x18), (sead::Vector3f*)((s32)bc0 + 0x30), &sead::Vector3f::ey, angle);
    f32 x33 = cosF(angle * 0.017453292f);
    f32 x37 = field<f32>(bc0, 0x18);
    f32 length = distance / x33;
    f32 x39 = field<f32>(bc0, 0x1C);
    f32 x40 = field<f32>(bc0, 0x20);
    f32 x41 = __builtin_sqrtf(x37 * x37 + x39 * x39 + x40 * x40);
    if (x41 > 0.0f) {
        f32 x42 = length / x41;
        field<f32>(bc0, 0x18) = x37 * x42;
        field<f32>(bc0, 0x1C) = x39 * x42;
        field<f32>(bc0, 0x20) = x40 * x42;
    }
    ((sead::Vector3f*)((s32)bc0 + 0x48))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0x54), *(sead::Vector3f*)((s32)bc0 + 0x18));
    copy<3>((void*)((s32)bc0 + 0x3C), (void*)((s32)bc0 + 0x48));
    mVerticalAbsorber->update((sead::Vector3f*)((s32)bc0 + 0x54), (sead::Vector3f*)((s32)bc0 + 0x3C));
    ((sead::Vector3f*)((s32)bc0 + 0x48))->setAdd(mLimitBoxMax, unk8);
    copy<3>((void*)((s32)bc0 + 0x88), (void*)((s32)bc0 + 0x48));
    ((sead::Vector3f*)((s32)bc0 + 0x48))->setAdd(mLimitBoxMin, unk8);
    copy<3>((void*)((s32)bc0 + 0x60), (void*)((s32)bc0 + 0x48));
    al::clampVec3f((sead::Vector3f*)((s32)bc0 + 0x3C), *(sead::Vector3f*)((s32)bc0 + 0x60), *(sead::Vector3f*)((s32)bc0 + 0x88));
    f32 rate = 0.2f;
    if (al::isCameraStarted()) {
        rate = 1.0f;
    } else if (rp::isPlayerFlyPropeller()) {
        rate = 0.9f;
    }
    f32 prevRate = 1.0f - rate;
    ((sead::Vector3f*)((s32)bc0 + 0x7C))->setMul(*(sead::Vector3f*)((s32)bc0 + 0x3C), rate);
    copy<3>((void*)((s32)bc0 + 0xC), (void*)((s32)bc0 + 0x7C));
    ((sead::Vector3f*)((s32)bc0 + 0x7C))->setMul(mPosition, prevRate);
    copy<3>((void*)((s32)bc0 + 0x24), (void*)((s32)bc0 + 0x7C));
    ((sead::Vector3f*)((s32)bc0 + 0x7C))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0xC), *(sead::Vector3f*)((s32)bc0 + 0x24));
    s32 v11 = field<s32>(bc0, 0x7C);
    s32 v12 = field<s32>(bc0, 0x80);
    s32 v13 = field<s32>(bc0, 0x84);
    field<s32>(bc0, 0x0) = v11;
    field<s32>(bc0, 0x4) = v12;
    field<s32>(bc0, 0x8) = v13;
    mPosition.x = flt(v11);
    mPosition.y = flt(v12);
    mPosition.z = flt(v13);
    ((sead::Vector3f*)((s32)bc0 + 0x7C))->setMul(*(sead::Vector3f*)((s32)bc0 + 0x54), rate);
    copy<3>((void*)((s32)bc0 + 0xC), (void*)((s32)bc0 + 0x7C));
    ((sead::Vector3f*)((s32)bc0 + 0x7C))->setMul(mLookAt, prevRate);
    copy<3>(bc0, (void*)((s32)bc0 + 0x7C));
    ((sead::Vector3f*)((s32)bc0 + 0x7C))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0xC), *(sead::Vector3f*)bc0);
    s32 v14 = field<s32>(bc0, 0x7C);
    s32 v15 = field<s32>(bc0, 0x80);
    s32 v16 = field<s32>(bc0, 0x84);
    field<s32>(bc0, 0x24) = v14;
    field<s32>(bc0, 0x28) = v15;
    field<s32>(bc0, 0x2C) = v16;
    mLookAt.x = flt(v14);
    mLookAt.y = flt(v15);
    mLookAt.z = flt(v16);
    al::calcCameraUp(&mUp, mPosition, mLookAt);
}

void al::FollowCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    iter->tryGetFloatByKey(&mPushDistance, "PushDistance");
    iter->tryGetFloatByKey(&mPullDistance, "PullDistance");
    iter->tryGetFloatByKey(&mLowAngle, "LowAngle");
    iter->tryGetFloatByKey(&mHighAngle, "HighAngle");
    iter->tryGetFloatByKey(&mUpOffset, "UpOffset");
    al::tryGetByamlV3f(&mLimitBoxMin, *iter, "LimitBoxMin");
    al::tryGetByamlV3f(&mLimitBoxMax, *iter, "LimitBoxMax");
    mVerticalAbsorber->load(*iter);
}

al::FollowCamera::FollowCamera(const char* name)
    : al::Camera(name)
{
    mVerticalAbsorber = NULL;
    mPushDistance = 500.0f;
    mPullDistance = 800.0f;
    mLowAngle = 15.0f;
    mHighAngle = 30.0f;
    mUpOffset = 100.0f;
    mLimitBoxMin.x = -3.40282347e38f;
    mLimitBoxMin.y = -3.40282347e38f;
    mLimitBoxMin.z = -3.40282347e38f;
    mLimitBoxMax.x = 3.40282347e38f;
    mLimitBoxMax.y = 3.40282347e38f;
    mLimitBoxMax.z = 3.40282347e38f;
    mVerticalAbsorber = new al::CameraVerticalAbsorber();
    func_0025BD20();
}
