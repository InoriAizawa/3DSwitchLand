#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/MethodTreeMgr.hpp"
#include "Library/Sead/MethodTreeMgrCtrTypes.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/TaskCtrTypes.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

extern f32 data_003A2794;
extern f32 data_003A2798;
extern f32 data_003A279C;
extern f32 data_003A27A0;
extern f32 data_003A27A4;
extern f32 data_003A27A8;
extern u8 data_003DA988[];

sead::TaskCtr::TaskCtr(const sead::TaskConstructArg& arg, const char* name)
    : sead::TaskBase(arg, name), mCalcNode(NULL), mTopDrawNode(NULL), mBottomDrawNode(NULL)
{
    mCalcNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback = mCalcNode.mPauseFlagCallback;
    if (pauseFlagCallback) vcall<void>(pauseFlagCallback, 0x0, (s32)&mCalcNode, 3);
    mCalcNode.mPauseFlag = 3;
    mCalcNode.unlock();
    mTopDrawNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback2 = mTopDrawNode.mPauseFlagCallback;
    if (pauseFlagCallback2) vcall<void>(pauseFlagCallback2, 0x0, (s32)&mTopDrawNode, 3);
    mTopDrawNode.mPauseFlag = 3;
    mTopDrawNode.unlock();
    mBottomDrawNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback3 = mBottomDrawNode.mPauseFlagCallback;
    if (pauseFlagCallback3) vcall<void>(pauseFlagCallback3, 0x0, (s32)&mBottomDrawNode, 3);
    mBottomDrawNode.mPauseFlag = 3;
    mBottomDrawNode.unlock();
    f32 x29 = data_003A2794;
    f32 x30 = data_003A2798;
    mCalcNode.lock();
    if (&mCalcNode.mDelegate) {
        mCalcNode.mDelegate.mObject = this;
        (f32&)mCalcNode.mDelegate.mFunction = x29;
        (f32&)mCalcNode.mDelegate.mFunctionAdjustment = x30;
        field<s32>(this, 0x98) = (s32)data_003DA988;
    }
    mCalcNode.unlock();
    if (name) mCalcNode.mName.mStringTop = name;
    f32 x31 = data_003A279C;
    f32 x32 = data_003A27A0;
    mTopDrawNode.lock();
    if (&mTopDrawNode.mDelegate) {
        mTopDrawNode.mDelegate.mObject = this;
        (f32&)mTopDrawNode.mDelegate.mFunction = x31;
        (f32&)mTopDrawNode.mDelegate.mFunctionAdjustment = x32;
        field<s32>(this, 0xE8) = (s32)data_003DA988;
    }
    mTopDrawNode.unlock();
    if (name) mTopDrawNode.mName.mStringTop = name;
    f32 x33 = data_003A27A4;
    f32 x34 = data_003A27A8;
    mBottomDrawNode.lock();
    if (&mBottomDrawNode.mDelegate) {
        mBottomDrawNode.mDelegate.mObject = this;
        (f32&)mBottomDrawNode.mDelegate.mFunction = x33;
        (f32&)mBottomDrawNode.mDelegate.mFunctionAdjustment = x34;
        field<s32>(this, 0x138) = (s32)data_003DA988;
    }
    mBottomDrawNode.unlock();
    if (name) mBottomDrawNode.mName.mStringTop = name;
}

sead::MethodTreeNode* sead::TaskCtr::getMethodTreeNode(s32 methodType)
{
    sead::MethodTreeMgr* methodTreeMgr;
    sead::MethodTreeMgrCtr* methodTreeMgrCtr;
    sead::MethodTreeMgr* methodTreeMgr2;
    sead::MethodTreeMgrCtr* methodTreeMgrCtr2;
    switch (methodType) {
    case 0: case 1:
        return &mCalcNode;
    case 2:
        methodTreeMgr = getMethodTreeMgr_();
        methodTreeMgrCtr = sead::DynamicCast<sead::MethodTreeMgrCtr>(methodTreeMgr);
        if (methodTreeMgrCtr->mIsSysDrawOnBottom) return &mBottomDrawNode;
        break;
    case 3: case 4:
        methodTreeMgr2 = getMethodTreeMgr_();
        methodTreeMgrCtr2 = sead::DynamicCast<sead::MethodTreeMgrCtr>(methodTreeMgr2);
        if (methodTreeMgrCtr2->mIsAppDrawOnBottom) return &mBottomDrawNode;
        break;
    case 5: case 6: case 7:
        return &mTopDrawNode;
    case 8: case 9: case 10:
        return &mBottomDrawNode;
    default:
        return NULL;
    }
    return &mTopDrawNode;
}

