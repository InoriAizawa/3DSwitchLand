#include "Library/Camera/CameraFunction.hpp"

#include "Enemy/StereoCamera.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Crt/TanF.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sead/StereoCameraCalc.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::StereoCamera::calcMatrices(sead::PerspectiveProjection* projection, sead::LookAtCamera* camera, f32 depthLevel, f32 factor)
{
    sead::calcStereoMatrices(&mStereoCamera, &mLeftProjection, &mLeftCamera, &mRightProjection, depthLevel, factor, &mRightCamera, projection, camera, false);
}

void sead::PerspectiveProjection::set(f32 near, f32 far, f32 fovy, f32 aspect)
{
    mNear = near;
    mFar = far;
    mIsDirty = true;
    mFovy = fovy;
    f32 halfFovy = fovy * 0.5f;
    mFovySin = sinF(halfFovy);
    mFovyCos = cosF(halfFovy);
    mFovyTan = tanF(halfFovy);
    mIsDirty = true;
    mAspect = aspect;
}

al::CameraParamVision* al::getCameraParamVision(al::Camera* camera)
{
    al::CameraParamVision* visionParam = camera->mVisionParam;
    if (visionParam) return visionParam;
    return al::getDefaultCameraParamVision();
}

bool al::CameraInterpole::isActive()
{
    s32 frameNum = mFrameNum;
    if (frameNum != 0) frameNum = 1;
    return frameNum;
}

// Replaces the up vector when the camera looks almost straight along it.
bool al::correctCameraUp(sead::Vector3f* up, sead::Vector3f* pos, sead::Vector3f* at)
{
    s32 work[20];
    sead::Vector3f* newUp;
    sead::Vector3f* front;
    sead::Matrix34f* mtx;
    ((sead::Vector3f*)((s32)work + 64))->setSub(*at, *pos);
    copy<3>(work, (void*)((s32)work + 64));
    al::normalizeOrDirZ((sead::Vector3f*)work);
    bool isParallel = al::isParallelDirection(*(sead::Vector3f*)work, *up, 0.01f);
    if (isParallel) {
        nn::math::MTX34Copy((sead::Matrix34f*)((s32)work + 16), &sIdentityMatrix34);
        if (!al::isParallelDirection(*(sead::Vector3f*)work, sead::Vector3f::ey, 0.01f)) {
            newUp = &sead::Vector3f::ey;
            front = (sead::Vector3f*)work;
            mtx = (sead::Matrix34f*)((s32)work + 16);
        } else {
            newUp = (sead::Vector3f*)((s32)work + 64);
            front = (sead::Vector3f*)work;
            mtx = (sead::Matrix34f*)((s32)work + 16);
            f32 backY = -sead::Vector3f::ez.y;
            f32 backZ = -sead::Vector3f::ez.z;
            field<f32>(work, 0x40) = -sead::Vector3f::ez.x;
            field<f32>(work, 0x44) = backY;
            field<f32>(work, 0x48) = backZ;
        }
        al::makeMtxFrontUp(mtx, *front, *newUp);
        up->x = field<f32>(work, 0x14);
        up->y = field<f32>(work, 0x24);
        up->z = field<f32>(work, 0x34);
        isParallel = true;
    }
    return isParallel;
}

void al::calcLookAtCamera(al::Camera* camera, sead::LookAtCamera* lookAtCamera)
{
    lookAtCamera->mPos = camera->mPosition;
    lookAtCamera->mAt = camera->mLookAt;
    lookAtCamera->mUp = camera->mUp;
    lookAtCamera->mUp.normalize();
}
