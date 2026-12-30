#include "Library/Sead/FrameworkBase.hpp"

#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/CriticalSection.hpp"
#include "Library/Sead/DelegateThread.hpp"
#include "Library/Sead/FaderTaskBase.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/NullFaderTask.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/TaskState.hpp"
#include "Library/Sead/ThreadDelegate.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003A27B8;
extern s32 data_003A27BC;
extern u8 data_003DABB0[];

sead::Framework::Framework()
{
    mReservesReset = false;
    mResetParameter = NULL;
    mResetEvent.mSlots.mStartEnd.mNext = &mResetEvent.mSlots.mStartEnd;
    mResetEvent.mSlots.mCount = 0;
    mResetEvent.mSlots.mStartEnd.mPrev = &mResetEvent.mSlots.mStartEnd;
    mTaskMgr = NULL;
    mMethodTreeMgr = NULL;
    mMethodTreeMgrHeap = NULL;
}

sead::TaskMgr* sead::TaskMgr::create(const sead::TaskMgrInitializeArg& arg)
{
    void* taskMgr = newFromHeap(0x168, arg.mHeap, 4);
    if (!taskMgr) return (sead::TaskMgr*)taskMgr;
    new (taskMgr) sead::TaskMgr(arg);
    return (sead::TaskMgr*)taskMgr;
}

void sead::TaskMgr::createSystemObjects_()
{
    sead::TaskConstructArg taskConstructArg;
    sead::HeapArray heapArray;
    void* contextMgr;
    sead::Heap* heaps = mHeapArray.mHeaps[mHeapArray.mPrimaryHeapIndex];
    void* thread = newFromHeap(0x88, heaps, 4);
    void* p2 = thread;
    if (p2) {
        void* delegate = newFromHeap(16, heaps, 4);
        if (delegate) {
            s32 v3 = data_003A27BC;
            field<s32>(delegate, 0x8) = data_003A27B8;
            field<s32>(delegate, 0xC) = v3;
            field<s32>(delegate, 0x0) = (s32)data_003DABB0;
            field<s32>(delegate, 0x4) = (s32)this;
        }
        new (p2) sead::DelegateThread("Prepare Thread", (sead::ThreadDelegate*)delegate, heaps, 0x11, 0, 0x7FFFFFFF, mInitializeArg.mPrepareStackSize, 32);
        thread = p2;
    }
    mPrepareThread = (sead::DelegateThread*)thread;
    vcall<void>(thread, 0x14);
    heapArray.mPrimaryHeapIndex = 0;
    heapArray.mHeaps[0] = heaps;
    field<s32>(&heapArray, 0x10) = 0;
    taskConstructArg.mHeapArray = &heapArray;
    taskConstructArg.mTaskMgr = this;
    taskConstructArg.mParameter = NULL;
    void* nullFaderTask = newFromHeap(0x1DC, heaps, 4);
    if (nullFaderTask) new (nullFaderTask) sead::NullFaderTask(&taskConstructArg);
    mNullFaderTask = (sead::TaskBase*)nullFaderTask;
    field<s32>(nullFaderTask, 0x28) = (s32)"NullFader";
    mNullFaderTask->mState = cTaskState_Running;
    void* contextMgrMemory = newFromHeap(0x18, heaps, 4);
    if (!contextMgrMemory) {
        contextMgr = NULL;
    } else {
        s32 maxCreateQueueSize = mMaxCreateQueueSize;
        contextMgr = contextMgrMemory;
        field<s32>(contextMgrMemory, 0x4) = (s32)contextMgrMemory;
        field<s32>(contextMgrMemory, 0x8) = 0;
        field<s32>(contextMgrMemory, 0xC) = 0;
        field<s32>(contextMgrMemory, 0x0) = (s32)contextMgrMemory;
        field<s32>(contextMgrMemory, 0x10) = 0;
        field<s32>(contextMgrMemory, 0x14) = 0;
        if (maxCreateQueueSize > 0) {
            void* contexts = allocFromHeap(maxCreateQueueSize * 0x8C, heaps, 4);
            if (contexts) {
                field<s32>(contextMgr, 0xC) = (s32)contexts;
                if (maxCreateQueueSize - 1 > 0) {
                    s32 wordOffset = 0;
                    s32 remainingNum = maxCreateQueueSize - 1;
                    do {
                        remainingNum--;
                        field<s32>(contexts, wordOffset * 4) = (s32)((u8*)contexts + wordOffset * 4 + 0x8C);
                        wordOffset += 0x23;
                    } while (remainingNum != 0);
                }
                field<s32>(contexts, maxCreateQueueSize * 140 - 0x8C) = 0;
                field<s32>(contextMgr, 0x10) = (s32)contexts;
                field<s32>(contextMgr, 0x14) = maxCreateQueueSize;
            }
        }
    }
    mCreateContextMgr = (sead::TaskCreateContextMgr*)contextMgr;
}

