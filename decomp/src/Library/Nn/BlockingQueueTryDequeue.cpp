#include "Library/Nn/BlockingQueueTryDequeue.hpp"

#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool nn::os::BlockingQueue::tryDequeue_002298DC(s32* out)
{
    s32 lock[1];
    new (lock) nn::os::BarrierScopedLock(&mLock);
    if (mUsedNum <= 0) {
        (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
        return false;
    }
    *out = mBuffer[mFirst];
    mFirst = (u32)(mFirst + 1) % (u32)mCapacity;
    mUsedNum--;
    if (mWaitingEnqueueNum > 0) mNotFullSemaphore.release_00205E70(1);
    (((nn::os::BarrierScopedLock*)(nn::os::BarrierScopedLock*)lock))->~BarrierScopedLock();
    return true;
}
