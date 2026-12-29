#include "Player/PlayerPuppet.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Player/PuppetFunction.hpp"
#include "Types.hpp"

void PlayerPuppet::end()
{
    mPlayer->endPuppet();
    mIsActive = false;
}

void rp::setPuppetTrans(PlayerPuppet* puppet, const sead::Vector3f& trans)
{
    puppet->setTrans(trans);
}

void PlayerPuppet::setTrans(const sead::Vector3f& trans)
{
    PlayerProperty* property = mPlayer->getProperty();
    property->mPosition.x = trans.x;
    property->mPosition.y = trans.y;
    property->mPosition.z = trans.z;
}

void rp::setPuppetRotate(PlayerPuppet* puppet, const sead::Vector3f& rotate)
{
    puppet->setRotate(rotate);
}

void PlayerPuppet::setRotate(const sead::Vector3f& rotate)
{
    sead::Vector3f radian;
    sead::Matrix34f rotateMtx;
    sead::Vector3f upVec;
    sead::Vector3f frontVec;
    f32 radianZ = rotate.z * 0.017453292f;
    f32 radianY = rotate.y * 0.017453292f;
    radian.x = rotate.x * 0.017453292f;
    radian.y = radianY;
    radian.z = radianZ;
    al::makeMtxRotateRadian(&rotateMtx, radian);
    upVec.x = rotateMtx.m[0][1];
    upVec.y = rotateMtx.m[1][1];
    upVec.z = rotateMtx.m[2][1];
    frontVec.x = rotateMtx.m[0][2];
    frontVec.y = rotateMtx.m[1][2];
    frontVec.z = rotateMtx.m[2][2];
    mPlayer->getProperty()->setFrontVec(frontVec);
    mPlayer->getProperty()->setUpVec(upVec);
}
