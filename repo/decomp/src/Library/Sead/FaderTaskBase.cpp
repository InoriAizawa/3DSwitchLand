#include "Library/Sead/FaderTaskBaseParts.hpp"

#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/FaderEvent.hpp"
#include "Library/Sead/FaderMode.hpp"
#include "Library/Sead/FaderState.hpp"
#include "Library/Sead/FaderTaskBase.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/TaskEvent.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

extern s32 data_003A8700;
extern s32 data_003A8704;
extern s32 data_003A8708;
extern s32 data_003A870C;
extern s32 data_003A8710;
extern s32 data_003A8714;
extern u8 data_003DA97C[];
extern u8 data_003DAB80[];
extern u8 data_003DAC60[];

void sead::FaderTaskBase::onFadeEvent(const FaderEvent& event)
{

}

void sead::FaderTaskBase::onTaskCreated_(sead::TaskBase* task)
{
    mNextTask = task;
    task->mFlags |= 1;
    FaderMode mode = mMode;
    if (mode == cFaderMode_Create || mode == cFaderMode_DestroyAndCreate || mode == cFaderMode_PauseAndCreate) mIsTaskReady = true;
}

void sead::FaderTaskBase::attachCalcImpl()
{
    mTaskMgr->mMethodTreeNode.pushBackChild(&mCalcCoreNode);
    attachMethod_(1, &mMethodTreeNode);
    mMethodTreeNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback = mMethodTreeNode.mPauseFlagCallback;
    if (pauseFlagCallback) vcall<void>(pauseFlagCallback, 0x0, (s32)&mMethodTreeNode, 0);
    mMethodTreeNode.mPauseFlag = 0;
    mMethodTreeNode.unlock();
}

void sead::FaderTaskBase::detachCalcImpl()
{
    mMethodTreeNode.detachAll();
}

bool sead::FaderTaskBase::requestCreateTask(const sead::TaskCreateArg& arg)
{
    sead::TaskMgr* taskMgr = mTaskMgr;
    taskMgr->mCriticalSection.lock();
    if (mState == cFaderState_None) {
        mMode = cFaderMode_Create;
        memcpy(&mCreateArg, &arg, 0x70);
        sead::TaskMgr* taskMgr2 = mTaskMgr;
        taskMgr2->mCriticalSection.lock();
        if (mMode == cFaderMode_DestroyAndCreate) {
            mTaskMgr->destroyTaskSync(mCreatedTask);
            mCreatedTask = NULL;
        }
        s32 isRequested = mTaskMgr->requestCreateTask(mCreateArg, &mCreatedSlot);
        taskMgr2->mCriticalSection.unlock();
        if (isRequested != 0) {
            mCreatedTask = NULL;
            mFrame = mFadeOutEndFrame;
            mState = cFaderState_Wait;
            mIsTaskReady = false;
            mFadeRate = 1.0f;
            attachCalcAndDraw();
            taskMgr->mCriticalSection.unlock();
            return true;
        }
    }
    taskMgr->mCriticalSection.unlock();
    return false;
}

sead::MethodTreeNode* sead::FaderTaskBase::getMethodTreeNode(s32 methodType)
{
    return methodType == 0 || methodType == 1 ? &mMethodTreeNode : NULL;
}

void sead::FaderTaskBase::calcFade()
{
    s32 event[2];
    FaderState state = mState;
    if (state != cFaderState_None) {
        if (state == cFaderState_FadeOut) {
            s32 fadeOutEndFrame = mFadeOutEndFrame;
            s32 frame = mFrame;
            mFadeRate = fadeOutEndFrame <= 0 ? 0.0f : (f32)mFrame / (f32)fadeOutEndFrame;
            if (frame == 0) {
                field<s32>(event, 0x0) = 2;
                onFadeEvent(*(FaderEvent*)event);
            }
            updateFade();
        } else if (state == cFaderState_Wait) {
            updateFade();
            mFadeRate = 1.0f;
        } else {
            if (state != cFaderState_FadeIn) return;
            updateFade();
            s32 waitEndFrame = mWaitEndFrame;
            s32 fadeInEndFrame = mFadeInEndFrame;
            if (fadeInEndFrame != waitEndFrame) mFadeRate = 1.0f - (f32)(mFrame - waitEndFrame) / (f32)(fadeInEndFrame - waitEndFrame);
        }
        mFrame++;
    }
}

void sead::FaderTaskBase::enter()
{
    mState = cFaderState_None;
    detachCalcImpl();
    detachDrawImpl();
}

void sead::FaderTaskBase::updateFade()
{

}

