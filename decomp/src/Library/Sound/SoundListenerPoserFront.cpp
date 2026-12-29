#include "Library/Sound/SoundListenerPoserFront.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Sound/SoundListenerPoser.hpp"
#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool al::makeViewMtx(sead::Matrix34f* mtx, const sead::Vector3f& position, const sead::Vector3f& target, const sead::Vector3f& up)
{
    sead::Vector3f backDir;
    sead::Vector3f upDir;
    sead::Vector3f sideDir;
    s32 isValid;
    backDir = position;
    backDir.setSub(backDir, target);
    if (al::isNearZero(backDir, 0.001f)) {
        isValid = 0;
    } else {
        al::normalize(&backDir);
        crossProduct(&sideDir, (sead::Vector3f*)&up, &backDir);
        al::normalize(&sideDir);
        crossProduct(&upDir, &backDir, &sideDir);
        al::normalize(&upDir);
        f32 x29 = position.x;
        f32 x30 = sideDir.x;
        f32 y = position.y;
        f32 z = position.z;
        f32 x31 = -(x30 * x29 + sideDir.y * y + sideDir.z * z);
        f32 x32 = -(upDir.z * z + (upDir.x * x29 + upDir.y * y));
        f32 x33 = backDir.x;
        f32 y2 = backDir.y;
        f32 z2 = backDir.z;
        mtx->m[0][0] = x30;
        mtx->m[0][1] = sideDir.y;
        mtx->m[0][2] = sideDir.z;
        mtx->m[0][3] = x31;
        mtx->m[1][0] = upDir.x;
        mtx->m[1][1] = upDir.y;
        mtx->m[1][2] = upDir.z;
        mtx->m[1][3] = x32;
        mtx->m[2][0] = backDir.x;
        isValid = 1;
        mtx->m[2][1] = backDir.y;
        mtx->m[2][2] = backDir.z;
        mtx->m[2][3] = -(x33 * x29 + y2 * y + z2 * z);
    }
    return isValid;
}

void al::SoundListenerPoserFront::calcPose(sead::Matrix34f* matrix, sead::Vector3f* center, al::SoundListenerTarget* target)
{
    s32 b60[16];
    f32 z;
    target->getCameraFrontDir((sead::Vector3f*)b60);
    target->getCameraUpDir((sead::Vector3f*)((s32)b60 + 0x24));
    sead::Vector3f* targetPos_ = &target->getTargetPos();
    ((sead::Vector3f*)((s32)b60 + 0x30))->setSub(*targetPos_, target->getCameraPos());
    f32 targetDistance = field<f32>(b60, 0x30) * field<f32>(b60, 0x0) + field<f32>(b60, 0x34) * field<f32>(b60, 0x4) + field<f32>(b60, 0x38) * field<f32>(b60, 0x8);
    if (al::isNearZero(targetDistance, 0.001f)) {
        copyMatrix(matrix, target->getCameraViewMtx());
        sead::Vector3f* cameraPos22 = &target->getCameraPos();
        center->x = cameraPos22->x;
        center->y = cameraPos22->y;
        center->z = cameraPos22->z;
        return;
    }
    copy<3>((void*)((s32)b60 + 0xC), b60);
    ((sead::Vector3f*)((s32)b60 + 0xC))->setMul(*(sead::Vector3f*)((s32)b60 + 0xC), targetDistance);
    ((sead::Vector3f*)((s32)b60 + 0xC))->setAdd(*(sead::Vector3f*)((s32)b60 + 0xC), target->getCameraPos());
    copy<3>((void*)((s32)b60 + 0x18), b60);
    f32 listenerDistance = mDistanceRate * targetDistance;
    ((sead::Vector3f*)((s32)b60 + 0x18))->setMul(*(sead::Vector3f*)((s32)b60 + 0x18), listenerDistance);
    ((sead::Vector3f*)((s32)b60 + 0x18))->setAdd(*(sead::Vector3f*)((s32)b60 + 0x18), target->getCameraPos());
    if (!al::makeViewMtx(matrix, *(sead::Vector3f*)((s32)b60 + 0x18), *(sead::Vector3f*)((s32)b60 + 0xC), *(sead::Vector3f*)((s32)b60 + 0x24))) {
        copyMatrix(matrix, target->getCameraViewMtx());
        sead::Vector3f* cameraPos16 = &target->getCameraPos();
        center->x = cameraPos16->x;
        center->y = cameraPos16->y;
        z = cameraPos16->z;
    } else {
        center->x = field<f32>(b60, 0x18);
        center->y = field<f32>(b60, 0x1C);
        z = field<f32>(b60, 0x20);
    }
    center->z = z;
}

al::SoundListenerPoserFront::SoundListenerPoserFront(const sead::SafeString& name)
    : al::SoundListenerPoser(name)
{
    mDistanceRate = 0.5f;
}

void al::SoundListenerTarget::getCameraUpDir(sead::Vector3f* upDir)
{
    f32* p = &getCameraViewMtx()->m[1][0];
    f32 p2 = p[1];
    f32 p3 = p[2];
    upDir->x = *p;
    upDir->y = p2;
    upDir->z = p3;
}

void al::SoundListenerTarget::getCameraFrontDir(sead::Vector3f* frontDir)
{
    f32* p = &getCameraViewMtx()->m[2][0];
    f32 x = -p[2];
    f32 x2 = -p[1];
    frontDir->x = -(*p);
    frontDir->y = x2;
    frontDir->z = x;
}
