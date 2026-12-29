#include "Library/Camera/CameraTower.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::CameraTower::calc()
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f lookDir;
    sead::Vector3f upOffsetVec2;
    sead::Vector3f vector4;
    sead::Vector3f nextPosition;
    sead::Vector3f towerToPlayerDir;
    sead::Vector3f vector3;
    sead::Vector3f target;
    sead::Vector3f upOffsetVec;
    sead::Vector3f lookTarget;
    sead::Vector3f vector2;
    sead::Vector3f cameraOffset;
    sead::Vector3f vector;
    f32 z;
    f32 y;
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    f32 upOffset = mUpOffset;
    upOffsetVec.x = 0.0f;
    upOffsetVec.y = upOffset;
    upOffsetVec.z = 0.0f;
    vector.setAdd(*playerTrans, upOffsetVec);
    target = vector;
    vector3.setSub(target, mTowerPosition);
    towerToPlayerDir = vector3;
    al::verticalizeVec(&towerToPlayerDir, sead::Vector3f::ey, towerToPlayerDir);
    if (!al::normalizeOrZero(&towerToPlayerDir)) {
        if (!al::isCameraStarted()) {
            vector4.setSub(mPosition, mLookAt);
            lookDir = vector4;
            al::verticalizeVec(&lookDir, sead::Vector3f::ey, lookDir);
            al::normalize(&lookDir);
            al::rotateVecToVec(&towerToPlayerDir, &lookDir, &towerToPlayerDir, 3.0f);
        }
        f32 cosAngleV = cosF(mAngleV * 0.017453292f);
        f32 sinAngleV = sinF(mAngleV * 0.017453292f);
        cameraOffset = towerToPlayerDir;
        cameraOffset.setMul(cameraOffset, mDistance * cosAngleV);
        cameraOffset.y = mDistance * sinAngleV;
        if (!mIsDistanceFix) {
            lookTarget = target;
        } else {
            y = target.y;
            upOffsetVec2.x = 0.0f;
            upOffsetVec2.y = y;
            upOffsetVec2.z = 0.0f;
            vector5.setAdd(mTowerPosition, upOffsetVec2);
            lookTarget = vector5;
        }
        vector6.setAdd(lookTarget, cameraOffset);
        nextPosition = vector6;
        mVerticalAbsorber->update(&lookTarget, &nextPosition);
        mPosition = nextPosition;
        f32 y2 = unk8.y;
        f32 y3 = mPosition.y;
        f32 limitMin = mLimitYMin + y2;
        f32 limitMax = mLimitYMax + y2;
        if (y3 < limitMin) {
            y3 = limitMin;
        } else if (y3 > limitMax) {
            y3 = limitMax;
        }
        mPosition.y = y3;
        vector7.setAdd(lookTarget, mPosition);
        vector2 = vector7;
        vector8.setSub(vector2, nextPosition);
        f32 y4 = vector8.y;
        z = vector8.z;
        mLookAt.x = vector8.x;
        mLookAt.y = y4;
        mLookAt.z = z;
        f32 x66 = sead::Vector3f::ey.x;
        f32 s_001EBDCC = flt((s32)data_004305D8);
        mUp.z = data_004305DC;
        mUp.x = x66;
        mUp.y = s_001EBDCC;
    }
}

void al::CameraTower::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    al::tryGetByamlV3f(&mTowerPosition, *iter, "Position");
    iter->tryGetFloatByKey(&mDistance, "Distance");
    iter->tryGetFloatByKey(&mUpOffset, "UpOffset");
    iter->tryGetFloatByKey(&mAngleV, "AngleV");
    iter->tryGetBoolByKey(&mIsDistanceFix, "IsDistanceFix");
    iter->tryGetFloatByKey(&mLimitYMin, "LimitYMin");
    iter->tryGetFloatByKey(&mLimitYMax, "LimitYMax");
    mVerticalAbsorber->load(*iter);
}

al::CameraTower::CameraTower(const char* name)
    : al::Camera(name)
{
    mVerticalAbsorber = NULL;
    mTowerPosition = *&sead::Vector3f::zero;
    mDistance = 500.0f;
    mUpOffset = 100.0f;
    mAngleV = 30.0f;
    mIsDistanceFix = false;
    mLimitYMin = -3.40282347e38f;
    mLimitYMax = 3.40282347e38f;
    mVerticalAbsorber = new al::CameraVerticalAbsorber();
    func_0025BD20();
}