void sead::TaskCtr::attachCalcImpl()
{
    sead::CriticalSection* criticalSection = &getMethodTreeMgr_()->mCriticalSection;
    criticalSection->lock();
    sead::TreeNode* parent = mTreeNode.mParent;
    u8 tag = mTag;
    if (parent) parent = (sead::TreeNode*)field<s32>(parent, 0x10);
    if (tag == 0) {
        attachMethod_(0, &mCalcNode);
    } else if (!parent) {
        attachMethod_(1, &mCalcNode);
    } else {
        ((sead::MethodTreeNode*)vcall<s32>(parent, 0x4C, 1))->pushBackChild(&mCalcNode);
    }
    criticalSection->unlock();
}

void sead::TaskCtr::attachDrawImpl()
{
    s32 parentTask;
    sead::CriticalSection* criticalSection = &getMethodTreeMgr_()->mCriticalSection;
    criticalSection->lock();
    sead::TreeNode* parent = mTreeNode.mParent;
    if (parent) parentTask = field<s32>(parent, 0x10);
    u8 tag = mTag;
    if (!parent) parentTask = 0;
    if (tag == 0) {
        attachMethod_(5, &mTopDrawNode);
        attachMethod_(8, &mBottomDrawNode);
    } else if (parentTask == 0) {
        attachMethod_(6, &mTopDrawNode);
        attachMethod_(9, &mBottomDrawNode);
    } else {
        ((sead::MethodTreeNode*)vcall<s32>(parentTask, 0x4C, 6))->pushFrontChild(&mTopDrawNode);
        ((sead::MethodTreeNode*)vcall<s32>(parentTask, 0x4C, 9))->pushFrontChild(&mBottomDrawNode);
    }
    criticalSection->unlock();
}

void sead::TaskCtr::detachCalcImpl()
{
    mCalcNode.detachAll();
}

void sead::TaskCtr::detachDrawImpl()
{
    mTopDrawNode.detachAll();
    mBottomDrawNode.detachAll();
}

void sead::TaskCtr::calc()
{

}

void sead::TaskCtr::drawBottom()
{

}

void sead::TaskCtr::drawTop()
{

}

void sead::TaskCtr::pauseCalc(bool isPaused)
{
    s32 pauseFlag;
    sead::PauseFlagCallback* pauseFlagCallback;
    if (!isPaused) {
        pauseFlag = 0;
        mCalcNode.lock();
        pauseFlagCallback = mCalcNode.mPauseFlagCallback;
        if (!pauseFlagCallback) goto L16;
    } else {
        pauseFlag = 1;
        mCalcNode.lock();
        pauseFlagCallback = mCalcNode.mPauseFlagCallback;
        if (!pauseFlagCallback) goto L16;
    }
    vcall<void>(pauseFlagCallback, 0x0, (s32)&mCalcNode, pauseFlag);
L16:;
    mCalcNode.mPauseFlag = pauseFlag;
    mCalcNode.unlock();
}

void sead::TaskCtr::pauseDraw(bool isPaused)
{
    sead::MethodTreeNode* methodTreeNode;
    s32 pauseFlag;
    sead::PauseFlagCallback* pauseFlagCallback2;
    if (!isPaused) {
        mTopDrawNode.lock();
        sead::PauseFlagCallback* pauseFlagCallback = mTopDrawNode.mPauseFlagCallback;
        if (pauseFlagCallback) vcall<void>(pauseFlagCallback, 0x0, (s32)&mTopDrawNode, 0);
        mTopDrawNode.mPauseFlag = 0;
        mTopDrawNode.unlock();
        methodTreeNode = &mBottomDrawNode;
        pauseFlag = 0;
        methodTreeNode->lock();
        pauseFlagCallback2 = methodTreeNode->mPauseFlagCallback;
        if (!pauseFlagCallback2) goto L35;
    } else {
        mTopDrawNode.lock();
        sead::PauseFlagCallback* pauseFlagCallback3 = mTopDrawNode.mPauseFlagCallback;
        if (pauseFlagCallback3) vcall<void>(pauseFlagCallback3, 0x0, (s32)&mTopDrawNode, 1);
        mTopDrawNode.mPauseFlag = 1;
        mTopDrawNode.unlock();
        methodTreeNode = &mBottomDrawNode;
        pauseFlag = 1;
        methodTreeNode->lock();
        pauseFlagCallback2 = methodTreeNode->mPauseFlagCallback;
        if (!pauseFlagCallback2) goto L35;
    }
    vcall<void>(pauseFlagCallback2, 0x0, (s32)methodTreeNode, pauseFlag);
L35:;
    methodTreeNode->mPauseFlag = pauseFlag;
    methodTreeNode->unlock();
}
