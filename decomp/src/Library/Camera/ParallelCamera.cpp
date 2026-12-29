#include "Library/Camera/ParallelCamera.hpp"

#include "Boss/KoopaStateDemoBattleStart.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/CameraVelocityOffsetter.hpp"
#include "Library/Camera/CameraVerticalAbsorber.hpp"
#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerBodyTilt.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/GetPlayerActor.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::ParallelCamera::calc()
{
    sead::Vector3f lookAt;
    sead::Vector3f cameraPos;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f sideOffsetVec;
    sead::Vector3f limitMin;
    sead::Vector3f limitMax;
    sead::Vector3f sideDir;
    sead::Vector3f targetTrans;
    sead::Vector3f targetOffset;
    sead::Vector3f vector;
    f32 sideX = cosF(mSideDegree * 0.017453292f);
    f32 sideZ = sinF(mSideDegree * 0.017453292f);
    sideDir.x = sideX;
    sideDir.y = 0.0f;
    sideDir.z = sideZ;
    sideOffsetVec.setMul(sideDir, mSideOffset);
    vector2 = sideOffsetVec;
    sideOffsetVec.setMul(sead::Vector3f::ey, mUpOffset);
    vector3 = sideOffsetVec;
    sideOffsetVec.setAdd(vector2, vector3);
    targetOffset = sideOffsetVec;
    targetTrans = *&sead::Vector3f::zero;
    rp::calcCameraTargetTrans(&targetTrans);
    sideOffsetVec.setAdd(targetTrans, targetOffset);
    lookAt = sideOffsetVec;
    cameraPos = *&sead::Vector3f::zero;
    al::calcCameraPos(&cameraPos, lookAt, mDistance, mAngleV, mAngleH);
    mVelocityOffsetter->update(&cameraPos, &lookAt, sideDir);
    mVerticalAbsorber->update(&lookAt, &cameraPos);
    mPosition = cameraPos;
    sideOffsetVec.setAdd(mLimitBoxMax, unk8);
    limitMax = sideOffsetVec;
    sideOffsetVec.setAdd(mLimitBoxMin, unk8);
    limitMin = sideOffsetVec;
    al::clampVec3f(&mPosition, limitMin, limitMax);
    if (mIsLimitAngleFix) {
        vector.setAdd(mPosition, lookAt);
        sideOffsetVec = vector;
        vector.setSub(sideOffsetVec, cameraPos);
        lookAt = vector;
    }
    mLookAt = lookAt;
    al::calcCameraUp(&mUp, mPosition, mLookAt);
}

void al::ParallelCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    iter->tryGetFloatByKey(&mDistance, "Distance");
    iter->tryGetFloatByKey(&mAngleV, "AngleV");
    iter->tryGetFloatByKey(&mAngleH, "AngleH");
    iter->tryGetFloatByKey(&mUpOffset, "UpOffset");
    iter->tryGetFloatByKey(&mSideOffset, "SideOffset");
    iter->tryGetFloatByKey(&mSideDegree, "SideDegree");
    al::tryGetByamlV3f(&mLimitBoxMin, *iter, "LimitBoxMin");
    al::tryGetByamlV3f(&mLimitBoxMax, *iter, "LimitBoxMax");
    iter->tryGetBoolByKey(&mIsLimitAngleFix, "IsLimitAngleFix");
    mVelocityOffsetter->load(*iter);
    mVerticalAbsorber->load(*iter);
}

al::ParallelCamera::ParallelCamera(const char* name)
    : al::Camera(name)
{
    mVelocityOffsetter = NULL;
    mVerticalAbsorber = NULL;
    mAngleH = 0.0f;
    mUpOffset = 150.0f;
    mSideOffset = 0.0f;
    mSideDegree = 0.0f;
    mLimitBoxMin.x = -3.40282347e38f;
    mLimitBoxMin.y = -3.40282347e38f;
    mDistance = 650.0f;
    mAngleV = 30.0f;
    mLimitBoxMin.z = -3.40282347e38f;
    mLimitBoxMax.x = 3.40282347e38f;
    mLimitBoxMax.y = 3.40282347e38f;
    mLimitBoxMax.z = 3.40282347e38f;
    mIsLimitAngleFix = true;
    mVelocityOffsetter = new al::CameraVelocityOffsetter();
    mVerticalAbsorber = new al::CameraVerticalAbsorber();
    func_0025BD20();
}

void al::ParallelCamera::v3()
{
    al::CameraVelocityOffsetter* velocityOffsetter = mVelocityOffsetter;
    velocityOffsetter->mOffset = 0.0f;
    velocityOffsetter->mOffsetAxisTwo.x = 0.0f;
    velocityOffsetter->mOffsetAxisTwo.y = 0.0f;
}

