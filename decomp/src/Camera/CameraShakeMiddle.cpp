#include "Camera/CameraShakeMiddle.hpp"

#include "Camera/CameraShakeParam.hpp"
#include "Camera/CameraShakeType.hpp"
#include "Camera/CameraShaker.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::startCameraShakeMiddle()
{
    rp::getCameraShaker()->startMiddle();
}

// A stronger shaking that is still in its first swing goes on.
void CameraShaker::startMiddle()
{
    s32 step = mStep;
    if (step > 0) {
        CameraShakeType type = mType;
        if (type <= cCameraShakeType_Middle) {
            CameraShakeParam* cameraShakeParam = &sCameraShakeParams[type];
            if ((f32)step < (f32)(cameraShakeParam->mStepNum / cameraShakeParam->mWaveNum)) return;
        }
    }
    mStep = 0;
    mType = cCameraShakeType_Middle;
}
