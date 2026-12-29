#include "Library/Sead/CalculateTask.hpp"

#include "Library/Nn/Blend.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/RenderState.hpp"
#include "Library/Resource/ByamlStringTableIter.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/CalculateTaskTypes.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/GraphicsContext.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/MethodTreeMgr.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

extern f32 data_003A86EC;
extern f32 data_003A86F0;
extern u8 data_003A86FC[];
extern u8 data_003DA970[];

u32* nn::gr::RenderState::makeCommand(u32* command, bool addsFlush)
{
    s32 cullMode = 0;
    if (mCullFace.mIsEnabled) {
        u8 frontFace = mCullFace.mFrontFace;
        if (frontFace != 0) {
            if (frontFace == 1 && mCullFace.mCulledFace == 1) goto L12;
        } else if (mCullFace.mCulledFace == 0) {
            goto L12;
        }
        cullMode = 1;
        goto L15;
    L12:;
        cullMode = 2;
    }
L15:;
    *command = cullMode;
    command[1] = 0xF0040;
    u32* p = ((nn::gr::Blend*)this)->makeCommand(&command[2], false);
    if (mLogicOp.mIsEnabled) {
        *p = 0xE40000;
        p[1] = 0x30100;
        p[2] = 0x1010000;
        p[3] = 0xF0101;
        u32* p2 = &p[5];
        p[4] = mLogicOp.mOperation;
        p = &p[6];
        *p2 = 0xF0102;
    }
    u32* p3 = mShadowMap.makeCommand(p, false, true);
    bool isEnabled = mAlphaTest.mIsEnabled;
    *p3 = (!isEnabled ? isEnabled : 1) | mAlphaTest.mFunction << 4 | mAlphaTest.mReference << 8;
    p3[1] = 0x30104;
    bool isEnabled2 = mStencilTest.mIsEnabled;
    u8 function = mStencilTest.mFunction;
    u8 writeMask = mStencilTest.mWriteMask;
    s32 reference = mStencilTest.mReference;
    if (isEnabled2) isEnabled2 = true;
    p3[2] = isEnabled2 | function << 4 | writeMask << 8 | reference << 16 | mStencilTest.mMask << 0x18;
    p3[3] = 0xF0105;
    p3[4] = mStencilTest.mDepthFailOperation << 4 | mStencilTest.mDepthPassOperation << 8 | mStencilTest.mFailOperation;
    p3[5] = 0xF0106;
    bool isEnabled3 = mDepthTest.mIsEnabled;
    u8 function2 = mDepthTest.mFunction;
    s32 depthEnableBit = isEnabled3;
    nn::gr::RenderState* renderState = mDepthTest.mRenderState;
    if (isEnabled3) depthEnableBit = 1;
    s32 v5 = depthEnableBit | function2 << 4;
    u8 colorMask = renderState->mColorMask;
    s32 redWrite = colorMask & 1;
    s32 v7 = redWrite;
    if (v7 != 0) redWrite = 0x100;
    s32 v8 = v5 | redWrite;
    s32 greenWrite = colorMask & 2;
    s32 v9 = (((u32)(isEnabled3) < (u32)0) != 0);
    s32 v11 = greenWrite;
    if (v11 != 0) greenWrite = 0x200;
    s32 v12 = v8 | greenWrite;
    s32 blueWrite = colorMask & 4;
    s32 v14 = blueWrite;
    if (v14 != 0) blueWrite = 0x400;
    s32 alphaWrite = colorMask & 8;
    s32 v16 = blueWrite | v12;
    if (alphaWrite != 0) alphaWrite = 0x800;
    s32 v17 = v16 | alphaWrite;
    s32 isWriteEnabled = mDepthTest.mIsWriteEnabled;
    if (isWriteEnabled != 0) isWriteEnabled = 0x1000;
    p3[6] = isWriteEnabled | v17;
    p3[7] = 0xF0107;
    return mFrameBufferAccess.makeCommand(mWBuffer.makeCommand(&p3[8], false), addsFlush);
}

void sead::CalculateTask::detachCalcImpl()
{
    mCalcNode.detachAll();
}

void sead::CalculateTask::pauseCalc(bool isPaused)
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

void sead::MethodTreeNode::unlock()
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    if (!criticalSection) return;
    criticalSection->unlock();
}

void sead::MethodTreeNode::lock()
{
    sead::CriticalSection* criticalSection = mCriticalSection;
    if (!criticalSection) return;
    criticalSection->lock();
}

