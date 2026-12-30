#include "Library/Camera/FixAllCamera.hpp"

#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::FixAllCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    al::tryGetByamlV3f(&mCameraPos, *iter, "CameraPos");
    al::tryGetByamlV3f(&mLookAtPos, *iter, "LookAtPos");
}

al::FixAllCamera::FixAllCamera(const char* name)
    : al::Camera(name)
{
    f32 z;
    f32 y;
    mCameraPos.x = 0.0f;
    mCameraPos.y = 1000.0f;
    mCameraPos.z = 1000.0f;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mLookAtPos.x = sead::Vector3f::zero.x;
    mLookAtPos.y = y;
    mLookAtPos.z = z;
}

void al::FixAllCamera::calc()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    vector.setAdd(unk8, mCameraPos);
    mPosition = vector;
    vector2.setAdd(unk8, mLookAtPos);
    mLookAt = vector2;
    al::calcCameraUp(&mUp, mPosition, mLookAt);
}
