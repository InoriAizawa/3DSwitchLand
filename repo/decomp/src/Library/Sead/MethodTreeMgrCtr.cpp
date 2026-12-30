#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/MethodTreeMgrCtrTypes.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Methods 2 to 4 go to the front of the screen that the system or the game draws on, 5 to 10 to the back of a given screen.
void sead::MethodTreeMgrCtr::attachMethod(s32 methodType, sead::MethodTreeNode* node)
{
    bool isSysDrawOnBottom;
    bool isAppDrawOnBottom;
    bool isAppDrawOnBottom2;
    switch (methodType) {
    case 0:
        mSysCalcNode.pushBackChild(node);
        return;
    case 1:
        mAppCalcNode.pushBackChild(node);
        return;
    case 2:
        isSysDrawOnBottom = mIsSysDrawOnBottom;
        if (!isSysDrawOnBottom) {
            mTopSysDrawNode.pushFrontChild(node);
            return;
        }
        if (isSysDrawOnBottom == 1) {
            mBottomSysDrawNode.pushFrontChild(node);
            return;
        }
        break;
    case 3:
        isAppDrawOnBottom = mIsAppDrawOnBottom;
        if (!isAppDrawOnBottom) {
            mTopAppDrawNode.pushFrontChild(node);
            return;
        }
        if (isAppDrawOnBottom == 1) {
            mBottomAppDrawNode.pushFrontChild(node);
            return;
        }
        break;
    case 4:
        isAppDrawOnBottom2 = mIsAppDrawOnBottom;
        if (!isAppDrawOnBottom2) {
            mTopAppDrawFinalNode.pushFrontChild(node);
            return;
        }
        if (isAppDrawOnBottom2 == 1) {
            mBottomAppDrawFinalNode.pushFrontChild(node);
            return;
        }
        break;
    case 5:
        mTopSysDrawNode.pushBackChild(node);
        return;
    case 6:
        mTopAppDrawNode.pushBackChild(node);
        return;
    case 7:
        mTopAppDrawFinalNode.pushBackChild(node);
        return;
    case 8:
        mBottomSysDrawNode.pushBackChild(node);
        return;
    case 9:
        mBottomAppDrawNode.pushBackChild(node);
        return;
    case 10:
        mBottomAppDrawFinalNode.pushBackChild(node);
        return;
    default:
        break;
    }
}

void sead::MethodTreeNode::pushFrontChild(sead::MethodTreeNode* child)
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    if (criticalSection) criticalSection->lock();
    child->mTreeNode.detachSubTree();
    child->mCriticalSection = mCriticalSection;
    sead::TreeNode* grandchild = child->mTreeNode.mChild;
    if (grandchild) {
        s32 grandchildNode = field<s32>(grandchild, 0x10);
        if (grandchildNode != 0) {
            sead::CriticalSection* criticalSection2 = mCriticalSection;
            field<s32>(grandchildNode, 0x3C) = (s32)criticalSection2;
            s32 greatGrandchild = field<s32>(grandchildNode, 0x14);
            if (greatGrandchild != 0) {
                sead::MethodTreeNode* greatGrandchildNode = (sead::MethodTreeNode*)field<s32>(greatGrandchild, 0x10);
                if (greatGrandchildNode) sead::MethodTreeNode::attachCriticalSectionRec_(greatGrandchildNode, criticalSection2);
            }
            s32 grandchildSibling = field<s32>(grandchildNode, 0x18);
            if (grandchildSibling != 0) {
                sead::MethodTreeNode* siblingNode = (sead::MethodTreeNode*)field<s32>(grandchildSibling, 0x10);
                if (siblingNode) sead::MethodTreeNode::attachCriticalSectionRec_(siblingNode, criticalSection2);
            }
        }
    }
    mTreeNode.pushFrontChild(child ? &child->mTreeNode : NULL);
    sead::CriticalSection* criticalSection3 = mCriticalSection;
    if (!criticalSection3) return;
    criticalSection3->unlock();
}

