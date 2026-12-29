#include "Library/Sead/MethodTreeMgrCtrStereo.hpp"

#include "Library/Sead/MethodTreeMgrCtrTypes.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::MethodTreeMgrCtrStereo::attachMethod(s32 methodType, sead::MethodTreeNode* node)
{
    switch (methodType - 0xB) {
    case 0:
        sead::MethodTreeMgrCtr::attachMethod(5, node);
        return;
    case 1:
        sead::MethodTreeMgrCtr::attachMethod(6, node);
        return;
    case 2:
        sead::MethodTreeMgrCtr::attachMethod(7, node);
        return;
    case 3:
        mRightSysDrawNode.pushBackChild(node);
        return;
    case 4:
        mRightAppDrawNode.pushBackChild(node);
        return;
    case 5:
        mRightAppDrawFinalNode.pushBackChild(node);
        return;
    default:
        sead::MethodTreeMgrCtr::attachMethod(methodType, node);
        return;
    }
}

void sead::MethodTreeMgrCtrStereo::pauseAll(bool isPaused)
{
    s32 pauseFlag;
    sead::PauseFlagCallback* pauseFlagCallback;
    sead::MethodTreeMgrCtr::pauseAll(isPaused);
    if (!isPaused) {
        pauseFlag = 0;
        mRightRootDrawNode.lock();
        pauseFlagCallback = mRightRootDrawNode.mPauseFlagCallback;
        if (!pauseFlagCallback) goto L19;
    } else {
        pauseFlag = 3;
        mRightRootDrawNode.lock();
        pauseFlagCallback = mRightRootDrawNode.mPauseFlagCallback;
        if (!pauseFlagCallback) goto L19;
    }
    vcall<void>(pauseFlagCallback, 0x0, (s32)&mRightRootDrawNode, pauseFlag);
L19:;
    mRightRootDrawNode.mPauseFlag = pauseFlag;
    mRightRootDrawNode.unlock();
}

sead::MethodTreeMgrCtrStereo::MethodTreeMgrCtrStereo()
    : mRightRootDrawNode(&mCriticalSection), mRightSysDrawNode(&mCriticalSection), mRightAppDrawNode(&mCriticalSection), mRightAppDrawFinalNode(&mCriticalSection)
{
    mRightRootDrawNode.mName.mStringTop = "sead::RightRootDraw";
    mRightSysDrawNode.mName.mStringTop = "sead::RightSysDraw";
    mRightAppDrawNode.mName.mStringTop = "sead::RightAppDraw";
    mRightAppDrawFinalNode.mName.mStringTop = "sead::RightAppDrawFinal";
    mRightRootDrawNode.pushBackChild(&mRightAppDrawNode);
    mRightRootDrawNode.pushBackChild(&mRightAppDrawFinalNode);
    mRightRootDrawNode.pushBackChild(&mRightSysDrawNode);
    mRightSysDrawNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback = mRightSysDrawNode.mPauseFlagCallback;
    if (pauseFlagCallback) vcall<void>(pauseFlagCallback, 0x0, (s32)&mRightSysDrawNode, 0);
    mRightSysDrawNode.mPauseFlag = 0;
    mRightSysDrawNode.unlock();
    mRightAppDrawNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback2 = mRightAppDrawNode.mPauseFlagCallback;
    if (pauseFlagCallback2) vcall<void>(pauseFlagCallback2, 0x0, (s32)&mRightAppDrawNode, 0);
    mRightAppDrawNode.mPauseFlag = 0;
    mRightAppDrawNode.unlock();
    mRightAppDrawFinalNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback3 = mRightAppDrawFinalNode.mPauseFlagCallback;
    if (pauseFlagCallback3) vcall<void>(pauseFlagCallback3, 0x0, (s32)&mRightAppDrawFinalNode, 0);
    mRightAppDrawFinalNode.mPauseFlag = 0;
    mRightAppDrawFinalNode.unlock();
    mRightRootDrawNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback4 = mRightRootDrawNode.mPauseFlagCallback;
    if (pauseFlagCallback4) vcall<void>(pauseFlagCallback4, 0x0, (s32)&mRightRootDrawNode, 3);
    mRightRootDrawNode.mPauseFlag = 3;
    mRightRootDrawNode.unlock();
}
