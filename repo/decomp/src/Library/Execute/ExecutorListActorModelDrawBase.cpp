#include "Library/Execute/ExecutorActorModelDrawBase.hpp"
#include "Library/Execute/ExecutorListActorModelDrawBase.hpp"
#include "Library/Execute/ExecutorListBase.hpp"
#include "Library/LiveActor/ActorLightSend.hpp"
#include "Library/LiveActor/ActorLightType.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::ExecutorListActorModelDrawBase::ExecutorListActorModelDrawBase(const char* name, s32 maxExecutorNum)
    : al::ExecutorListBase(name)
{
    mMaxExecutorNum = maxExecutorNum;
    mExecutorNum = 0;
    mExecutors = NULL;
    mLightTypePtr = NULL;
    unk18 = 0;
    void* buffer = operator new[](maxExecutorNum << 2);
    mExecutors = (al::ExecutorActorModelDrawBase**)buffer;
    s32 maxExecutorNum2 = mMaxExecutorNum;
    if (maxExecutorNum2 > 0) {
        s32 clearedNum = maxExecutorNum2 & 1;
        s32 oddNum = clearedNum;
        if (oddNum == 1) field<s32>(buffer, 0x0) = 0;
        s32 maxExecutorNum3 = mMaxExecutorNum;
        s32 index = oddNum == 1 ? 1 : 0;
        if (maxExecutorNum3 > clearedNum) {
            do {
                clearedNum += 2;
                mExecutors[index] = NULL;
                mExecutors[index + 1] = NULL;
                index += 2;
            } while (mMaxExecutorNum > clearedNum);
        }
    }
}

void al::ExecutorListActorModelDrawBase::executeList()
{
    if (mExecutorNum > 0) {
        ActorLightType* lightTypePtr = mLightTypePtr;
        if (lightTypePtr) al::sendActorLightByType(*lightTypePtr);
        for (s32 i = 0; mExecutorNum > i; i++) {
            al::ExecutorActorModelDrawBase* executors = mExecutors[i];
            executors->draw();
        }
    }
}

bool al::ExecutorListActorModelDrawBase::isActive()
{
    return mExecutorNum > 0 ? 1 : 0;
}