void sead::MethodTreeMgrCtr::pauseAll(bool isPaused)
{
    sead::MethodTreeNode* lastNode;
    s32 pauseFlag;
    sead::PauseFlagCallback* lastCallback;
    if (!isPaused) {
        mRootCalcNode.lock();
        sead::PauseFlagCallback* pauseFlagCallback = mRootCalcNode.mPauseFlagCallback;
        if (pauseFlagCallback) vcall<void>(pauseFlagCallback, 0x0, (s32)&mRootCalcNode, 0);
        mRootCalcNode.mPauseFlag = 0;
        mRootCalcNode.unlock();
        mTopRootDrawNode.lock();
        sead::PauseFlagCallback* pauseFlagCallback2 = mTopRootDrawNode.mPauseFlagCallback;
        if (pauseFlagCallback2) vcall<void>(pauseFlagCallback2, 0x0, (s32)&mTopRootDrawNode, 0);
        mTopRootDrawNode.mPauseFlag = 0;
        mTopRootDrawNode.unlock();
        lastNode = &mBottomRootDrawNode;
        pauseFlag = 0;
        lastNode->lock();
        lastCallback = lastNode->mPauseFlagCallback;
        if (!lastCallback) goto L53;
    } else {
        mRootCalcNode.lock();
        sead::PauseFlagCallback* pauseFlagCallback4 = mRootCalcNode.mPauseFlagCallback;
        if (pauseFlagCallback4) vcall<void>(pauseFlagCallback4, 0x0, (s32)&mRootCalcNode, 3);
        mRootCalcNode.mPauseFlag = 3;
        mRootCalcNode.unlock();
        mTopRootDrawNode.lock();
        sead::PauseFlagCallback* pauseFlagCallback5 = mTopRootDrawNode.mPauseFlagCallback;
        if (pauseFlagCallback5) vcall<void>(pauseFlagCallback5, 0x0, (s32)&mTopRootDrawNode, 3);
        mTopRootDrawNode.mPauseFlag = 3;
        mTopRootDrawNode.unlock();
        lastNode = &mBottomRootDrawNode;
        pauseFlag = 3;
        lastNode->lock();
        lastCallback = lastNode->mPauseFlagCallback;
        if (!lastCallback) goto L53;
    }
    vcall<void>(lastCallback, 0x0, (s32)lastNode, pauseFlag);
L53:;
    lastNode->mPauseFlag = pauseFlag;
    lastNode->unlock();
}

