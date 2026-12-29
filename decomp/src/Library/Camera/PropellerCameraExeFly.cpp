#include "Library/Camera/PropellerCameraExeFly.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/PropellerCamera.hpp"
#include "Library/Camera/PropellerCameraExeFallStart.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__PropellerCameraNrvAir.hpp"
#include "Library/Nerve/al__PropellerCameraNrvEnd.hpp"
#include "Library/Nerve/al__PropellerCameraNrvFall.hpp"
#include "Library/Nerve/al__PropellerCameraNrvFallStart.hpp"
#include "Library/Nerve/al__PropellerCameraNrvFly.hpp"
#include "Library/Nerve/al__PropellerCameraNrvFlyStart.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void al::PropellerCamera::exeFly()
{
    sead::Vector3f pos;
    sead::Vector3f at;
    sead::LookAtCamera* lookAtCamera = mLookAtCamera;
    f32 x = lookAtCamera->mPos.x;
    f32 y = lookAtCamera->mPos.y;
    pos.z = lookAtCamera->mPos.z;
    pos.x = x;
    pos.y = y;
    sead::LookAtCamera* lookAtCamera2 = mLookAtCamera;
    f32 x2 = lookAtCamera2->mAt.x;
    f32 y2 = lookAtCamera2->mAt.y;
    at.z = lookAtCamera2->mAt.z;
    at.x = x2;
    at.y = y2;
    calcLookAt(&pos, &at, 65.0f);
    sead::LookAtCamera* lookAtCamera3 = mLookAtCamera;
    lookAtCamera3->mPos = pos;
    sead::LookAtCamera* lookAtCamera4 = mLookAtCamera;
    lookAtCamera4->mAt = at;
    sead::Vector3f* playerVelocity = rp::getPlayerVelocity();
    if (playerVelocity->y < 0.0f && al::isInAreaObj("EnablePropellerFallCameraArea", rp::getPlayerPos())) {
        sead::LookAtCamera* lookAtCamera5 = mLookAtCamera;
        sead::LookAtCamera* startLookAtCamera = mStartLookAtCamera;
        copyMatrix(&startLookAtCamera->mMatrix, &lookAtCamera5->mMatrix);
        startLookAtCamera->mPos = lookAtCamera5->mPos;
        startLookAtCamera->mAt = lookAtCamera5->mAt;
        startLookAtCamera->mUp = lookAtCamera5->mUp;
        al::setNerve((al::LiveActor*)this, &sPropellerCameraNrvFallStart);
    }
}

void al::PropellerCamera::update(sead::LookAtCamera* lookAtCamera, bool* isEnable)
{
    bool v7;
    mLookAtCamera = lookAtCamera;
    mIsEnable = isEnable;
    updateNerve();
    if (!al::isNerve((al::LiveActor*)this, &sPropellerCameraNrvAir) && !al::isNerve((al::LiveActor*)this, &sPropellerCameraNrvFlyStart) && !al::isNerve((al::LiveActor*)this, &sPropellerCameraNrvFly) && !al::isNerve((al::LiveActor*)this, &sPropellerCameraNrvFallStart)) {
        v7 = al::isNerve((al::LiveActor*)this, &sPropellerCameraNrvFall);
        if (!v7) return;
    }
    if (!al::isInAreaObj("InvalidatePropellerCameraArea", rp::getPlayerTrans()) && *mIsEnable && rp::isPlayerWearPropeller()) {
        v7 = rp::isPlayerOnGround();
        if (!v7) return;
    }
    sead::LookAtCamera* lookAtCamera2 = mLookAtCamera;
    sead::LookAtCamera* startLookAtCamera = mStartLookAtCamera;
    copyMatrix(&startLookAtCamera->mMatrix, &lookAtCamera2->mMatrix);
    startLookAtCamera->mPos = lookAtCamera2->mPos;
    startLookAtCamera->mAt = lookAtCamera2->mAt;
    startLookAtCamera->mUp = lookAtCamera2->mUp;
    al::setNerve((al::LiveActor*)this, &sPropellerCameraNrvEnd);
    v7 = true;
}
