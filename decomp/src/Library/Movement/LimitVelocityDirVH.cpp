#include "Library/Movement/LimitVelocityDirVH.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchDirector.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Library/Stage/StageSwitchListener.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::limitVelocityDirVH(al::LiveActor* actor, const sead::Vector3f& dir, f32 limitV, f32 limitH)
{
    sead::Vector3f velocityH;
    sead::Vector3f velocityV;
    sead::Vector3f newVelocity;
    f32 y;
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    sead::Vector3f* velocityPtr = (sead::Vector3f*)vcall<s32>(poseKeeper, 0x20);
    velocityV.setMul(dir, dir.x * velocityPtr->x + dir.y * velocityPtr->y + dir.z * velocityPtr->z);
    velocityH.setMulAdd(-(dir.z * velocityPtr->z + (dir.x * velocityPtr->x + dir.y * velocityPtr->y)), dir, *velocityPtr);
    f32 velocityVX = velocityV.x;
    y = velocityV.y;
    f32 velocityVZ = velocityV.z;
    f32 speedSqV = velocityVX * velocityVX + y * y + velocityVZ * velocityVZ;
    if (speedSqV > limitV * limitV && __builtin_sqrtf(speedSqV) > 0.0f) {
        f32 rateV = limitV / __builtin_sqrtf(speedSqV);
        velocityV.z = velocityVZ * rateV;
        velocityV.x = velocityVX * rateV;
        velocityV.y = y * rateV;
    }
    f32 velocityHX = velocityH.x;
    f32 velocityHY = velocityH.y;
    f32 velocityHZ = velocityH.z;
    f32 speedSqH = velocityHX * velocityHX + velocityHY * velocityHY + velocityHZ * velocityHZ;
    if (speedSqH > limitH * limitH && __builtin_sqrtf(speedSqH) > 0.0f) {
        f32 rateH = limitH / __builtin_sqrtf(speedSqH);
        velocityH.x = velocityHX * rateH;
        velocityH.y = velocityHY * rateH;
        velocityH.z = velocityHZ * rateH;
    }
    newVelocity.setAdd(velocityV, velocityH);
    *velocityPtr = newVelocity;
}

bool al::listenStageSwitchOffA(al::IUseStageSwitch* user, const al::FunctorBase& onSwitchOff)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchListener* listener;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* accesserA = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_A);
        stageSwitchAccesser = accesserA;
        if (!stageSwitchAccesser) return false;
        accesserA->isTypeKillDeadOn();
    }
    if (stageSwitchAccesser && stageSwitchAccesser->FUN_0024e734()) {
        listener = new al::StageSwitchListener();
        (listener)->setOffFunctor(onSwitchOff);
        al::LiveActorKit* liveActorKit = al::getLiveActorKit();
        liveActorKit->mStageSwitchDirector->registerListener(listener, stageSwitchAccesser);
        return true;
    }
    return false;
}
