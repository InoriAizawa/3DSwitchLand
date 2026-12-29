#include "Library/Sead/Thread.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nw/DriverCommandProcess.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/MessageQueue.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Library/Sead/ThreadState.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::Thread::Thread(const sead::SafeString& name, sead::Heap* heap, s32 priority, s32 blockType, s32 quitMessage, s32 stackSize, s32 messageQueueSize)
{
    mName.mStringTop = name.mStringTop;
    mStackSize = stackSize;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mList = NULL;
    mCurrentHeap = NULL;
    mBlockType = blockType;
    mQuitMessage = quitMessage;
    mId = 0;
    mState = cThreadState_Initialized;
    mThreadInner = NULL;
    mPriority = priority;
    mStackTop = NULL;
    mListData = this;
    mMessageQueue.allocate(messageQueueSize, heap);
    mStackTop = allocFromHeap(stackSize, heap, 4);
    void* threadInner = newFromHeap(8, heap, 4);
    if (threadInner) {
        field<s32>(threadInner, 0x0) = 0;
        field<u8>(threadInner, 0x4) = 1;
    }
    mThreadInner = (nn::os::Thread*)threadInner;
    sead::ThreadMgr* sThreadMgr2 = sThreadMgr;
    if (sThreadMgr2) {
        sead::ListImpl* list = mList;
        if (list) {
            mList = NULL;
            mListNode.erase();
            list->mCount--;
        }
        mList = &sThreadMgr2->mList;
        sThreadMgr2->mList.mStartEnd.insertFront(&mListNode);
        sThreadMgr2->mList.mCount++;
    }
}

s32 nn::os::convertLibraryToSvcPriority(s32 priority)
{
    if ((u32)priority <= 32) return priority + 32;
    if ((u32)(priority + (s32)(s32)0xAEF62B00) <= 0x27) return priority + (s32)(s32)0xAEF62B18;
    s32 svcPriority = priority + (s32)(s32)0x93725B00;
    if ((u32)svcPriority > 64) svcPriority = -1;
    return svcPriority;
}

sead::Thread::~Thread()
{
    nn::Handle handle;
    s32 signaledIndex;
    s32 v11;
    s32 v15;
    sead::ThreadMgr* sThreadMgr2 = sThreadMgr;
    if (sThreadMgr2) {
        if (sThreadMgr2->mMainThread != this) {
            if (mList) {
                mList = NULL;
                mListNode.erase();
                sThreadMgr2->mList.mCount--;
            }
            ThreadState state = mState;
            if (state == cThreadState_Running) {
                quitAndWaitDoneSingleThread(false);
            } else if ((state == cThreadState_Quitting || state == cThreadState_Terminated) && state != cThreadState_Initialized && state != cThreadState_Released) {
                nn::os::Thread* threadInner = mThreadInner;
                handle.mValue = threadInner->mHandle;
                s32 waitResult = nn::svc::WaitSynchronizationN(&signaledIndex, &handle, 1, false, -1, -1);
                if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailedResult(waitResult);
                threadInner->mCanFinalize = true;
                mState = cThreadState_Released;
            }
            nn::os::Thread* threadInner2 = mThreadInner;
            threadInner2->join();
            s32 handle2 = threadInner2->mHandle;
            if (handle2 != 0) {
                s32 v10 = svc<0x23, 0x1>(v11, handle2);
                threadInner2->mHandle = 0;
            }
            nn::os::Thread* threadInner3 = mThreadInner;
            if (threadInner3) {
                threadInner3->join();
                s32 handle3 = threadInner3->mHandle;
                if (handle3 != 0) {
                    s32 v14 = svc<0x23, 0x1>(v15, handle3);
                    threadInner3->mHandle = 0;
                }
                operator delete(threadInner3);
            }
            deleteArray(mStackTop);
        }
        mMessageQueue.free();
    }
}

bool sead::Thread::sendMessage(s32 message, s32 blockType)
{
    if (message != 0) {
        ThreadState state = mState;
        if (state != cThreadState_Terminated && state != cThreadState_Released && mQuitMessage != message) return mMessageQueue.push(message, blockType);
    }
    return false;
}

bool sead::MessageQueue::push(s32 message, s32 blockType)
{
    if (blockType != 0) return mMessageQueueInner.tryEnqueue(message);
    mMessageQueueInner.enqueue(message);
    return true;
}

