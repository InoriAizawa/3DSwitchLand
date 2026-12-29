#include "Library/Execute/ExecutorActorExecuteBaseActors.hpp"
#include "Library/Execute/ExecutorListActorExecuteBase.hpp"
#include "Library/Execute/ExecutorListBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::ExecutorListActorExecuteBase::ExecutorListActorExecuteBase(const char* name, s32 maxExecutorNum)
    : al::ExecutorListBase(name)
{
    mMaxExecutorNum = maxExecutorNum;
    mExecutorNum = 0;
    mExecutors = NULL;
    void* newExecutors = operator new[](maxExecutorNum << 2);
    mExecutors = (al::ExecutorActorExecuteBase**)newExecutors;
    s32 maxExecutorNum2 = mMaxExecutorNum;
    if (maxExecutorNum2 > 0) {
        s32 clearedNum = maxExecutorNum2 & 1;
        s32 v3 = clearedNum;
        if (v3 == 1) field<s32>(newExecutors, 0x0) = 0;
        s32 maxExecutorNum3 = mMaxExecutorNum;
        s32 index = v3 == 1 ? 1 : 0;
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

void al::ExecutorListActorExecuteBase::executeList()
{
    for (s32 i = 0; mExecutorNum > i; i++) {
        al::ExecutorActorExecuteBase* executor = mExecutors[i];
        vcall<void>(executor, 0x0);
    }
}

bool al::ExecutorListActorExecuteBase::isActive()
{
    return mExecutorNum > 0 ? 1 : 0;
}
