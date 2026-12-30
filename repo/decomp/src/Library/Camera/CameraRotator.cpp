#include "Library/Camera/CameraRotator.hpp"

#include "Enemy/KuriboTail.hpp"
#include "Library/Camera/CameraRotatorParam.hpp"
#include "Library/Camera/SceneCameraFovy.hpp"
#include "Library/Crt/TanF.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::CameraRotator::resetDirection()
{
    mDirection = 0;
}

void al::CameraRotator::update(sead::LookAtCamera* lookAtCamera, al::CameraRotatorParam* param)
{
    sead::Vector3f newAt;
    sead::Vector3f newLookDir;
    sead::Vector3f lookDirN;
    sead::Vector3f lookDir;
    mParam = param;
    if (param->mAngleMax == 0.0f) mDirection = 0;
    f32 x2 = tanF(al::getSceneCameraFovyDegree() * 0.017453292f);
    f32 targetAngle = x2 * (f32)mDirection * param->mAngleMax;
    if (targetAngle != 0.0f || mAngle != 0.0f) {
        mAngle = targetAngle * 0.2f + mAngle * 0.8f;
        lookDir.setSub(lookAtCamera->mAt, lookAtCamera->mPos);
        f32 x11 = lookDir.x;
        f32 y = lookDir.y;
        f32 z = lookDir.z;
        newLookDir.x = x11;
        newLookDir.y = y;
        newLookDir.z = z;
        lookDirN.x = x11;
        lookDirN.y = y;
        lookDirN.z = z;
        al::normalizeOrDirZ(&lookDirN);
        sead::Vector3f* vector3f = (sead::Vector3f*)al::isParallelDirection(lookDirN, sead::Vector3f::ey, 0.01f);
        if (!vector3f) {
            al::rotateVectorDegree(&newLookDir, sead::Vector3f::ey, mAngle);
            newAt.setAdd(newLookDir, lookAtCamera->mPos);
            lookAtCamera->mAt = newAt;
            vector3f = &lookAtCamera->mUp;
            lookAtCamera->mUp.x = sead::Vector3f::ey.x;
            lookAtCamera->mUp.y = flt((s32)data_004305D8);
            lookAtCamera->mUp.z = data_004305DC;
            vector3f->normalize();
        }
    }
}

void al::CameraRotator::validate()
{
    mIsEnable = true;
}