// Puts a message in front of all others.
bool sead::MessageQueue::jam(s32 message, s32 blockType)
{
    if (blockType != 0) return mMessageQueueInner.tryJam(message);
    mMessageQueueInner.jam(message);
    return true;
}

void sead::MessageQueue::free()
{
    mMessageQueueInner.finalize();
    s32* buffer = mBuffer;
    if (buffer) {
        deleteArray(buffer);
        mBuffer = NULL;
    }
}

sead::MessageQueue::~MessageQueue()
{
    mMessageQueueInner.finalize();
    s32* buffer = mBuffer;
    if (buffer) {
        deleteArray(buffer);
        mBuffer = NULL;
    }
    mMessageQueueInner.finalize();
}

void sead::Thread::setPriority(s32 priority)
{
    s32 result;
    s32 v6;
    s32 v4;
    ThreadState state = mState;
    mPriority = priority;
    if (state != cThreadState_Initialized && state != cThreadState_Released) {
        if ((s32)sThreadMgr->mThreadPtrTLS.getValue() != (s32)this) {
            nn::os::Thread* threadInner = mThreadInner;
            s32 svcPriority = nn::os::convertLibraryToSvcPriority(priority);
            result = svc<0xc, 0x3>(v4, threadInner->mHandle, svcPriority);
            if ((s32)((u32)result >> 0x1F) == 0) return;
        } else {
            s32 value2 = cCurrentThread_003A2120.mValue;
            result = svc<0xc, 0x3>(v6, value2, nn::os::convertLibraryToSvcPriority(priority));
            if ((s32)((u32)result >> 0x1F) == 0) return;
        }
        nn::err::handleFailedResult(result);
    }
}

s32 sead::Thread::threadFunc_(sead::Thread* thread, s32 a1, s32 a2, s32 a3)
{
    u32 threadId;
    threadId = a3;
    sThreadMgr->mThreadPtrTLS.setValue(thread);
    s32 result = nn::svc::GetThreadId(&threadId, cCurrentThread_003A2120);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
    thread->mId = threadId;
    thread->mState = cThreadState_Running;
    thread->run_();
    thread->mState = cThreadState_Terminated;
    return thread->mState;
}

void sead::Thread::quitAndDestroySingleThread(bool isJam)
{
    quitAndWaitDoneSingleThread(isJam);
}

void sead::Thread::quitAndWaitDoneSingleThread(bool isJam)
{
    quit(isJam);
    waitDone();
}

void sead::Thread::quit(bool isJam)
{
    ThreadState state = mState;
    if (state != cThreadState_Terminated && state != cThreadState_Released) {
        s32 quitMessage = mQuitMessage;
        if (!isJam) {
            mMessageQueue.push(quitMessage, 0);
        } else {
            mMessageQueue.jam(quitMessage, 0);
        }
        state = mState;
        if (state == cThreadState_Running) {
            mState = cThreadState_Quitting;
            state = mState;
        }
    }
}

// Hands every message to calc_ until the one that ends the thread comes.
void sead::Thread::run_()
{
    for (;;) {
        s32 message = mMessageQueue.pop(mBlockType);
        if (mQuitMessage == message) break;
        calc_(message);
    }
}

