#include "Library/Camera/FixPosSpotCamera.hpp"

#include "Enemy/KuriboTail.hpp"
#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Camera/CameraFunction.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::FixPosSpotCamera::v3()
{
    al::Camera* camera = al::getCurrentCamera();
    if (camera) {
        mPosition = camera->mPosition;
        al::CameraParamVision* cameraParamVision = al::getCameraParamVision(camera);
        mVisionParam->mFovyDegree = cameraParamVision->mFovyDegree;
        mVisionParam->mStereovisionDistance = cameraParamVision->mStereovisionDistance;
        mVisionParam->mStereovisionDepth = cameraParamVision->mStereovisionDepth;
    }
}

void al::FixPosSpotCamera::calc()
{
    sead::Vector3f vector2;
    sead::Vector3f offset;
    sead::Vector3f lookDir;
    sead::Vector3f vector;
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    f32 upOffset = mUpOffset;
    offset.x = 0.0f;
    offset.y = upOffset;
    offset.z = 0.0f;
    vector.setAdd(*playerTrans, offset);
    mLookAt = vector;
    vector2.setSub(mLookAt, mPosition);
    lookDir = vector2;
    if (!al::isParallelDirection(lookDir, sead::Vector3f::ey, 0.01f)) {
        f32 upX = sead::Vector3f::ey.x;
        f32 upY = flt((s32)data_004305D8);
        mUp.z = data_004305DC;
        mUp.x = upX;
        mUp.y = upY;
        return;
    }
    f32 frontZ = -sead::Vector3f::ez.z;
    f32 frontY = -sead::Vector3f::ez.y;
    mUp.x = -sead::Vector3f::ez.x;
    mUp.y = frontY;
    mUp.z = frontZ;
}

void al::FixPosSpotCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    iter->tryGetFloatByKey(&mUpOffset, "UpOffset");
    invalidateAngleParams();
}

al::FixPosSpotCamera::FixPosSpotCamera(const char* name)
    : al::Camera(name)
{
    mUpOffset = 150.0f;
    mVisionParam = new al::CameraParamVision();
}