void al::CameraVelocityOffsetter::update(sead::Vector3f* position, sead::Vector3f* lookAt, const sead::Vector3f& sideDir)
{
    s32 offsetVec[5];
    sead::Vector3f velocityH;
    sead::Vector3f offset;
    if (mIsAxisTwo) {
        updateAxisTwo(position, lookAt, sideDir);
        return;
    }
    if (!(mMaxOffset <= 0.0f)) {
        velocityH = *&sead::Vector3f::zero;
        sead::Vector3f* vector3f = rp::getPlayerVelocity();
        al::verticalizeVec(&velocityH, *rp::getPlayerUp(), *vector3f);
        f32 x5 = velocityH.x;
        f32 y = velocityH.y;
        f32 z = velocityH.z;
        if (__builtin_sqrtf(x5 * x5 + y * y + z * z) > 5.0f) al::updateCameraVelocityOffset(&mOffset, sideDir, mMaxOffset);
        ((sead::Vector3f*)offsetVec)->setMul(sideDir, mOffset);
        copy<3>(&offset, offsetVec);
        position->setAdd(*position, offset);
        lookAt->setAdd(*lookAt, offset);
    }
}

void al::CameraVelocityOffsetter::load(const al::ByamlIter& iter)
{
    al::ByamlIter offsetterIter;
    ((al::ByamlIter&)iter).tryGetIterByKey(&offsetterIter, "VelocityOffsetter");
    offsetterIter.tryGetFloatByKey(&mMaxOffset, "MaxOffset");
    al::tryGetByamlV2f(&mMaxOffsetAxisTwo, offsetterIter, "MaxOffsetAxisTwo");
    mIsAxisTwo = (mMaxOffsetAxisTwo.x != 0.0f || mMaxOffsetAxisTwo.y != 0.0f ? 0 : 1) ^ 1;
}

al::CameraVelocityOffsetter::CameraVelocityOffsetter()
{
    mMaxOffset = 0.0f;
    mOffset = 0.0f;
    mMaxOffsetAxisTwo = *&sead::Vector2f::zero;
    mOffsetAxisTwo = *&sead::Vector2f::zero;
    mIsAxisTwo = false;
}

void rp::calcCameraTargetTrans(sead::Vector3f* trans)
{
    *trans = rp::getPlayerPos();
    if (!((PlayerActor*)getPlayerActor())->mParts->mBodyTilt->isTilted()) return;

    sead::Matrix34f playerMtx;
    al::calcActorMtx(&playerMtx, getPlayerActor());
    sead::Vector3f center;
    center.x = playerMtx.m[0][1];
    center.y = playerMtx.m[1][1];
    center.z = playerMtx.m[2][1];
    f32 height = rp::getPlayerConst()->getBodyHeight();
    height *= rp::getPlayerFigureScale(&((PlayerActor*)getPlayerActor())->mParts->mFigureStatus->mFigure);
    center.setMul(center, height);
    sead::Vector3f standCenter;
    standCenter.setMul(sead::Vector3f::ey, height);
    center.setSub(center, standCenter);
    trans->setAdd(*trans, center);
}

void al::CameraVelocityOffsetter::updateAxisTwo(sead::Vector3f* position, sead::Vector3f* lookAt, const sead::Vector3f& sideDir)
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    if (mMaxOffsetAxisTwo.x <= 0.0f && mMaxOffsetAxisTwo.y <= 0.0f) return;
    vector5 = sideDir;
    al::rotateVectorDegreeY(&vector5, -90.0f);
    f32 x5 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    vector.z = sead::Vector3f::zero.z;
    vector.x = x5;
    vector.y = y;
    sead::Vector3f* vector3f = rp::getPlayerVelocity();
    al::verticalizeVec(&vector, *rp::getPlayerUp(), *vector3f);
    f32 x10 = vector.x;
    f32 y2 = vector.y;
    z = vector.z;
    if (__builtin_sqrtf(x10 * x10 + y2 * y2 + z * z) > 5.0f) {
        al::updateCameraVelocityOffset(&mOffsetAxisTwo.x, sideDir, mMaxOffsetAxisTwo.x);
        al::updateCameraVelocityOffset(&mOffsetAxisTwo.y, vector5, mMaxOffsetAxisTwo.y);
    }
    vector6.setMul(sideDir, mOffsetAxisTwo.x);
    vector3 = vector6;
    vector7.setMul(vector5, mOffsetAxisTwo.y);
    vector4 = vector7;
    vector8.setAdd(vector3, vector4);
    vector2 = vector8;
    position->setAdd(*position, vector2);
    lookAt->setAdd(*lookAt, vector2);
}
