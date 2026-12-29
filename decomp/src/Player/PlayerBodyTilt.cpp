#include "Player/PlayerBodyTiltParts.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerBodyTilt.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerWaterFlow.hpp"
#include "Types.hpp"

void PlayerBodyTilt::updateTilt()
{
    sead::Matrix34f rotateMtx;
    sead::Quatf quatf;
    sead::Vector3f swimVelocity;
    sead::Matrix34f tiltMtx;
    sead::Matrix34f offsetMtx;
    sead::Vector3f axis;
    sead::Matrix34f matrix;
    sead::Vector3f vector;
    PlayerConst* playerConst = rp::getPlayerConst();
    sead::Vector3f* vector3f = &mProperty->mVelocity;
    PlayerWaterFlow* waterFlow = mWaterFlow;
    vector.setSub(*vector3f, waterFlow->getWaterFlow());
    swimVelocity = vector;
    al::parallelizeVec(&swimVelocity, mProperty->mFrontVec, swimVelocity);
    f32 x9 = swimVelocity.x;
    f32 y = swimVelocity.y;
    f32 z = swimVelocity.z;
    f32 speedRate = __builtin_sqrtf(x9 * x9 + y * y + z * z) / playerConst->getSwimFloatSpeedMax();
    bool isUpright = mIsUpright;
    if (speedRate > 1.0f) speedRate = 1.0f;
    if (isUpright) speedRate = 0.0f;
    f32 lerpRate = playerConst->getBodyTiltLerpRate();
    f32 x11 = (1.0f - lerpRate) * mAngle;
    f32 x12 = playerConst->getBodyTiltAngleMax() * speedRate;
    mAngle = x11 + x12 * playerConst->getBodyTiltLerpRate();
    if (mIsReset) mAngle = 0.0f;
    makeIdentity(&offsetMtx);
    f32 x13 = -playerConst->getBodyHeight();
    f32 offsetY = x13 * rp::getPlayerFigureScale(&mFigureStatus->mFigure);
    offsetMtx.m[0][3] = 0.0f;
    offsetMtx.m[1][3] = offsetY;
    offsetMtx.m[2][3] = 0.0f;
    makeIdentity(&matrix);
    axis.x = 1.0f;
    axis.y = 0.0f;
    axis.z = 0.0f;
    makeQuat(&quatf, &axis, mAngle * 0.017453292f);
    makeRotation(&rotateMtx, &quatf);
    invertMatrix(&tiltMtx, &offsetMtx);
    al::multMtx(&tiltMtx, tiltMtx, rotateMtx);
    al::multMtx(&tiltMtx, tiltMtx, offsetMtx);
    copyMatrix(&mProperty->mModelLocalMtx, &tiltMtx);
    mIsReset = false;
    mIsUpright = false;
}

void PlayerBodyTilt::keepUpright()
{
    mIsUpright = true;
}

void PlayerBodyTilt::start()
{
    mIsRequested = true;
}

void PlayerBodyTilt::reset()
{
    mIsReset = true;
}

void PlayerBodyTilt::end()
{
    mIsRequested = false;
}

void PlayerBodyTilt::update()
{
    bool isRequested = mIsRequested;
    if (!mIsActive) {
        if (!isRequested) return;
        mIsActive = true;
    } else if (!isRequested) {
        PlayerProperty* property = mProperty;
        mAngle = 0.0f;
        copyMatrix(&property->mModelLocalMtx, &sIdentityMatrix34);
        mIsActive = false;
        mIsReset = false;
        mIsUpright = false;
        return;
    }
    updateTilt();
}

PlayerBodyTilt::PlayerBodyTilt(PlayerProperty* property, PlayerWaterFlow* waterFlow, PlayerFigureStatus* figureStatus)
{
    mAngle = 0.0f;
    mIsActive = false;
    mIsRequested = false;
    mIsReset = false;
    mIsUpright = false;
    mProperty = property;
    mWaterFlow = waterFlow;
    mFigureStatus = figureStatus;
}

bool PlayerBodyTilt::isTilted()
{
    return mAngle != 0.0f ? 1 : 0;
}
