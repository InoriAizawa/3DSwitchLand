#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/MethodTreeMgr.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TaskCtrStereoTypes.hpp"
#include "Library/Sead/TaskCtrTypes.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

extern f32 data_003A27D4;
extern f32 data_003A27D8;
extern u8 data_003A27E4[];
extern u8 data_003DA9A0[];

sead::TaskCtrStereo::TaskCtrStereo(const sead::TaskConstructArg& arg, const char* name)
    : sead::TaskCtr(arg, name), mTopRightDrawNode(NULL)
{
    mTopRightDrawNode.mName.mStringTop = (const char*)data_003A27E4;
    mTopRightDrawNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback = mTopRightDrawNode.mPauseFlagCallback;
    if (pauseFlagCallback) vcall<void>(pauseFlagCallback, 0x0, (s32)&mTopRightDrawNode, 3);
    mTopRightDrawNode.mPauseFlag = 3;
    mTopRightDrawNode.unlock();
    f32 x13 = data_003A27D4;
    f32 x14 = data_003A27D8;
    mTopRightDrawNode.lock();
    if (&mTopRightDrawNode.mDelegate) {
        mTopRightDrawNode.mDelegate.mObject = this;
        (f32&)mTopRightDrawNode.mDelegate.mFunction = x13;
        (f32&)mTopRightDrawNode.mDelegate.mFunctionAdjustment = x14;
        field<s32>(this, 0x188) = (s32)data_003DA9A0;
    }
    mTopRightDrawNode.unlock();
    if (name) mTopRightDrawNode.mName.mStringTop = name;
}

sead::MethodTreeNode* sead::TaskCtrStereo::getMethodTreeNode(s32 methodType)
{
    switch (methodType - 0xB) {
    case 0: case 1: case 2:
        return sead::TaskCtr::getMethodTreeNode(6);
    case 3: case 4: case 5:
        return &mTopRightDrawNode;
    default:
        return sead::TaskCtr::getMethodTreeNode(methodType);
    }
}

void sead::TaskCtrStereo::attachDrawImpl()
{
    sead::TaskCtr::attachDrawImpl();
    sead::CriticalSection* criticalSection = &getMethodTreeMgr_()->mCriticalSection;
    criticalSection->lock();
    sead::TreeNode* parent = mTreeNode.mParent;
    u8 tag = mTag;
    if (parent) parent = (sead::TreeNode*)field<s32>(parent, 0x10);
    if (tag == 0) {
        attachMethod_(0xE, &mTopRightDrawNode);
    } else if (!parent) {
        attachMethod_(0xF, &mTopRightDrawNode);
    } else {
        ((sead::MethodTreeNode*)vcall<s32>(parent, 0x4C, 0xF))->pushFrontChild(&mTopRightDrawNode);
    }
    criticalSection->unlock();
}

void sead::TaskCtrStereo::detachDrawImpl()
{
    sead::TaskCtr::detachDrawImpl();
    mTopRightDrawNode.detachAll();
}

void sead::TaskCtrStereo::drawTop()
{
    drawTopLeft();
}

void sead::TaskCtrStereo::drawTopLeft()
{

}

void sead::TaskCtrStereo::drawTopRight()
{

}

void sead::TaskCtrStereo::pauseDraw(bool isPaused)
{
    s32 pauseFlag;
    sead::PauseFlagCallback* pauseFlagCallback;
    sead::TaskCtr::pauseDraw(isPaused);
    if (!isPaused) {
        pauseFlag = 0;
        mTopRightDrawNode.lock();
        pauseFlagCallback = mTopRightDrawNode.mPauseFlagCallback;
        if (!pauseFlagCallback) goto L19;
    } else {
        pauseFlag = 1;
        mTopRightDrawNode.lock();
        pauseFlagCallback = mTopRightDrawNode.mPauseFlagCallback;
        if (!pauseFlagCallback) goto L19;
    }
    vcall<void>(pauseFlagCallback, 0x0, (s32)&mTopRightDrawNode, pauseFlag);
L19:;
    mTopRightDrawNode.mPauseFlag = pauseFlag;
    mTopRightDrawNode.unlock();
}

sead::TaskCtrStereo::~TaskCtrStereo()
{

}
