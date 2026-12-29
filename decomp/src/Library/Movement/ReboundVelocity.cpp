#include "Library/Movement/ReboundVelocity.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Collision/CollidedFixVector.hpp"
#include "Library/Collision/VelocityRebound.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

bool al::reboundVelocityFromCollision(al::LiveActor* actor, f32 reboundRate, f32 minSpeed, f32 friction)
{
    s32 vectors[15];
    bool isRebound = al::isCollided(actor);
    if (isRebound) {
        sead::Vector3f* fixVector = &al::getCollidedFixVector(actor);
        s32 fixX = bits(fixVector->x);
        s32 fixY = bits(fixVector->y);
        field<s32>(vectors, 0x24) = bits(fixVector->z);
        field<s32>(vectors, 0x1C) = fixX;
        field<s32>(vectors, 0x20) = fixY;
        if (!al::isNearZero(*(sead::Vector3f*)((s32)vectors + 0x1C), 0.001f)) {
            al::normalize((sead::Vector3f*)((s32)vectors + 0x1C));
            al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
            s32 velocity = vcall<s32>(poseKeeper, 0x8);
            f32 speedToWall = field<f32>(vectors, 0x1C) * field<f32>(velocity, 0x0) + field<f32>(vectors, 0x20) * field<f32>(velocity, 0x4) + field<f32>(vectors, 0x24) * field<f32>(velocity, 0x8);
            if (speedToWall < -minSpeed) {
                al::ActorPoseKeeperBase* poseKeeper3 = actor->mPoseKeeper;
                sead::Vector3f* velocityPtr = (sead::Vector3f*)vcall<s32>(poseKeeper3, 0x20);
                ((sead::Vector3f*)((s32)vectors + 0x2C))->setMul(*(sead::Vector3f*)((s32)vectors + 0x1C), speedToWall);
                copy<3>(vectors, (void*)((s32)vectors + 0x2C));
                velocityPtr->setSub(*velocityPtr, *(sead::Vector3f*)vectors);
                al::ActorPoseKeeperBase* poseKeeper4 = actor->mPoseKeeper;
                sead::Vector3f* velocityPtr2 = (sead::Vector3f*)vcall<s32>(poseKeeper4, 0x20);
                velocityPtr2->setMul(*velocityPtr2, friction);
                al::ActorPoseKeeperBase* poseKeeper5 = actor->mPoseKeeper;
                sead::Vector3f* velocityPtr3 = (sead::Vector3f*)vcall<s32>(poseKeeper5, 0x20, friction);
                ((sead::Vector3f*)((s32)vectors + 0x28))->setMul(*(sead::Vector3f*)((s32)vectors + 0x1C), speedToWall);
                copy<3>((void*)((s32)vectors + 0xC), (void*)((s32)vectors + 0x28));
                ((sead::Vector3f*)((s32)vectors + 0x28))->setMul(*(sead::Vector3f*)((s32)vectors + 0xC), reboundRate);
                copy<3>(vectors, (void*)((s32)vectors + 0x28));
                velocityPtr3->setSub(*velocityPtr3, *(sead::Vector3f*)vectors);
                isRebound = true;
                return isRebound;
            }
            if (speedToWall < 0.0f) {
                al::ActorPoseKeeperBase* poseKeeper2 = actor->mPoseKeeper;
                sead::Vector3f* velocityPtr4 = (sead::Vector3f*)vcall<s32>(poseKeeper2, 0x20);
                ((sead::Vector3f*)((s32)vectors + 16))->setMul(*(sead::Vector3f*)((s32)vectors + 0x1C), speedToWall);
                copy<3>(vectors, (void*)((s32)vectors + 16));
                velocityPtr4->setSub(*velocityPtr4, *(sead::Vector3f*)vectors);
                return false;
            }
        }
        return false;
    }
    return isRebound;
}

void al::scaleVelocityExceptDirection(al::LiveActor* actor, const sead::Vector3f& dir, f32 rate)
{
    sead::Vector3f velocityAcross;
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    al::verticalizeVec(&velocityAcross, dir, *(sead::Vector3f*)vcall<s32>(poseKeeper, 0x8));
    velocityAcross.setMul(velocityAcross, rate);
    al::ActorPoseKeeperBase* poseKeeper2 = actor->mPoseKeeper;
    sead::Vector3f* velocity = (sead::Vector3f*)vcall<s32>(poseKeeper2, 0x8, rate);
    al::ActorPoseKeeperBase* poseKeeper3 = actor->mPoseKeeper;
    f32 speedAlong = al::parallelizeVec((sead::Vector3f*)vcall<s32>(poseKeeper3, 0x20), dir, *velocity);
    al::ActorPoseKeeperBase* poseKeeper4 = actor->mPoseKeeper;
    sead::Vector3f* velocityPtr = (sead::Vector3f*)vcall<s32>(poseKeeper4, 0x20, speedAlong);
    velocityPtr->setAdd(*velocityPtr, velocityAcross);
}
