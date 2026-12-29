#include "Library/Execute/ExecutorListLayoutDrawBottom.hpp"

#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Execute/ExecutorListLayoutDrawBase.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutStereoCameraMatrix.hpp"
#include "Library/Nw/Drawer.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

al::ExecutorListLayoutDrawBottom::ExecutorListLayoutDrawBottom(const char* name, s32 maxLayoutNum)
    : al::ExecutorListLayoutDrawBase(name)
{
    mMaxLayoutNum = maxLayoutNum;
    mLayoutNum = 0;
    mLayouts = NULL;
    mLayoutSystem = NULL;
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

void al::ExecutorListLayoutDrawBottom::startDraw()
{
    memcpy(sCommandPointer, (void*)sLayoutDrawBottomCommand, 0x88);
    sCommandPointer = &sCommandPointer[34];
    al::LayoutSystem* layoutSystem = mLayoutSystem;
    layoutSystem->mDrawer->beginDraw(layoutSystem->mDrawInfo);
}
