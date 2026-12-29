#include "MapObj/Trilift.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "Types.hpp"

void Trilift::makeActorDead()
{
    al::LiveActor::makeActorDead();
    al::CollisionObj* collisionStepB = mCollisionStepB;
    collisionStepB->makeActorDead();
    al::CollisionObj* collisionStepC = mCollisionStepC;
    collisionStepC->makeActorDead();
}

void Trilift::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    al::CollisionObj* collisionStepB = mCollisionStepB;
    collisionStepB->makeActorAppeared();
    al::CollisionObj* collisionStepC = mCollisionStepC;
    collisionStepC->makeActorAppeared();
}

void Trilift::init(const al::ActorInitInfo& info)
{
    al::initNerveAction(this, "Rotate", &sTriliftNerveActionCollector, 0);
    al::initActor(this, info);
    sead::Quatf* quat = &al::getQuat(this);
    f32 quatX = quat->x;
    f32 quatY = quat->y;
    f32 quatZ = quat->z;
    mInitQuat.w = quat->w;
    mInitQuat.x = quatX;
    mInitQuat.y = quatY;
    mInitQuat.z = quatZ;
    al::initJointLocalZRotator(this, &mStepRotateZ, "StepA");
    al::initJointLocalZRotator(this, &mStepRotateZ, "StepB");
    al::initJointLocalZRotator(this, &mStepRotateZ, "StepC");
    void* stepB = operator new(0x60);
    void* newStepB = stepB;
    if (newStepB) {
        sead::Matrix34f* stepBMtx = al::getJointMtxPtr(this, "StepB");
        new (newStepB) al::CollisionObj(this, info, al::getResourceName(al::getModelResource(this)), stepBMtx);
        stepB = newStepB;
    }
    mCollisionStepB = (al::CollisionObj*)stepB;
    void* stepC = operator new(0x60);
    void* newStepC = stepC;
    if (newStepC) {
        sead::Matrix34f* stepCMtx = al::getJointMtxPtr(this, "StepC");
        new (newStepC) al::CollisionObj(this, info, al::getResourceName(al::getModelResource(this)), stepCMtx);
        stepC = newStepC;
    }
    mCollisionStepC = (al::CollisionObj*)stepC;
    mRotateDegree = 120.0f;
    al::tryGetArg0(&mRotateDegree, info);
    mWaitTime = 0x1E;
    al::tryGetArg1(&mWaitTime, info);
    mRotateTime = 0x1E;
    al::tryGetArg2(&mRotateTime, info);
    mRotateAxis = 2;
    al::tryGetArg3(&mRotateAxis, info);
    makeActorAppeared();
}

Trilift::Trilift(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mCollisionStepB = NULL;
    mCollisionStepC = NULL;
    f32 quatY = flt((s32)data_00430504);
    f32 quatZ = data_00430508;
    f32 quatW = flt((s32)data_0043050C);
    mInitQuat.x = sead::Quatf::unit.x;
    mInitQuat.y = quatY;
    mInitQuat.z = quatZ;
    mInitQuat.w = quatW;
    mRotateAxis = 2;
    mRotateDegree = 0.0f;
    mRotateCount = 0;
    mWaitTime = 0x1E;
    mRotateTime = 0x1E;
    mStepRotateZ = 0.0f;
}
