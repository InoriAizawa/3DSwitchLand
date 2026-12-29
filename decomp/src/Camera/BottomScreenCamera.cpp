#include "Camera/BottomScreenCamera.hpp"

#include "Camera/BottomScreenCameraParam.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Library/Camera/PropellerCamera.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void BottomScreenCamera::update()
{
    sead::Vector3f cameraPos;
    sead::Vector3f scaledFront;
    sead::Quatf yawQuat;
    sead::Vector3f cameraOffset;
    sead::Matrix34f pitchMtx;
    sead::Matrix34f yawMtx;
    sead::Matrix34f poseMtx;
    sead::Vector3f pitchAxis;
    sead::Vector3f frontDir;
    sead::Quatf pitchQuat;
    f32 axisX = -sead::Vector3f::ex.x;
    f32 axisY = -sead::Vector3f::ex.y;
    pitchAxis.z = -sead::Vector3f::ex.z;
    pitchAxis.x = axisX;
    pitchAxis.y = axisY;
    makeQuat(&pitchQuat, &pitchAxis, mPitchDegree * 0.017453292f);
    makeRotation(&pitchMtx, &pitchQuat);
    makeQuat(&yawQuat, &sead::Vector3f::ey, mYawDegree * 0.017453292f);
    makeRotation(&yawMtx, &yawQuat);
    al::multMtx(&poseMtx, yawMtx, pitchMtx);
    frontDir = *&sead::Vector3f::ez;
    transformVector(&frontDir, &poseMtx, &frontDir);
    scaledFront.setMul(frontDir, mDistance);
    cameraOffset = scaledFront;
    cameraPos.setAdd(mTarget, cameraOffset);
    f32 cameraY = cameraPos.y;
    f32 cameraZ = cameraPos.z;
    sead::LookAtCamera* camera = mCamera;
    camera->mPos.x = cameraPos.x;
    camera->mPos.y = cameraY;
    camera->mPos.z = cameraZ;
    sead::LookAtCamera* camera2 = mCamera;
    camera2->mAt = mTarget;
    sead::LookAtCamera* camera3 = mCamera;
    camera3->mUp.x = sead::Vector3f::ey.x;
    camera3->mUp.y = flt((s32)data_004305D8);
    camera3->mUp.z = data_004305DC;
    f32 upLength = camera3->mUp.normalize();
    sead::LookAtCamera* camera4 = mCamera;
    camera4->doUpdateMatrix(&camera4->mMatrix);
    mProjection->set(100.0f, 30000.0f, mFovyDegree * 0.017453292f, mAspect);
}

BottomScreenCamera::BottomScreenCamera(const char* name, const BottomScreenCameraParam& param, f32 aspect)
{
    mCamera = NULL;
    mProjection = NULL;
    f32 x = param.mTarget.x;
    f32 y = param.mTarget.y;
    f32 z = param.mTarget.z;
    f32 distance = param.mDistance;
    f32 pitchDegree = param.mPitchDegree;
    f32 yawDegree = param.mYawDegree;
    f32 fovyDegree = param.mFovyDegree;
    mAspect = aspect;
    mTarget.x = x;
    mTarget.y = y;
    mTarget.z = z;
    mDistance = distance;
    mPitchDegree = pitchDegree;
    mYawDegree = yawDegree;
    mFovyDegree = fovyDegree;
    void* newCamera = operator new(0x58);
    if (newCamera) {
        void* lookAtCamera = newCamera;
        field<s32>(newCamera, 0x0) = (s32)data_003DA854;
        nn::math::MTX34Copy((sead::Matrix34f*)((u8*)newCamera + 0x4), &sIdentityMatrix34);
        field<s32>(lookAtCamera, 0x0) = (s32)data_003D9628;
        field<f32>(lookAtCamera, 0x34) = 0.0f;
        field<f32>(lookAtCamera, 0x38) = 0.0f;
        field<f32>(lookAtCamera, 0x3C) = 10.0f;
        field<f32>(lookAtCamera, 0x40) = 0.0f;
        field<f32>(lookAtCamera, 0x44) = 0.0f;
        field<f32>(lookAtCamera, 0x48) = 0.0f;
        field<f32>(lookAtCamera, 0x4C) = 0.0f;
        field<f32>(lookAtCamera, 0x50) = 1.0f;
        newCamera = lookAtCamera;
        field<f32>(lookAtCamera, 0x54) = 0.0f;
    }
    mCamera = (sead::LookAtCamera*)newCamera;
    mProjection = new sead::PerspectiveProjection();
}
