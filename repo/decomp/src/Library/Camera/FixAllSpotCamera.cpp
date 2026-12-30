#include "Library/Camera/FixAllSpotCamera.hpp"

#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Camera/CameraFunction.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"

void al::FixAllSpotCamera::v3()
{
    al::Camera* camera = al::getCurrentCamera();
    if (camera) {
        mPosition = camera->mPosition;
        mLookAt = camera->mLookAt;
        mUp = camera->mUp;
        al::CameraParamVision* cameraParamVision = al::getCameraParamVision(camera);
        mVisionParam->mFovyDegree = cameraParamVision->mFovyDegree;
        mVisionParam->mStereovisionDistance = cameraParamVision->mStereovisionDistance;
        mVisionParam->mStereovisionDepth = cameraParamVision->mStereovisionDepth;
    }
}

al::FixAllSpotCamera::FixAllSpotCamera(const char* name)
    : al::Camera(name)
{
    mVisionParam = new al::CameraParamVision();
}

void al::FixAllSpotCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    invalidateAngleParams();
}
