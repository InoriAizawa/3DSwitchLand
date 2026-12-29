#include "Camera/BottomScreenCameraParam.hpp"

#include "Camera/BottomScreenCamera.hpp"
#include "Camera/BottomScreenStereoCamera.hpp"
#include "Enemy/StereoCamera.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void BottomScreenStereoCamera::update()
{
    BottomScreenCamera::update();
    mStereoCamera->calcMatrices(mProjection, mCamera, mDepthLevel, mFactor);
}

BottomScreenStereoCamera::BottomScreenStereoCamera(const char* name, const BottomScreenCameraParam& param, f32 aspect)
    : BottomScreenCamera(name, param, aspect)
{
    mStereoCamera = NULL;
    mDepthLevel = param.mDepthLevel;
    mFactor = param.mFactor;
    sead::StereoCamera* stereoCamera = new sead::StereoCamera();
    mStereoCamera = stereoCamera;
    (stereoCamera)->initialize();
    mStereoCamera->setLimitParallax(10.0f);
}