void sead::FaderTaskBase::calcCore_()
{
    sead::TaskEvent event;
    FaderEvent fadeInEvent;
    s32 fadeOutEvent[3];
    sead::TaskEvent taskEvent;
    sead::TaskBase* parentTask;
    sead::TaskBase* nextTask5;
    FaderState state = mState;
    if (state == cFaderState_FadeOut) {
        s32 fadeOutEndFrame = mFadeOutEndFrame;
        if (mFrame > fadeOutEndFrame) {
            mFrame = fadeOutEndFrame;
            sead::TaskMgr* taskMgr = mTaskMgr;
            if (taskMgr->mCriticalSection.tryLock()) {
                field<s32>(fadeOutEvent, 0x0) = 3;
                onFadeEvent(*(FaderEvent*)fadeOutEvent);
                mState = cFaderState_Wait;
                FaderMode mode = mMode;
                if (mode == cFaderMode_DestroyAndCreate) {
                    sead::TaskMgr* taskMgr2 = mTaskMgr;
                    taskMgr2->mCriticalSection.lock();
                    if (mMode == cFaderMode_DestroyAndCreate) {
                        mTaskMgr->destroyTaskSync(mCreatedTask);
                        mCreatedTask = NULL;
                    }
                    mTaskMgr->requestCreateTask(mCreateArg, &mCreatedSlot);
                    taskMgr2->mCriticalSection.unlock();
                } else if (mode == cFaderMode_Switch) {
                    sead::TaskBase* createdTask = mCreatedTask;
                    createdTask->pauseCalc(true);
                    sead::TaskBase* createdTask2 = mCreatedTask;
                    createdTask2->pauseDraw(true);
                    sead::TaskBase* nextTask = mNextTask;
                    nextTask->pauseCalc(false);
                    sead::TaskBase* nextTask2 = mNextTask;
                    nextTask2->pauseDraw(false);
                    field<s32>(&event, 0x0) = (s32)data_003DAC60;
                    event.mId = 1;
                    sead::TaskBase* createdTask3 = mCreatedTask;
                    createdTask3->onEvent(event);
                    field<s32>(&event, 0x0) = (s32)data_003DAC60;
                    event.mId = 2;
                    sead::TaskBase* nextTask3 = mNextTask;
                    nextTask3->onEvent(event);
                    mIsTaskReady = true;
                } else if (mode == cFaderMode_PauseAndCreate) {
                    sead::TaskBase* createdTask4 = mCreatedTask;
                    createdTask4->pauseCalc(true);
                    sead::TaskBase* createdTask5 = mCreatedTask;
                    createdTask5->pauseDraw(true);
                } else if (mode == cFaderMode_DestroyAndReturn) {
                    sead::TaskBase* createdTask6 = mCreatedTask;
                    sead::TreeNode* parent = createdTask6->mTreeNode.mParent;
                    if (parent) parentTask = (sead::TaskBase*)field<s32>(parent, 0x10);
                    sead::TaskBase* nextTask4 = mNextTask;
                    if (!parent) parentTask = NULL;
                    sead::TaskMgr* taskMgr3 = mTaskMgr;
                    if (!nextTask4) {
                        taskMgr3->destroyTaskSync(createdTask6);
                    } else {
                        taskMgr3->destroyTaskSync(createdTask6);
                        if (mNextTask != parentTask) {
                            do {
                                mTaskMgr->destroyTaskSync(parentTask);
                                sead::TreeNode* parent2 = parentTask->mTreeNode.mParent;
                                if (parent2) parentTask = (sead::TaskBase*)field<s32>(parent2, 0x10);
                                nextTask5 = mNextTask;
                                if (!parent2) parentTask = NULL;
                            } while (nextTask5 != parentTask);
                        }
                    }
                    parentTask->pauseCalc(false);
                    parentTask->pauseDraw(false);
                    field<s32>(&taskEvent, 0x0) = (s32)data_003DAC60;
                    taskEvent.mId = 0;
                    parentTask->onEvent(taskEvent);
                    mIsTaskReady = true;
                }
                taskMgr->mCriticalSection.unlock();
            }
        }
    } else if (state == cFaderState_Wait) {
        s32 waitEndFrame = mWaitEndFrame;
        if (mFrame > waitEndFrame) {
            mFrame = waitEndFrame;
            if (mIsTaskReady) {
                if (mMode == cFaderMode_DestroyAndCreate) {
                    field<s32>(&event, 0x0) = (s32)data_003DAC60;
                    event.mId = 4;
                    sead::TaskBase* nextTask6 = mNextTask;
                    nextTask6->onEvent(event);
                }
                fadeInEvent = cFaderEvent_FadeInStart;
                onFadeEvent(fadeInEvent);
                mState = cFaderState_FadeIn;
                return;
            }
            mFrame = mFadeOutEndFrame;
        }
    } else if (state == cFaderState_FadeIn && mFrame > mFadeInEndFrame) {
        field<s32>(&event, 0x4) = 1;
        onFadeEvent(*(FaderEvent*)&event.mId);
        mFrame = mFadeInEndFrame;
        mState = cFaderState_None;
        detachCalcImpl();
        detachDrawImpl();
        sead::TaskBase* createdTask7 = mCreatedTask;
        if (createdTask7) createdTask7->mFlags &= ~1;
        sead::TaskBase* nextTask7 = mNextTask;
        if (nextTask7) nextTask7->mFlags &= ~1;
    }
}

