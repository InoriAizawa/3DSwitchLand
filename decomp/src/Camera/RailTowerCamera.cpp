#include "Camera/RailTowerCamera.hpp"

#include "Enemy/KuriboTail.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/CameraRailInit.hpp"
#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void RailTowerCamera::v7()
{
    f32 speed = mSpeed;
    if (speed == 0.0f) return;
    mRailKeeper->mRailRider->mSpeed = speed;
    mRailKeeper->mRailRider->move();
}

void RailTowerCamera::v3()
{
    if (mRailKeeper->mRailRider->isReachedEdge()) return;
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    f32 nearestCoord = mRailKeeper->calcNearestCoord(*playerTrans);
    mRailKeeper->mRailRider->setCoord(nearestCoord);
}

void RailTowerCamera::calc()
{
    sead::Matrix34f frontMtx;
    sead::Vector3f frontDir;
    sead::Vector3f posOffset;
    sead::Vector3f newPosition;
    al::RailRider* railRider = mRailKeeper->mRailRider;
    f32 x = railRider->mPosition.x;
    f32 y = railRider->mPosition.y;
    mLookAt.z = railRider->mPosition.z;
    mLookAt.x = x;
    mLookAt.y = y;
    newPosition.setSub(mLookAt, rp::getPlayerTrans());
    frontDir = newPosition;
    al::verticalizeVec(&frontDir, sead::Vector3f::ey, frontDir);
    al::normalizeOrDirZ(&frontDir);
    posOffset = mPosOffset;
    nn::math::MTX34Copy(&frontMtx, &sIdentityMatrix34);
    al::makeMtxFrontUp(&frontMtx, frontDir, sead::Vector3f::ey);
    transformVector(&posOffset, &frontMtx, &posOffset);
    newPosition.setAdd(mLookAt, posOffset);
    mPosition = newPosition;
    f32 x30 = sead::Vector3f::ey.x;
    f32 s_001EBDCC = flt((s32)data_004305D8);
    mUp.z = data_004305DC;
    mUp.x = x30;
    mUp.y = s_001EBDCC;
}

void RailTowerCamera::loadRail(const al::ByamlIter& rails)
{
    al::initCameraRail(&mRailKeeper, &mSpeed, NULL, rails, mRailId);
}

void RailTowerCamera::load(al::ByamlIter* iter)
{
    al::Camera::load(iter);
    iter->tryGetIntByKey(&mRailId, "RailId");
    al::tryGetByamlV3f(&mPosOffset, *iter, "PosOffset");
}

RailTowerCamera::RailTowerCamera(const char* name)
    : al::Camera(name)
{
    mRailKeeper = NULL;
    mRailId = -1;
    mPosOffset.x = 0.0f;
    mPosOffset.y = 500.0f;
    mPosOffset.z = -1000.0f;
    mSpeed = 1.0f;
}
