#include "Library/Nn/BlockingQueue.hpp"

#include "Library/Nn/GxLowCommand.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::os::BlockingQueue::initialize(s32* buffer, s32 capacity)
{
    s32 v4;
    s32 v8;
    s32 v2;
    mBuffer = buffer;
    mCapacity = capacity;
    mFirst = 0;
    mUsedNum = 0;
    do {
        s32 v = ldrex((s32)&mWaitingDequeueNum);
        v2 = strex(0, (s32)&mWaitingDequeueNum);
    } while (v2 != 0);
    do {
        s32 v3 = ldrex((s32)&mWaitingEnqueueNum);
        v4 = strex(0, (s32)&mWaitingEnqueueNum);
    } while (v4 != 0);
    mNotEmptySemaphore.initialize(0);
    mNotFullSemaphore.initialize(0);
    do {
        s32 v7 = ldrex((s32)&mLock);
        v8 = strex(1, (s32)&mLock);
    } while (v8 != 0);
    mLock.mOwner = 0;
    mLock.mLockCount = 0;
}
