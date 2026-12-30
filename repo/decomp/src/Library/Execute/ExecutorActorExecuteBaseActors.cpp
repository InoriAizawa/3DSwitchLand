#include "Library/Execute/ExecutorActorExecuteBaseActors.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::ExecutorActorExecuteBase::removeActor(al::LiveActor* actor)
{
    s32 activeActorNum = mActiveActorNum;
    s32 i = 0;
    if (activeActorNum <= 0) return;
    al::LiveActor** activeActors = mActiveActors;
    while (activeActors[i] != actor) {
        i++;
        if (activeActorNum <= i) return;
    }
    if (activeActorNum > 1) {
        activeActors[i] = activeActors[activeActorNum - 1];
        mActiveActors[mActiveActorNum - 1] = NULL;
    }
    mActiveActorNum--;
}

void al::ExecutorActorExecuteBase::createActorTable()
{
    s32 actorNum = mActorNum;
    if (actorNum > 0) {
        void* buffer = operator new[](actorNum << 2);
        mActiveActors = (al::LiveActor**)buffer;
        s32 actorNum2 = mActorNum;
        if (actorNum2 > 0) {
            s32 index = 0;
            s32 clearedNum = actorNum2 & 1;
            s32 oddNum = clearedNum;
            s32 empty = index;
            if (oddNum == 1) field<s32>(buffer, 0x0) = empty;
            s32 actorNum3 = mActorNum;
            if (oddNum == 1) index = 1;
            if (actorNum3 > clearedNum) {
                do {
                    clearedNum += 2;
                    mActiveActors[index] = (al::LiveActor*)empty;
                    mActiveActors[index + 1] = (al::LiveActor*)empty;
                    index += 2;
                } while (mActorNum > clearedNum);
            }
        }
    }
}

void al::ExecutorActorExecuteBase::addActor(al::LiveActor* actor)
{
    s32 checkedNum;
    s32 activeActorNum = mActiveActorNum;
    al::LiveActor** activeActors = mActiveActors;
    if (activeActorNum <= 0) {
        checkedNum = 0;
    } else {
        checkedNum = activeActorNum & 1;
        for (s32 i = 0; checkedNum > i; i++) {
            if (activeActors[i] == actor) return;
        }
    }
    if (checkedNum < activeActorNum) {
        do {
            if (activeActors[checkedNum] == actor || activeActors[checkedNum + 1] == actor) return;
            checkedNum += 2;
        } while (activeActorNum > checkedNum);
    }
    activeActors[activeActorNum] = actor;
    mActiveActorNum++;
}
