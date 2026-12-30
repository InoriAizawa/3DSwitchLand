#include "Camera/CameraShaker.hpp"

#include "Camera/CameraShakeParam.hpp"
#include "Camera/CameraShakeType.hpp"
#include "Camera/CameraShakerFunctor.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Execute/ExecutorFunctorRegister.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_003A89BC;
extern s32 data_003A89C0;

void CameraShaker::update()
{
    s32 nextStep;
    s32 step = mStep;
    if (step >= 0) {
        CameraShakeParam* cameraShakeParam = &sCameraShakeParams[mType];
        s32 stepNum = cameraShakeParam->mStepNum;
        if (stepNum > step) {
            f32 wave = cosF((f32)cameraShakeParam->mWaveNum * 360.0f / (f32)stepNum * (f32)step * 0.017453292f);
            s32 stepNum2 = cameraShakeParam->mStepNum;
            s32 step2 = mStep;
            nextStep = step2 + 1;
            f32 offset = (f32)(stepNum2 - step2) * 0.001f * cameraShakeParam->mStrength / (f32)stepNum2 * wave;
            mOffsetX = offset;
            mOffsetY = offset;
        } else {
            nextStep = -1;
            mOffsetX = 0.0f;
            mOffsetY = 0.0f;
        }
        mStep = nextStep;
    }
    sead::PerspectiveProjection* projection = mProjection;
    projection->mOffsetX = mOffsetX;
    projection->mOffsetY = mOffsetY;
    projection->mIsDirty = true;
}

void CameraShaker::startWeak()
{
    s32 step = mStep;
    if (step > 0) {
        CameraShakeType type = mType;
        if (type <= cCameraShakeType_Weak) {
            CameraShakeParam* cameraShakeParam = &sCameraShakeParams[type];
            if ((f32)step < (f32)(cameraShakeParam->mStepNum / cameraShakeParam->mWaveNum)) return;
        }
    }
    mStep = 0;
    mType = cCameraShakeType_Weak;
}

CameraShaker::CameraShaker(sead::PerspectiveProjection* projection)
{
    al::FunctorBase functorBase;
    mStep = -1;
    mProjection = projection;
    mOffsetX = 0.0f;
    mOffsetY = 0.0f;
    mType = cCameraShakeType_Middle;
    s32 v = data_003A89C0;
    functorBase.mFunction = data_003A89BC;
    functorBase.mFunctionAdjustment = v;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5B2C;
    functorBase.mObject = this;
    al::registerExecutorFunctor("\203\112\203\201\203\211\220\125\223\256" /* カメラ振動 */, functorBase);
}
