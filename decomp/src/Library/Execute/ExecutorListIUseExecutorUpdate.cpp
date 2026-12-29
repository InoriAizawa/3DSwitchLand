#include "Library/Execute/ExecutorListIUseExecutorUpdate.hpp"

#include "Library/Execute/ExecutorListIUseExecutorBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::ExecutorListIUseExecutorUpdate::ExecutorListIUseExecutorUpdate(const char* name, s32 maxUserNum)
    : al::ExecutorListIUseExecutorBase(name)
{
    mMaxUserNum = maxUserNum;
    mUserNum = 0;
    mUsers = NULL;
    void* buffer = operator new[](maxUserNum << 2);
    mUsers = (void**)buffer;
    s32 maxUserNum2 = mMaxUserNum;
    if (maxUserNum2 > 0) {
        s32 clearedNum = maxUserNum2 & 1;
        s32 oddNum = clearedNum;
        if (oddNum == 1) field<s32>(buffer, 0x0) = 0;
        s32 maxUserNum3 = mMaxUserNum;
        s32 index = oddNum == 1 ? 1 : 0;
        if (maxUserNum3 > clearedNum) {
            do {
                clearedNum += 2;
                mUsers[index] = NULL;
                mUsers[index + 1] = NULL;
                index += 2;
            } while (mMaxUserNum > clearedNum);
        }
    }
}

void al::ExecutorListIUseExecutorUpdate::executeList()
{
    for (s32 i = 0; mUserNum > i; i++) {
        void* users = mUsers[i];
        vcall<void>(users, 0x0);
    }
}
