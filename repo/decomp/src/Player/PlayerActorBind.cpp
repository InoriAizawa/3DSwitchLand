#include "Player/PlayerActorBind.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerBindJudge.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerBindableSensorCompare.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

al::HitSensor* PlayerBindableSensorList::get(s32 index)
{
    sead::PtrArrayImpl* usedList = mUsedList;
    return (al::HitSensor*)field<s32>((u32)usedList->mPtrNum > (u32)index ? usedList->mPtrs[index] : NULL, 0x0);
}

void PlayerBindableSensorList::sort()
{
    sortPtrArray(mUsedList, (void*)&rp::comparePlayerBindableSensor);
}

void rp::sendMsgBindInit(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    parentActor->receiveMsg(0x38, sender, receiver);
}

bool al::sendMsg55(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x37, sender, receiver);
}

void al::sendMsg59(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    parentActor->receiveMsg(0x3B, sender, receiver);
}

void PlayerActor::clearBindableSensors()
{
    mBindableSensorList->clear();
}

void PlayerBindableSensorList::clear()
{
    for (;;) {
        sead::PtrArrayImpl* usedList = mUsedList;
        void* ptrNum = (void*)usedList->mPtrNum;
        void* p = ptrNum;
        if ((s32)p < 0) ptrNum = NULL;
        if (!p) break;
        if ((s32)p > 0) {
            void** ptrs = usedList->mPtrs;
            usedList->mPtrNum = (s32)((u8*)ptrNum + -0x1);
            ptrNum = ptrs[(s32)ptrNum - 1];
        }
        sead::PtrArrayImpl* freeList = mFreeList;
        s32 ptrNum2 = freeList->mPtrNum;
        if (ptrNum2 < freeList->mPtrNumMax) {
            freeList->mPtrs[ptrNum2] = ptrNum;
            freeList->mPtrNum++;
        }
    }
}

s32 PlayerBindableSensorList::getNum()
{
    return mUsedList->mPtrNum;
}

// Something that holds the player can't be left for something else, but a gyro launcher lets go for the goal pole.
bool PlayerBindJudge::isEnableBind(al::HitSensor* sensor, al::HitSensor* bindSensor)
{
    bool v;
    if (!bindSensor) {
        v = true;
    } else {
        v = al::isSensorHostName(bindSensor, "GyroLauncher");
        if (v) return al::isSensorHostName(sensor, "\203\123\201\133\203\213\203\174\201\133\203\213" /* ゴールポール */);
    }
    return v;
}

bool PlayerActor::tryStartBind()
{
    al::HitSensor* hitSensor;
    if (mBindableSensorList->getNum() != 0) {
        mBindableSensorList->sort();
        s32 i = 0;
        if (mBindableSensorList->getNum() != 0) {
            for (;;) {
                hitSensor = mBindableSensorList->get(i);
                if (mBindJudge->isEnableBind(hitSensor, mBindSensor) && al::sendMsg55(hitSensor, mBodySensor)) break;
                i++;
                if ((u32)mBindableSensorList->getNum() <= (u32)i) goto L39;
            }
            if (mBindSensor) cancelBind();
            PlayerBindPuppet* bindPuppet = mBindPuppet;
            bindPuppet->mBindEndParam = NULL;
            bindPuppet->mIsBindEndNormal = false;
            bindPuppet->mIsBindEndSquat = false;
            bindPuppet->mIsTouchDamageFloor = false;
            rp::sendMsgBindInit(hitSensor, mBodySensor);
            mBindSensor = hitSensor;
            mBindableSensorList->clear();
            return true;
        }
    L39:;
        mBindableSensorList->clear();
    }
    return false;
}

void PlayerActor::sendMsg59()
{
    al::HitSensor* bindSensor = mBindSensor;
    if (!bindSensor) return;
    al::sendMsg59(bindSensor, mBodySensor);
}