bool sead::Thread::start()
{
    u32 threadId;
    s32 parameter[2];
    nn::os::ThreadArgumentInfo threadArgumentInfo;
    if (mState == cThreadState_Initialized) {
        nn::os::Thread* threadInner = mThreadInner;
        field<s32>(parameter, 0x0) = (s32)this;
        s32 priority = mPriority;
        threadArgumentInfo.mSize = 4;
        threadArgumentInfo.mCopy = (void*)&nn::os::copyThreadParameter;
        threadArgumentInfo.mDestroy = (void*)&nn::os::destroyThreadParameter;
        threadArgumentInfo.mInvoke = (void*)&nn::os::invokeThreadFunction;
        s32 result = nn::os::startThread(threadInner, &threadArgumentInfo, (void*)&sead::Thread::threadFunc_, parameter, (s32)((u8*)mStackTop + mStackSize), priority, -2, false);
        if ((result & 0x7E00000) != 0x600000 && (s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
        if ((result & (s32)0x80000000) >= 0) {
            s32 threadIdResult = nn::svc::GetThreadId(&threadId, *(nn::Handle*)mThreadInner->mHandle);
            if ((s32)((u32)threadIdResult >> 0x1F) != 0) nn::err::handleFailedResult(threadIdResult);
            ThreadState state = mState;
            mId = threadId;
            if (state == cThreadState_Initialized) mState = cThreadState_Running;
            return true;
        }
    }
    return false;
}

void sead::Thread::destroy()
{
    waitDone();
}

void sead::Thread::waitDone()
{
    nn::Handle handle;
    s32 signaledIndex[2];
    ThreadState state = mState;
    if (state != cThreadState_Initialized && state != cThreadState_Released) {
        nn::os::Thread* threadInner = mThreadInner;
        handle.mValue = threadInner->mHandle;
        s32 waitResult = nn::svc::WaitSynchronizationN((s32*)signaledIndex, &handle, 1, false, -1, -1);
        if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailedResult(waitResult);
        threadInner->mCanFinalize = true;
        mState = cThreadState_Released;
        state = mState;
    }
}

s32 sead::Thread::getStackSize()
{
    return mStackSize;
}

bool nn::os::BlockingQueue::tryEnqueue(s32 data)
{
    s32 lock[1];
    new (lock) nn::os::ScopedLock(&mLock);
    s32 usedNum = mUsedNum;
    s32 capacity = mCapacity;
    if ((u32)capacity <= (u32)usedNum) {
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
        return false;
    }
    mBuffer[(u32)(usedNum + mFirst) % (u32)capacity] = data;
    mUsedNum++;
    if (mWaitingDequeueNum > 0) mNotEmptySemaphore.release(1);
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    return true;
}

void nn::os::BlockingQueue::jam(s32 data)
{
    s32 lock[1];
    s32 storeResult;
    s32 v14;
    do {
        s32 waitingNum = ldrex((s32)&mWaitingEnqueueNum);
        storeResult = strex(waitingNum + 1, (s32)&mWaitingEnqueueNum);
    } while (storeResult != 0);
    for (;;) {
        new (lock) nn::os::ScopedLock(&mLock);
        if ((u32)mCapacity > (u32)mUsedNum) break;
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
        mNotFullSemaphore.acquire();
    }
    s32 capacity = mCapacity;
    s32 first = (u32)(mFirst + capacity - 1) % (u32)capacity;
    mFirst = first;
    mBuffer[first] = data;
    mUsedNum++;
    if (mWaitingDequeueNum > 0) mNotEmptySemaphore.release(1);
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    do {
        s32 v13 = ldrex((s32)&mWaitingEnqueueNum);
        v14 = strex(v13 - 1, (s32)&mWaitingEnqueueNum);
    } while (v14 != 0);
}

bool nn::os::BlockingQueue::tryJam(s32 data)
{
    s32 lock[1];
    new (lock) nn::os::ScopedLock(&mLock);
    s32 capacity = mCapacity;
    if ((u32)capacity <= (u32)mUsedNum) {
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
        return false;
    }
    s32 first = (u32)(mFirst + capacity - 1) % (u32)capacity;
    mFirst = first;
    mBuffer[first] = data;
    mUsedNum++;
    if (mWaitingDequeueNum > 0) mNotEmptySemaphore.release(1);
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    return true;
}

void nw::snd::internal::TaskManager::cancelWait()
{
    mIsWaitCanceled = true;
    mQueue.enqueue(0);
}

void nn::os::BlockingQueue::enqueue(s32 data)
{
    s32 lock[1];
    s32 storeResult;
    s32 v13;
    s32 usedNum;
    do {
        s32 waitingNum = ldrex((s32)&mWaitingEnqueueNum);
        storeResult = strex(waitingNum + 1, (s32)&mWaitingEnqueueNum);
    } while (storeResult != 0);
    for (;;) {
        new (lock) nn::os::ScopedLock(&mLock);
        usedNum = mUsedNum;
        if ((u32)mCapacity > (u32)usedNum) break;
        (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
        mNotFullSemaphore.acquire();
    }
    mBuffer[(u32)(mFirst + usedNum) % (u32)mCapacity] = data;
    mUsedNum++;
    if (mWaitingDequeueNum > 0) mNotEmptySemaphore.release(1);
    (((nn::os::ScopedLock*)(nn::os::ScopedLock*)lock))->~ScopedLock();
    do {
        s32 v12 = ldrex((s32)&mWaitingEnqueueNum);
        v13 = strex(v12 - 1, (s32)&mWaitingEnqueueNum);
    } while (v13 != 0);
}

nn::os::BlockingQueue::~BlockingQueue()
{
    mLock.mLockCount = -1;
}
