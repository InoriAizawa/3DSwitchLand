#include "Library/Nerve/al__PropellerCameraNrvFlyStart.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/PropellerCamera.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__PropellerCameraNrvFly.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::PropellerCameraNrvFlyStart::execute(al::NerveKeeper* a1)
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
    al::PropellerCamera* host = (al::PropellerCamera*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        sead::LookAtCamera* currentCamera = host->mLookAtCamera;
        sead::LookAtCamera* startCamera = host->mStartLookAtCamera;
        copyMatrix(&startCamera->mMatrix, &currentCamera->mMatrix);
        startCamera->mPos = currentCamera->mPos;
        startCamera->mAt = currentCamera->mAt;
        startCamera->mUp = currentCamera->mUp;
    }
    sead::LookAtCamera* lookAtCamera2 = host->mLookAtCamera;
    f32 x9 = lookAtCamera2->mPos.x;
    f32 y = lookAtCamera2->mPos.y;
    targetPos.z = lookAtCamera2->mPos.z;
    targetPos.x = x9;
    targetPos.y = y;
    sead::LookAtCamera* lookAtCamera3 = host->mLookAtCamera;
    f32 x10 = lookAtCamera3->mAt.x;
    f32 y2 = lookAtCamera3->mAt.y;
    targetAt.z = lookAtCamera3->mAt.z;
    targetAt.x = x10;
    targetAt.y = y2;
    host->calcLookAt(&targetPos, &targetAt, 65.0f);
    f32 rate = al::calcNerveJumpRate((al::IUseNerve*)host, 0xF);
    sead::LookAtCamera* lookAtCamera4 = host->mLookAtCamera;
    f32 startRate = 1.0f - rate;
    vector.setMul(host->mStartLookAtCamera->mPos, startRate);
    vector4 = vector;
    vector5.setMul(targetPos, rate);
    vector3 = vector5;
    newPos.setAdd(vector4, vector3);
    lookAtCamera4->mPos = newPos;
    sead::LookAtCamera* lookAtCamera5 = host->mLookAtCamera;
    vector8.setMul(host->mStartLookAtCamera->mAt, startRate);
    vector7 = vector8;
    vector2.setMul(targetAt, rate);
    vector6 = vector2;
    newAt.setAdd(vector7, vector6);
    lookAtCamera5->mAt = newAt;
    if (al::isStep((al::IUseNerve*)host, 0xF)) al::setNerve((al::LiveActor*)host, &sPropellerCameraNrvFly);
}
