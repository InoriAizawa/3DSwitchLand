#include "Boss/KoopaMovePointSearch.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PlayerBoomerangNrvSpin.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerBoomerang.hpp"
#include "Player/PlayerBoomerangParam.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void PlayerBoomerang::startThrow(const sead::Vector3f& trans, const sead::Quatf& quat, const sead::Vector3f& velocity)
{
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f pushedTrans;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f trans2;
    sead::Vector3f moveDir;
    sead::Vector3f arrowStart;
    sead::Vector3f arrow;
    sead::Vector3f hitPos;
    sead::Vector3f vector;
    f32 y;
    sead::Vector3f* playerPos = &rp::getPlayerTrans();
    f32 x = playerPos->y + *mParam->mThrowHeight;
    al::getTransPtr(this)->y = x;
    al::updatePoseQuat(this, quat);
    al::setVelocity(this, velocity);
    mMoveDir = velocity;
    if (al::isNearZero(mMoveDir, 0.001f)) al::calcFrontDir(&mMoveDir, mHost);
    al::normalize(&mMoveDir);
    f32 x22 = velocity.x;
    y = velocity.y;
    f32 z = velocity.z;
    f32 speed = __builtin_sqrtf(x22 * x22 + y * y + z * z);
    mThrowSpeed = speed;
    mSpinStep = toInt(*mParam->mReach / speed);
    al::onCollide(this);
    sead::Vector3f* vector3f2 = &al::getTrans(this);
    f32 x28 = vector3f2->x;
    f32 y2 = vector3f2->y;
    trans2.z = vector3f2->z;
    trans2.x = x28;
    trans2.y = y2;
    moveDir = mMoveDir;
    al::Triangle triangle;
    vector2.setMul(moveDir, 80.0f);
    arrow = vector2;
    vector5.setMul(moveDir, 80.0f);
    vector3 = vector5;
    vector6.setSub(trans2, vector3);
    arrowStart = vector6;
    if (al::getFirstPolyOnArrow(&hitPos, &triangle, arrowStart, arrow, NULL, NULL)) {
        sead::Vector3f* hitNormal = &triangle.getNormal(0);
        vector.setMul(*hitNormal, al::getSensorRadius(this, "Body"));
        vector7 = vector;
        vector4.setAdd(hitPos, vector7);
        pushedTrans = vector4;
        al::setTrans(this, pushedTrans);
    }
    al::tryStartAction(this, "Spin");
    al::setNerve(this, &sPlayerBoomerangNrvSpin);
}