void sead::FaderTaskBase::pauseCalc(bool isPaused)
{
    s32 pauseFlag;
    sead::PauseFlagCallback* pauseFlagCallback;
    if (!isPaused) {
        pauseFlag = 0;
        mMethodTreeNode.lock();
        pauseFlagCallback = mMethodTreeNode.mPauseFlagCallback;
        if (!pauseFlagCallback) goto L16;
    } else {
        pauseFlag = 1;
        mMethodTreeNode.lock();
        pauseFlagCallback = mMethodTreeNode.mPauseFlagCallback;
        if (!pauseFlagCallback) goto L16;
    }
    vcall<void>(pauseFlagCallback, 0x0, (s32)&mMethodTreeNode, pauseFlag);
L16:;
    mMethodTreeNode.mPauseFlag = pauseFlag;
    mMethodTreeNode.unlock();
}

sead::FaderTaskBase::FaderTaskBase(sead::TaskConstructArg* arg, const char* name)
    : sead::TaskBase(*arg, name), mMethodTreeNode(NULL), mCalcCoreNode(NULL)
{
    mMode = cFaderMode_None;
    mNextTask = NULL;
    s32 createdFunction = data_003A8700;
    s32 createdAdjustment = data_003A8704;
    mCreatedSlot.mListNode.mPrev = NULL;
    mCreatedSlot.mListNode.mNext = NULL;
    mCreatedSlot.mListData = &mCreatedSlot;
    mCreatedSlot.mList = NULL;
    s32* delegate = &mCreatedSlot.mDelegateBuffer[0];
    mCreatedSlot.mDelegate = NULL;
    mCreatedSlot.mIsConnected = false;
    if (!mCreatedSlot.mDelegateBuffer) {
        delegate = NULL;
    } else {
        *delegate = (s32)data_003DAB80;
        delegate[1] = (s32)this;
        delegate[2] = createdFunction;
        delegate[3] = createdAdjustment;
    }
    mCreatedSlot.mDelegate = delegate;
    mState = cFaderState_None;
    mCreatedTask = NULL;
    mFrame = 0;
    mFadeOutEndFrame = 0x1E;
    mWaitEndFrame = 0x1F;
    mFadeInEndFrame = 0x3D;
    mIsTaskReady = false;
    mFadeRate = 0.0f;
    mMethodTreeNode.mName.mStringTop = name;
    mMethodTreeNode.lock();
    sead::PauseFlagCallback* pauseFlagCallback = mMethodTreeNode.mPauseFlagCallback;
    if (pauseFlagCallback) vcall<void>(pauseFlagCallback, 0x0, (s32)&mMethodTreeNode, 3);
    mMethodTreeNode.mPauseFlag = 3;
    mMethodTreeNode.unlock();
    s32 calcAdjustment = data_003A870C;
    s32 calcFunction = data_003A8708;
    mMethodTreeNode.lock();
    if (&mMethodTreeNode.mDelegate) {
        field<s32>(this, 0x150) = (s32)data_003DA97C;
        mMethodTreeNode.mDelegate.mFunctionAdjustment = calcAdjustment;
        mMethodTreeNode.mDelegate.mObject = this;
        mMethodTreeNode.mDelegate.mFunction = calcFunction;
    }
    mMethodTreeNode.unlock();
    if (name) mMethodTreeNode.mName.mStringTop = name;
    s32 calcCoreFunction = data_003A8710;
    s32 calcCoreAdjustment = data_003A8714;
    mCalcCoreNode.lock();
    if (&mCalcCoreNode.mDelegate) {
        field<s32>(this, 0x1A0) = (s32)data_003DA97C;
        mCalcCoreNode.mDelegate.mFunctionAdjustment = calcCoreAdjustment;
        mCalcCoreNode.mDelegate.mObject = this;
        mCalcCoreNode.mDelegate.mFunction = calcCoreFunction;
    }
    mCalcCoreNode.unlock();
    mCalcCoreNode.mName.mStringTop = "calcCore_";
}

sead::FaderTaskBase::~FaderTaskBase()
{
}
