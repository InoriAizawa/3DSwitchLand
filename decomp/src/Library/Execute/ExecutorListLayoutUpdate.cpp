#include "Library/Execute/ExecutorListBase.hpp"
#include "Library/Execute/ExecutorListLayoutUpdate.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::ExecutorListLayoutUpdate::ExecutorListLayoutUpdate(const char* name, s32 maxLayoutNum)
    : al::ExecutorListBase(name)
{
    mMaxLayoutNum = maxLayoutNum;
    mLayoutNum = 0;
    mLayouts = NULL;
    void* buffer = operator new[](maxLayoutNum << 2);
    mLayouts = (al::LayoutActor**)buffer;
    s32 maxLayoutNum2 = mMaxLayoutNum;
    if (maxLayoutNum2 > 0) {
        s32 clearedNum = maxLayoutNum2 & 1;
        s32 oddNum = clearedNum;
        if (oddNum == 1) field<s32>(buffer, 0x0) = 0;
        s32 maxLayoutNum3 = mMaxLayoutNum;
        s32 index = oddNum == 1 ? 1 : 0;
        if (maxLayoutNum3 > clearedNum) {
            do {
                clearedNum += 2;
                mLayouts[index] = NULL;
                mLayouts[index + 1] = NULL;
                index += 2;
            } while (mMaxLayoutNum > clearedNum);
        }
    }
}

void al::ExecutorListLayoutUpdate::executeList()
{
    for (s32 i = 0; mLayoutNum > i; i++) {
        al::LayoutActor* layouts = mLayouts[i];
        if (layouts->mIsAlive) {
            layouts->movement();
            layouts->calcAnim();
        }
    }
}

bool al::ExecutorListLayoutUpdate::isActive()
{
    return mLayoutNum > 0 ? 1 : 0;
}