// What the prepare thread does: prepares the first task that waits for it.
void sead::TaskMgr::prepare_()
{
    s32 previousHeap;
    s32 createContext;
    s32 nextNode;
    sead::TaskBase* taskBase = NULL;
    ((sead::CriticalSection*)this)->lock();
    sead::ListNode* next = mPrepareList.mStartEnd.mNext;
    if ((s32)next != (s32)&mPrepareList) taskBase = (sead::TaskBase*)field<s32>(next, 0x8);
    ((sead::CriticalSection*)this)->unlock();
    if (taskBase) {
        sead::Heap* heaps = taskBase->mHeapArray.mHeaps[taskBase->mHeapArray.mPrimaryHeapIndex];
        if (!heaps) {
            previousHeap = 1;
        } else {
            previousHeap = (s32)sHeapMgr->setCurrentHeap(heaps);
        }
        taskBase->prepare();
        sead::TaskCreateContextMgr* createContextMgr = mCreateContextMgr;
        if (createContextMgr->mContextList.mCount <= 0) {
            createContext = 0;
        } else {
            sead::ListNode* next2 = createContextMgr->mContextList.mStartEnd.mNext;
            if (!next2) goto L2C;
            createContext = (s32)((u8*)next2 + -0x84);
        }
        if (createContext != 0) {
            do {
                if ((u32)field<s32>(createContext, 0x0) == (u32)(s32)taskBase) goto L2D;
                nextNode = field<s32>(createContext, 0x88);
                if ((u32)nextNode == (u32)(s32)createContextMgr) break;
                createContext = nextNode - 0x84;
            } while (nextNode != 0x84);
        }
    L2C:;
        createContext = 0;
    L2D:;
        s32 sRootHeapNum2 = sRootHeapNum;
        for (s32 i = 0; sRootHeapNum2 > i; i++) {
            s32 heapPolicy = createContext + 0xC;
            if ((u32)sRootHeapNum2 > (u32)i) heapPolicy = heapPolicy + (i << 4);
            if (field<u8>(heapPolicy, 0xC) != 0) taskBase->adjustHeap(i, field<s32>(heapPolicy, 0x8));
            sRootHeapNum2 = sRootHeapNum;
        }
        changeTaskState_(taskBase, cTaskState_PrepareDone);
        sead::Heap* heap = (sead::Heap*)previousHeap;
        if (previousHeap != 1) sHeapMgr->setCurrentHeap(heap);
    }
    nn::os::Thread::yield();
}