sead::MethodTreeMgrCtr::MethodTreeMgrCtr()
    : mRootCalcNode(&mCriticalSection), mSysCalcNode(&mCriticalSection), mAppCalcNode(&mCriticalSection), mTopRootDrawNode(&mCriticalSection), mTopSysDrawNode(&mCriticalSection), mTopAppDrawNode(&mCriticalSection), mTopAppDrawFinalNode(&mCriticalSection), mBottomRootDrawNode(&mCriticalSection), mBottomSysDrawNode(&mCriticalSection), mBottomAppDrawNode(&mCriticalSection), mBottomAppDrawFinalNode(&mCriticalSection)
{
    mIsSysDrawOnBottom = true;
    mIsAppDrawOnBottom = false;
    mRootCalcNode.mName.mStringTop = "sead::RootCalc";
    mSysCalcNode.mName.mStringTop = "sead::SysCalc";
    mAppCalcNode.mName.mStringTop = "sead::AppCalc";
    mTopRootDrawNode.mName.mStringTop = "sead::TopRootDraw";
    mTopSysDrawNode.mName.mStringTop = "sead::TopSysDraw";
    mTopAppDrawNode.mName.mStringTop = "sead::TopAppDraw";
    mTopAppDrawFinalNode.mName.mStringTop = "sead::TopAppDrawFinal";
    mBottomRootDrawNode.mName.mStringTop = "sead::BtmRootDraw";
    mBottomSysDrawNode.mName.mStringTop = "sead::BtmSysDraw";
    mBottomAppDrawNode.mName.mStringTop = "sead::BtmAppDraw";
    mBottomAppDrawFinalNode.mName.mStringTop = "sead::BtmAppDrawFinal";
    mRootCalcNode.pushBackChild(&mSysCalcNode);
    mRootCalcNode.pushBackChild(&mAppCalcNode);
    mTopRootDrawNode.pushBackChild(&mTopAppDrawNode);
    mTopRootDrawNode.pushBackChild(&mTopAppDrawFinalNode);
    mTopRootDrawNode.pushBackChild(&mTopSysDrawNode);
    mBottomRootDrawNode.pushBackChild(&mBottomAppDrawNode);
    mBottomRootDrawNode.pushBackChild(&mBottomAppDrawFinalNode);
    mBottomRootDrawNode.pushBackChild(&mBottomSysDrawNode);
    mSysCalcNode.lock();
    sead::PauseFlagCallback* sysCalcCallback = mSysCalcNode.mPauseFlagCallback;
    if (sysCalcCallback) vcall<void>(sysCalcCallback, 0x0, (s32)&mSysCalcNode, 0);
    mSysCalcNode.mPauseFlag = 0;
    mSysCalcNode.unlock();
    mAppCalcNode.lock();
    sead::PauseFlagCallback* appCalcCallback = mAppCalcNode.mPauseFlagCallback;
    if (appCalcCallback) vcall<void>(appCalcCallback, 0x0, (s32)&mAppCalcNode, 0);
    mAppCalcNode.mPauseFlag = 0;
    mAppCalcNode.unlock();
    mTopSysDrawNode.lock();
    sead::PauseFlagCallback* topSysDrawCallback = mTopSysDrawNode.mPauseFlagCallback;
    if (topSysDrawCallback) vcall<void>(topSysDrawCallback, 0x0, (s32)&mTopSysDrawNode, 0);
    mTopSysDrawNode.mPauseFlag = 0;
    mTopSysDrawNode.unlock();
    mTopAppDrawNode.lock();
    sead::PauseFlagCallback* topAppDrawCallback = mTopAppDrawNode.mPauseFlagCallback;
    if (topAppDrawCallback) vcall<void>(topAppDrawCallback, 0x0, (s32)&mTopAppDrawNode, 0);
    mTopAppDrawNode.mPauseFlag = 0;
    mTopAppDrawNode.unlock();
    mTopAppDrawFinalNode.lock();
    sead::PauseFlagCallback* topAppDrawFinalCallback = mTopAppDrawFinalNode.mPauseFlagCallback;
    if (topAppDrawFinalCallback) vcall<void>(topAppDrawFinalCallback, 0x0, (s32)&mTopAppDrawFinalNode, 0);
    mTopAppDrawFinalNode.mPauseFlag = 0;
    mTopAppDrawFinalNode.unlock();
    mBottomSysDrawNode.lock();
    sead::PauseFlagCallback* bottomSysDrawCallback = mBottomSysDrawNode.mPauseFlagCallback;
    if (bottomSysDrawCallback) vcall<void>(bottomSysDrawCallback, 0x0, (s32)&mBottomSysDrawNode, 0);
    mBottomSysDrawNode.mPauseFlag = 0;
    mBottomSysDrawNode.unlock();
    mBottomAppDrawNode.lock();
    sead::PauseFlagCallback* bottomAppDrawCallback = mBottomAppDrawNode.mPauseFlagCallback;
    if (bottomAppDrawCallback) vcall<void>(bottomAppDrawCallback, 0x0, (s32)&mBottomAppDrawNode, 0);
    mBottomAppDrawNode.mPauseFlag = 0;
    mBottomAppDrawNode.unlock();
    mBottomAppDrawFinalNode.lock();
    sead::PauseFlagCallback* bottomAppDrawFinalCallback = mBottomAppDrawFinalNode.mPauseFlagCallback;
    if (bottomAppDrawFinalCallback) vcall<void>(bottomAppDrawFinalCallback, 0x0, (s32)&mBottomAppDrawFinalNode, 0);
    mBottomAppDrawFinalNode.mPauseFlag = 0;
    mBottomAppDrawFinalNode.unlock();
    mRootCalcNode.lock();
    sead::PauseFlagCallback* rootCalcCallback = mRootCalcNode.mPauseFlagCallback;
    if (rootCalcCallback) vcall<void>(rootCalcCallback, 0x0, (s32)&mRootCalcNode, 3);
    mRootCalcNode.mPauseFlag = 3;
    mRootCalcNode.unlock();
    mTopRootDrawNode.lock();
    sead::PauseFlagCallback* topRootDrawCallback = mTopRootDrawNode.mPauseFlagCallback;
    if (topRootDrawCallback) vcall<void>(topRootDrawCallback, 0x0, (s32)&mTopRootDrawNode, 3);
    mTopRootDrawNode.mPauseFlag = 3;
    mTopRootDrawNode.unlock();
    mBottomRootDrawNode.lock();
    sead::PauseFlagCallback* bottomRootDrawCallback = mBottomRootDrawNode.mPauseFlagCallback;
    if (bottomRootDrawCallback) vcall<void>(bottomRootDrawCallback, 0x0, (s32)&mBottomRootDrawNode, 3);
    mBottomRootDrawNode.mPauseFlag = 3;
    mBottomRootDrawNode.unlock();
}

void sead::TreeNode::pushFrontChild(sead::TreeNode* node)
{
    node->detachSubTree();
    sead::TreeNode* child = mChild;
    if (!child) {
        mChild = node;
        node->mParent = this;
    } else {
        node->mNext = child;
        mChild->mPrev = node;
        mChild = node;
        node->mParent = this;
    }
}
