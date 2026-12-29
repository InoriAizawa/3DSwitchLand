#include "Library/HitSensor/SensorMsg31.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Execute/ExecutorActorModelDrawBase.hpp"
#include "Library/Execute/ExecutorListActorModelDrawBase.hpp"
#include "Library/LiveActor/ActorLightType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/TurnVecOnPlane.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void rp::sendMsg31(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    parentActor->receiveMsg(0x1F, sender, receiver);
}

// The counterpart of al::turnVecToTarget: turns the vector away from the target, on the plane across gravity.
bool al::turnVecFromTarget(al::LiveActor* actor, sead::Vector3f* vec, const sead::Vector3f& target, f32 degree)
{
    sead::Vector3f awayDir;
    sead::Vector3f diff;
    diff.setSub(al::getTrans(actor), target);
    awayDir = diff;
    f32 cosLimit = cosF(degree * 0.017453292f);
    return al::turnVecToVecCosOnPlane(vec, awayDir, al::getGravity(actor), cosLimit);
}

void al::ExecutorListActorModelDrawBase::createExecutorTable(s32 unused1, s32 unused2, s32 unused3)
{
    s32 defaultLightType;
    s32 executorNum = mExecutorNum;
    if (executorNum <= 0) return;
    s32 isExistLight = 0;
    al::ExecutorActorModelDrawBase** executors = mExecutors;
    s32 checkedNum = isExistLight;
    do {
        al::ExecutorActorModelDrawBase* checkedExecutor = executors[checkedNum];
        checkedNum++;
        if (checkedExecutor->mLightType != 0) isExistLight = 1;
    } while (executorNum > checkedNum);
    if (isExistLight == 0) {
        void* lightType = operator new(4);
        if (lightType) field<s32>(lightType, 0x0) = 2;
        mLightTypePtr = (ActorLightType*)lightType;
    } else {
        s32 i = 0;
        if (executorNum > 0) {
            do {
                defaultLightType = 2;
                mExecutors[i]->createLightType(&defaultLightType);
                i++;
            } while (mExecutorNum > i);
        }
    }
    for (s32 j = 0; mExecutorNum > j; j++) {
        mExecutors[j]->mListLightTypePtr = (s32*)mLightTypePtr;
        al::ExecutorActorModelDrawBase* executor = mExecutors[j];
        executor->createDrawers();
    }
}
