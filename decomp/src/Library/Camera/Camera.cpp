#include "Library/Camera/Camera.hpp"

#include "Enemy/KuriboTail.hpp"
#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Camera/CameraRotatorParam.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::Camera::v7()
{

}

void al::Camera::setTargetPos(sead::Vector3f* targetPos)
{

}

void al::Camera::v4()
{

}

void al::Camera::v5()
{

}

void al::Camera::v3()
{

}

void al::Camera::calc()
{

}

void al::Camera::loadRail(const al::ByamlIter& rails)
{

}

void al::CameraRotatorParam::invalidate()
{
    mAngleMax = 0.0f;
}

void al::CameraRotatorParam::init(al::ByamlIter* info)
{
    al::ByamlIter byamlIter;
    info->tryGetIterByKey(&byamlIter, "Rotator");
    byamlIter.tryGetFloatByKey(&mAngleMax, "AngleMax");
}

al::CameraRotatorParam::CameraRotatorParam()
{
    mAngleMax = 30.0f;
}

void al::CameraDashAngleTunerParam::invalidate()
{
    mAddAngleMax = 0.0f;
    mZoomOutOffsetMax = 0.0f;
}

void al::CameraDashAngleTunerParam::init(al::ByamlIter* info)
{
    al::ByamlIter byamlIter;
    info->tryGetIterByKey(&byamlIter, "DashAngleTuner");
    byamlIter.tryGetFloatByKey(&mAddAngleMax, "AddAngleMax");
    byamlIter.tryGetFloatByKey(&mZoomOutOffsetMax, "ZoomOutOffsetMax");
}

al::CameraDashAngleTunerParam::CameraDashAngleTunerParam()
{
    mAddAngleMax = 15.0f;
    mZoomOutOffsetMax = 200.0f;
}

// The camera neither tilts when the player dashes nor can be turned by the player.
void al::Camera::invalidateAngleParams()
{
    mDashAngleTunerParam->invalidate();
    *unk44 = 0;
    mRotatorParam->invalidate();
}

void al::Camera::func_0025BD20()
{
    *unk44 = 1;
}

void al::Camera::load(al::ByamlIter* iter)
{
    iter->tryGetIntByKey(&mInterpoleFrame, "InterpoleFrame");
    if (mInterpoleFrame < 0) mInterpoleFrame = 0x1E;
    if (iter->isExistKey("VisionParam")) {
        al::CameraParamVision* visionParam = new al::CameraParamVision();
        mVisionParam = visionParam;
        (visionParam)->init(iter);
    }
    mDashAngleTunerParam->init(iter);
    mRotatorParam->init(iter);
}

al::Camera::Camera(const char* name)
{
    f32 y;
    f32 z;
    f32 x;
    mName = name;
    unk8 = *&sead::Vector3f::zero;
    mPosition.x = 0.0f;
    mPosition.y = 500.0f;
    mPosition.z = 500.0f;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mLookAt.x = sead::Vector3f::zero.x;
    mLookAt.z = z;
    mLookAt.y = y;
    x = sead::Vector3f::ey.x;
    f32 s_001EBDCC = flt((s32)data_004305D8);
    f32 x2 = data_004305DC;
    mInterpoleFrame = 0x1E;
    mVisionParam = NULL;
    mDashAngleTunerParam = NULL;
    unk44 = NULL;
    mRotatorParam = NULL;
    mUp.x = x;
    mUp.y = s_001EBDCC;
    mUp.z = x2;
    void* dashAngleTunerParam = operator new(8);
    if (dashAngleTunerParam) new (dashAngleTunerParam) al::CameraDashAngleTunerParam();
    mDashAngleTunerParam = (al::CameraDashAngleTunerParam*)dashAngleTunerParam;
    void* p2 = operator new(1);
    if (p2) field<u8>(p2, 0x0) = 0;
    unk44 = (u8*)p2;
    mRotatorParam = new al::CameraRotatorParam();
}