sead::TaskMgr::TaskMgr(const sead::TaskMgrInitializeArg& arg)
    : mMethodTreeNode(NULL)
{
    mParentFramework = arg.mParentFramework;
    mPrepareThread = NULL;
    mNullFaderTask = NULL;
    mPrepareList.mStartEnd.mNext = &mPrepareList.mStartEnd;
    mPrepareList.mCount = 0;
    mPrepareList.mStartEnd.mPrev = &mPrepareList.mStartEnd;
    mUnusedList0.mStartEnd.mNext = &mUnusedList0.mStartEnd;
    mUnusedList0.mCount = 0;
    mUnusedList0.mStartEnd.mPrev = &mUnusedList0.mStartEnd;
    mActiveList.mStartEnd.mNext = &mActiveList.mStartEnd;
    mActiveList.mCount = 0;
    mActiveList.mStartEnd.mPrev = &mActiveList.mStartEnd;
    mUnusedList1.mStartEnd.mNext = &mUnusedList1.mStartEnd;
    mUnusedList1.mCount = 0;
    mUnusedList1.mStartEnd.mPrev = &mUnusedList1.mStartEnd;
    mUnusedList2.mStartEnd.mNext = &mUnusedList2.mStartEnd;
    mUnusedList2.mCount = 0;
    mUnusedList2.mStartEnd.mPrev = &mUnusedList2.mStartEnd;
    mDestroyableList.mStartEnd.mNext = &mDestroyableList.mStartEnd;
    mDestroyableList.mCount = 0;
    mDestroyableList.mStartEnd.mPrev = &mDestroyableList.mStartEnd;
    mHeapArray.mPrimaryHeapIndex = 0;
    field<s32>(this, 0x80) = 0;
    mMaxCreateQueueSize = arg.mCreateQueueSize;
    mInitializeArg = arg;
    mMethodTreeNode.mName.mStringTop = "";
    mRootTask = NULL;
    s32 i = 0;
    s32 sRootHeapNum2 = sRootHeapNum;
    if (sRootHeapNum2 > 0) {
        do {
            sead::Heap* heap = ::create(0, "sead::TaskMgr", (u32)sRootHeapNum > (u32)i ? sRootHeaps[i] : NULL, 1, false);
            s32 v6 = (s32)((u8*)this + i * 4);
            i++;
            field<s32>(v6, 0x70) = (s32)heap;
        } while (i < sRootHeapNum2);
    }
    createSystemObjects_();
    memcpy(&mRootTaskCreateArg, arg.mRootTaskCreateArg, 0x70);
    mRootTask = NULL;
    mRootTaskCreateArg.mTag = 1;
    mRootTaskCreateArg.mCreatedTask = &mRootTask;
    mRootTaskCreateArg.mFader = NULL;
    ((sead::CriticalSection*)this)->lock();
    sead::FaderTaskBase* fader = mRootTaskCreateArg.mFader;
    if (!fader) {
        requestCreateTask(mRootTaskCreateArg, NULL);
        ((sead::CriticalSection*)this)->unlock();
    } else {
        fader->requestCreateTask(mRootTaskCreateArg);
        ((sead::CriticalSection*)this)->unlock();
    }
}

void sead::Framework::createSystemTasks(sead::TaskBase* rootTask, sead::CreateSystemTaskArg* arg)
{

}

void sead::Framework::run(sead::Heap* heap, sead::TaskCreateArg* rootTaskCreateArg)
{
    sead::TaskMgrInitializeArg taskMgrInitializeArg;
    initRun_(heap);
    sead::Heap* heap2 = create(0, "sead::MethodTreeMgr", heap, 1, false);
    mMethodTreeMgr = createMethodTreeMgr_(heap2);
    vcall<void>(heap2, 0x10);
    mMethodTreeMgrHeap = heap2;
    taskMgrInitializeArg.mCreateQueueSize = 32;
    taskMgrInitializeArg.mParentFramework = this;
    taskMgrInitializeArg.mPrepareStackSize = 0x8000;
    taskMgrInitializeArg.mRootTaskCreateArg = rootTaskCreateArg;
    taskMgrInitializeArg.mHeap = heap;
    mTaskMgr = sead::TaskMgr::create(taskMgrInitializeArg);
    runImpl_();
}

void sead::Framework::initRun_(sead::Heap* heap)
{

}

void sead::Framework::runImpl_()
{

}
