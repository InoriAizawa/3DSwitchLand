#include "Library/Camera/CameraPoseCalc.hpp"

#include "Item/ItemAppearPopUp.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void al::calcCameraUp(sead::Vector3f* outUp, const sead::Vector3f& position, const sead::Vector3f& lookAt)
{
    sead::Matrix34f cameraMtx;
    sead::Vector3f upDir;
    sead::Vector3f lookDir;
    sead::Matrix34f matrix;
    sead::Vector3f vector;
    vector.setSub(lookAt, position);
    lookDir = vector;
    al::normalizeOrDirZ(&lookDir);
    nn::math::MTX34Copy(&matrix, &sIdentityMatrix34);
    if (!al::isParallelDirection(lookDir, sead::Vector3f::ey, 0.01f)) {
        al::makeMtxFrontUp(&cameraMtx, lookDir, sead::Vector3f::ey);
    } else {
        f32 x20 = -sead::Vector3f::ez.y;
        f32 x21 = -sead::Vector3f::ez.z;
        upDir.x = -sead::Vector3f::ez.x;
        upDir.y = x20;
        upDir.z = x21;
        al::makeMtxFrontUp(&cameraMtx, lookDir, upDir);
    }
    outUp->x = cameraMtx.m[0][1];
    outUp->y = cameraMtx.m[1][1];
    outUp->z = cameraMtx.m[2][1];
}

bool al::isCameraStarted()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CameraDirector);
    return field<s8>(iSceneObj, 0x40);
}

void al::calcCameraPos(sead::Vector3f* outPos, const sead::Vector3f& lookAt, f32 distance, f32 angleV, f32 angleH)
{
    s32 work[52];
    field<f32>(work, 0x60) = -1.0f;
    field<f32>(work, 0x64) = 0.0f;
    field<f32>(work, 0x68) = 0.0f;
    makeQuat((sead::Quatf*)((s32)work + 0xC0), (sead::Vector3f*)((s32)work + 0x60), angleV * 0.017453292f);
    makeRotation((sead::Matrix34f*)work, (sead::Quatf*)((s32)work + 0xC0));
    field<f32>(work, 0x60) = 0.0f;
    field<f32>(work, 0x64) = 1.0f;
    field<f32>(work, 0x68) = 0.0f;
    makeQuat((sead::Quatf*)((s32)work + 0xC0), (sead::Vector3f*)((s32)work + 0x60), angleH * 0.017453292f);
    makeRotation((sead::Matrix34f*)((s32)work + 0x30), (sead::Quatf*)((s32)work + 0xC0));
    al::multMtx((sead::Matrix34f*)((s32)work + 0x70), *(sead::Matrix34f*)((s32)work + 0x30), *(sead::Matrix34f*)work);
    field<f32>(work, 0xAC) = 0.0f;
    field<f32>(work, 0xB0) = 0.0f;
    field<f32>(work, 0xB4) = 1.0f;
    transformVector((sead::Vector3f*)((s32)work + 0xAC), (sead::Matrix34f*)((s32)work + 0x70), (sead::Vector3f*)((s32)work + 0xAC));
    ((sead::Vector3f*)((s32)work + 0xBC))->setMul(*(sead::Vector3f*)((s32)work + 0xAC), distance);
    copy<3>((void*)((s32)work + 0xA0), (void*)((s32)work + 0xBC));
    ((sead::Vector3f*)((s32)work + 0xBC))->setAdd(lookAt, *(sead::Vector3f*)((s32)work + 0xA0));
    copy<3>(outPos, (void*)((s32)work + 0xBC));
}

f32 al::RailKeeper::calcNearestCoord(const sead::Vector3f& position)
{
    return mRail->calcNearestCoord(position, 20.0f);
}
