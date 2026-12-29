#include "Library/Sead/HeapMgr.hpp"

#include "Library/Sead/GraphicsContext.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/Thread.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "System/StaticInitializersNeedlePlant.hpp"
#include "Types.hpp"

void sead::Arena::initialize(sead::Arena* arena)
{
    sArena = arena;
    sead::Arena::initializeImpl_();
}

void sead::HeapMgr::initialize(u32 size)
{
    sArena = &sDefaultArena;
    sDefaultArena.initializeArena((s32)this);
    sead::Arena::initializeImpl_();
}

void* sead::HeapMgr::setAllocFailedCallback(void* callback)
{
    void* allocFailedCallback = mAllocFailedCallback;
    mAllocFailedCallback = callback;
    return allocFailedCallback;
}

void sead::GraphicsCtr::initialize()
{
    s32 newLockCount;
    void* currentThread = sThreadMgr->mThreadPtrTLS.getValue();
    if ((u32)mOwnerThread == (u32)(s32)currentThread) {
        s32 lockCount = mLockCount;
        if (lockCount > 0) {
            newLockCount = lockCount + 1;
            goto L17;
        }
    }
    mCriticalSection.lock();
    lockImpl_();
    newLockCount = 1;
    mOwnerThread = (s32)currentThread;
L17:;
    mLockCount = newLockCount;
    initializeImpl_();
    sead::GraphicsContext graphicsContext;
    graphicsContext.apply();
    sThreadMgr->mThreadPtrTLS.getValue();
    s32 remainingLockCount = mLockCount - 1;
    mLockCount = remainingLockCount;
    if (remainingLockCount == 0) {
        mOwnerThread = 0;
        unlockImpl_();
        mCriticalSection.unlock();
    }
}
