#include "Library/Collision/VelocityRebound.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/PunpunStateShellAttackParam.hpp"
#include "Item/Collider.hpp"
#include "Library/Collision/CollidedFixVector.hpp"
#include "Library/Collision/CollisionPolygon.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Movement/ReboundVelocity.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Rail/RailPointArg7.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Player/PlayerWallTouchInfo.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

void al::setColliderOffsetY(al::LiveActor* actor, f32 offsetY)
{
    actor->mCollider->mOffsetY = offsetY;
}

void PunpunStateShellAttack::updateSpin()
{
    sead::Matrix34f spinMtx;
    sead::Matrix34f baseMtx;
    sead::Matrix34f identityMtx;
    sead::Vector3f axis;
    sead::Quatf spinQuat;
    Punpun* punpun = mPunpun;
    nn::math::MTX34Copy(&baseMtx, punpun->getBaseMtx());
    sead::Vector3f* trans = &al::getTrans(mPunpun);
    baseMtx.m[0][3] = trans->x;
    baseMtx.m[1][3] = trans->y;
    baseMtx.m[2][3] = trans->z;
    nn::math::MTX34Copy(&identityMtx, &sIdentityMatrix34);
    axis = *&sead::Vector3f::ey;
    makeQuat(&spinQuat, &axis, *mParam->mSpinSpeed * 0.017453292f);
    makeRotation(&spinMtx, &spinQuat);
    al::multMtx(&baseMtx, baseMtx, spinMtx);
    al::updatePoseMtx(mPunpun, &baseMtx);
}

bool al::reboundVelocityFromCollision(al::LiveActor* actor, f32 floorRate, f32 wallRate, f32 ceilingRate, f32 minSpeed)
{
    sead::Vector3f normal;
    bool isCollided = al::isCollided(actor);
    if (isCollided) {
        sead::Vector3f* fixVector = &al::getCollidedFixVector(actor);
        f32 x3 = fixVector->x;
        f32 y = fixVector->y;
        normal.z = fixVector->z;
        normal.x = x3;
        normal.y = y;
        if (!al::isNearZero(normal, 0.001f)) {
            al::normalize(&normal);
            f32 reboundRate = 0.0f;
            sead::Vector3f* gravity = &al::getGravity(actor);
            if (al::isFloorPolygon(normal, *gravity)) {
                reboundRate = floorRate;
            } else if (al::isWallPolygon(normal, *gravity)) {
                reboundRate = wallRate;
            } else if (al::isCeilingPolygon(normal, *gravity)) {
                reboundRate = ceilingRate;
            }
            al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
            s32 velocity = vcall<s32>(poseKeeper, 0x8);
            f32 normalSpeed = normal.x * field<f32>(velocity, 0x0) + normal.y * field<f32>(velocity, 0x4) + normal.z * field<f32>(velocity, 0x8);
            if (normalSpeed < -minSpeed) {
                al::ActorPoseKeeperBase* poseKeeper3 = actor->mPoseKeeper;
                sead::Vector3f* velocityPtr = (sead::Vector3f*)vcall<s32>(poseKeeper3, 0x20);
                velocityPtr->setMulAdd(-(normalSpeed * (reboundRate + 1.0f)), normal, *velocityPtr);
                isCollided = true;
                return isCollided;
            }
            if (normalSpeed < 0.0f) {
                al::ActorPoseKeeperBase* poseKeeper2 = actor->mPoseKeeper;
                sead::Vector3f* velocityToFix = (sead::Vector3f*)vcall<s32>(poseKeeper2, 0x20);
                velocityToFix->setMulAdd(-normalSpeed, normal, *velocityToFix);
                return false;
            }
        }
        return false;
    }
    return isCollided;
}

void al::setVisAnimFrameRate(al::LiveActor* actor, f32 frameRate)
{
    actor->mModelKeeper->mModelCtr->mVisAnim->setFrameRate(frameRate);
}

void al::setVisAnimFrame(al::LiveActor* actor, f32 frame)
{
    actor->mModelKeeper->mModelCtr->mVisAnim->setFrame(frame);
}

void PlayerWallTouchInfo::set(PlayerProperty* property, const sead::Vector3f& wallNormal)
{
    bool isTouched = mIsTouched;
    mIsTouch = true;
    if (!isTouched) {
        mFirstPosition = property->mPosition;
        mFirstWallNormal.x = wallNormal.x;
        mFirstWallNormal.y = wallNormal.y;
        mFirstWallNormal.z = wallNormal.z;
        mIsTouched = true;
    }
    mPosition = property->mPosition;
    mWallNormal.x = wallNormal.x;
    mWallNormal.y = wallNormal.y;
    mWallNormal.z = wallNormal.z;
}
