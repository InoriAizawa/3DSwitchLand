#include "Library/Camera/PropellerCameraExeFallStart.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/PropellerCamera.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__PropellerCameraNrvFall.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::PropellerCamera::exeFallStart()
{
    sead::Vector3f vector8;
    sead::Vector3f newPos;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f newAt;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f targetPos;
    sead::Vector3f targetAt;
    sead::Vector3f vector;
    sead::LookAtCamera* lookAtCamera = mLookAtCamera;
    f32 x = lookAtCamera->mPos.x;
    f32 y = lookAtCamera->mPos.y;
    targetPos.z = lookAtCamera->mPos.z;
    targetPos.x = x;
    targetPos.y = y;
    sead::LookAtCamera* lookAtCamera2 = mLookAtCamera;
    f32 x2 = lookAtCamera2->mAt.x;
    f32 y2 = lookAtCamera2->mAt.y;
    targetAt.z = lookAtCamera2->mAt.z;
    targetAt.x = x2;
    targetAt.y = y2;
    calcLookAt(&targetPos, &targetAt, 80.0f);
    f32 rate = al::calcNerveJumpRate((al::IUseNerve*)this, 0x78);
    sead::LookAtCamera* lookAtCamera3 = mLookAtCamera;
    f32 startRate = 1.0f - rate;
    vector.setMul(mStartLookAtCamera->mPos, startRate);
    vector3 = vector;
    vector5.setMul(targetPos, rate);
    vector4 = vector5;
    newPos.setAdd(vector3, vector4);
    lookAtCamera3->mPos = newPos;
    sead::LookAtCamera* lookAtCamera4 = mLookAtCamera;
    vector8.setMul(mStartLookAtCamera->mAt, startRate);
    vector6 = vector8;
    vector2.setMul(targetAt, rate);
    vector7 = vector2;
    newAt.setAdd(vector6, vector7);
    lookAtCamera4->mAt = newAt;
    if (al::isStep((al::IUseNerve*)this, 0x78)) al::setNerve((al::LiveActor*)this, &sPropellerCameraNrvFall);
}
