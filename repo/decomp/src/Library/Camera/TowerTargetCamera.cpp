#include "Library/Camera/TowerTargetCamera.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::TowerTargetCamera::setTargetPos(sead::Vector3f* targetPos)
{
    mTargetPos = targetPos;
}

void al::TowerTargetCamera::calc()
{
    s32 b68[21];
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    s32 upOffset = bits(mUpOffset);
    field<f32>(b68, 0x38) = 0.0f;
    field<s32>(b68, 0x3C) = upOffset;
    field<f32>(b68, 0x40) = 0.0f;
    ((sead::Vector3f*)((s32)b68 + 0x44))->setAdd(*playerTrans, *(sead::Vector3f*)((s32)b68 + 0x38));
    copy<3>(b68, (void*)((s32)b68 + 0x44));
    ((sead::Vector3f*)((s32)b68 + 0x44))->setSub(*(sead::Vector3f*)b68, *mTargetPos);
    copy<3>((void*)((s32)b68 + 0xC), (void*)((s32)b68 + 0x44));
    al::verticalizeVec((sead::Vector3f*)((s32)b68 + 0xC), sead::Vector3f::ey, *(sead::Vector3f*)((s32)b68 + 0xC));
    f32 toPlayerX = field<f32>(b68, 0xC);
    f32 toPlayerY = field<f32>(b68, 0x10);
    f32 toPlayerZ = field<f32>(b68, 0x14);
    if (!(mTargetRadius > __builtin_sqrtf(toPlayerX * toPlayerX + toPlayerY * toPlayerY + toPlayerZ * toPlayerZ))) {
        if (!al::normalizeOrZero((sead::Vector3f*)((s32)b68 + 0xC))) {
            ((sead::Vector3f*)((s32)b68 + 0x44))->setSub(mPosition, mLookAt);
            copy<3>((void*)((s32)b68 + 0x18), (void*)((s32)b68 + 0x44));
            al::verticalizeVec((sead::Vector3f*)((s32)b68 + 0x18), sead::Vector3f::ey, *(sead::Vector3f*)((s32)b68 + 0x18));
            al::normalize((sead::Vector3f*)((s32)b68 + 0x18));
            al::rotateVecToVec((sead::Vector3f*)((s32)b68 + 0xC), (sead::Vector3f*)((s32)b68 + 0x18), (sead::Vector3f*)((s32)b68 + 0xC), 5.0f);
            f32 cosV = cosF(mAngleV * 0.017453292f);
            f32 sinV = sinF(mAngleV * 0.017453292f);
            copy<3>((void*)((s32)b68 + 0x2C), (void*)((s32)b68 + 0xC));
            ((sead::Vector3f*)((s32)b68 + 0x2C))->setMul(*(sead::Vector3f*)((s32)b68 + 0x2C), mDistance * cosV);
            field<f32>(b68, 0x30) = mDistance * sinV;
            copy<3>(&mLookAt, b68);
            ((sead::Vector3f*)((s32)b68 + 0x44))->setAdd(mLookAt, *(sead::Vector3f*)((s32)b68 + 0x2C));
            copy<3>(&mPosition, (void*)((s32)b68 + 0x44));
            mVerticalAbsorber->update(&mLookAt, &mPosition);
        }
    } else {
        copy<3>(&mLookAt, b68);
        mVerticalAbsorber->update(&mLookAt, &mPosition);
    }
}

void al::TowerTargetCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    iter->tryGetFloatByKey(&mDistance, "Distance");
    iter->tryGetFloatByKey(&mAngleV, "AngleV");
    iter->tryGetFloatByKey(&mUpOffset, "UpOffset");
    iter->tryGetFloatByKey(&mTargetRadius, "TargetRadius");
    mVerticalAbsorber->load(*iter);
}

al::TowerTargetCamera::TowerTargetCamera(const char* name)
    : al::Camera(name)
{
    mVerticalAbsorber = NULL;
    mDistance = 900.0f;
    mUpOffset = 200.0f;
    mAngleV = 30.0f;
    mTargetRadius = 250.0f;
    mTargetPos = NULL;
    mVerticalAbsorber = new al::CameraVerticalAbsorber();
}
