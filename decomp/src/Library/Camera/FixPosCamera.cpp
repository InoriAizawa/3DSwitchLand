#include "Library/Camera/FixPosCamera.hpp"

#include "Enemy/KuriboTail.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::FixPosCamera::calc()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    f32 upOffset = mUpOffset;
    vector2.x = 0.0f;
    vector2.y = upOffset;
    vector2.z = 0.0f;
    vector.setAdd(*vector3f, vector2);
    mLookAt = vector;
    vector3.setAdd(mCameraPos, unk8);
    mPosition = vector3;
    f32 x9 = sead::Vector3f::ey.x;
    f32 s_001EBDCC = flt((s32)data_004305D8);
    mUp.z = data_004305DC;
    mUp.x = x9;
    mUp.y = s_001EBDCC;
}

void al::FixPosCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    al::tryGetByamlV3f(&mCameraPos, *iter, "CameraPos");
    iter->tryGetFloatByKey(&mUpOffset, "UpOffset");
}

al::FixPosCamera::FixPosCamera(const char* name)
    : al::Camera(name)
{
    mCameraPos.x = 0.0f;
    mCameraPos.y = 1000.0f;
    mCameraPos.z = 1000.0f;
    mUpOffset = 150.0f;
}