sead::TreeNode::TreeNode()
{
    mPrev = NULL;
    mNext = NULL;
    mChild = NULL;
    mParent = NULL;
}

void sead::TaskMgr::appendToList_(sead::ListImpl* list, sead::TaskBase* task)
{
    s32 nextTask;
    ((sead::CriticalSection*)this)->lock();
    sead::ListImpl* list2 = task->mList;
    if (list2) {
        task->mList = NULL;
        task->mListNode.erase();
        list2->mCount--;
    }
    sead::ListNode* next = list->mStartEnd.mNext;
    for (;;) {
        if ((s32)next == (s32)list) {
            sead::ListImpl* list3 = task->mList;
            if (list3) {
                task->mList = NULL;
                task->mListNode.erase();
                list3->mCount--;
            }
            task->mList = list;
            list->mStartEnd.insertFront(&task->mListNode);
            list->mCount++;
            ((sead::CriticalSection*)this)->unlock();
            return;
        }
        nextTask = field<s32>(next, 0x8);
        if (field<u8>(nextTask, 0x61) < task->mTag) break;
        next = next->mNext;
    }
    sead::ListImpl* list4 = task->mList;
    s32 taskList = field<s32>(nextTask, 0x40);
    if (list4) {
        task->mList = NULL;
        task->mListNode.erase();
        list4->mCount--;
    }
    task->mList = (sead::ListImpl*)taskList;
    ((sead::ListNode*)(nextTask + 0x34))->insertFront(&task->mListNode);
    field<s32>(taskList, 0x8)++;
    ((sead::CriticalSection*)this)->unlock();
}

void sead::CriticalSection::unlock()
{
    s32 lockState;
    s32 storeResult;
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            lockState = ldrex((s32)&mLock);
            storeResult = strex(-lockState, (s32)&mLock);
        } while (storeResult != 0);
        if (-lockState > 1) nn::os::arbitrateAddress(sAddressArbiter, &mLock, 0, 1);
    }
}

void sead::GraphicsContext::apply()
{
    s32 command;
    nngxGetCmdlistParameteri(0x208, &command);
    u32* command2 = (u32*)command;
    u32* commandEnd = mRenderState.makeCommand(command2, true);
    command = (s32)commandEnd;
    nngxMoveCommandbufferPointer((s32)((u8*)commandEnd + -(s32)command2) & ~3);
}

void sead::CriticalSection::lock()
{
    s32 storeResult;
    if (tls() != mLock.mOwner) {
        do {
            s32 lockState = ldrex((s32)&mLock);
            if (lockState <= 0) {
                clrex();
                mLock.enterImplWithoutBarrier();
                goto LF;
            }
            storeResult = strex(-lockState, (s32)&mLock);
        } while (storeResult != 0);
        mLock.mOwner = tls();
    }
LF:;
    mLock.mLockCount++;
}

void sead::CalculateTask::attachCalcImpl()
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

void sead::CalculateTask::attachDrawImpl()
{

}

void sead::CalculateTask::detachDrawImpl()
{

}

sead::MethodTreeNode* sead::CalculateTask::getMethodTreeNode(s32 methodType)
{
    return (u32)methodType > 1 ? NULL : &mCalcNode;
}

void sead::CalculateTask::calc()
{

}

void sead::CalculateTask::pauseDraw(bool isPaused)
{

}

sead::CalculateTask::CalculateTask(const sead::TaskConstructArg& arg, const char* name)
    : sead::TaskBase(arg, name), mCalcNode(NULL)
{
    mCalcNode.mName.mStringTop = (const char*)data_003A86FC;
    mCalcNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback = mCalcNode.mPauseFlagCallback;
    if (pauseFlagCallback) vcall<void>(pauseFlagCallback, 0x0, (s32)&mCalcNode, 3);
    mCalcNode.mPauseFlag = 3;
    mCalcNode.unlock();
    f32 x13 = data_003A86EC;
    f32 x14 = data_003A86F0;
    mCalcNode.lock();
    if (&mCalcNode.mDelegate) {
        mCalcNode.mDelegate.mObject = this;
        (f32&)mCalcNode.mDelegate.mFunction = x13;
        (f32&)mCalcNode.mDelegate.mFunctionAdjustment = x14;
        field<s32>(this, 0x98) = (s32)data_003DA970;
    }
    mCalcNode.unlock();
    if (name) mCalcNode.mName.mStringTop = name;
}

sead::CalculateTask::~CalculateTask()
{

}
