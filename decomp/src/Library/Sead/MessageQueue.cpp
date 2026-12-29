#include "Library/Sead/MessageQueue.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/ThreadMgrParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool sead::FileDevice::tryIsExistFile(bool* exists, const sead::SafeString& path)
{
    if (!mPermission || !exists) return false;
    return doIsExistFile_(exists, path);
}

void nn::os::ThreadLocalStorage::setValue(void* value)
{
    s32 slot = mSlot;
    if ((lsr(sTlsSlotUsedBits, slot) & 1) != 0) field<s32>(tls(), slot * 4) = (s32)value;
}

void sead::MessageQueue::allocate(s32 num, sead::Heap* heap)
{
    if (num <= 0) return;
    void* buffer = allocFromHeap(num << 2, heap, 4);
    mBuffer = (s32*)buffer;
    mMessageQueueInner.initialize((s32*)buffer, num);
}

sead::MessageQueue::MessageQueue()
{
    mBuffer = NULL;
    mMessageQueueInner.mNotEmptySemaphore.mCount = 0;
    mMessageQueueInner.mNotEmptySemaphore.mWaitingNum = 0;
    mMessageQueueInner.mNotFullSemaphore.mCount = 0;
    mMessageQueueInner.mNotFullSemaphore.mWaitingNum = 0;
    mMessageQueueInner.mLock.mLock = 0;
    mMessageQueueInner.mLock.mOwner = 0;
    mMessageQueueInner.mLock.mLockCount = -1;
    mMessageQueueInner.mWaitingDequeueNum = 0;
    mMessageQueueInner.mWaitingEnqueueNum = 0;
}

s32 nn::svc::GetThreadId(u32* threadId, nn::Handle thread)
{
    s32 id;
    s32 result = ::svc<0x37, 0x2>(id, thread.mValue);
    *threadId = id;
    return result;
}

bool nn::fnd::isLeapYear(s32 year)
{
    s32 v = (s32)(((s64)((u64)(u32)0x51EB851F * (u32)year)) >> 32);
    return ((year & 3) != 0 || (s32)(year + (((u32)v >> 5) * (-0x19) << 2)) == 0) && (s32)(year + (((u32)v >> 7) * (-0x19) << 4)) != 0 ? 0 : 1;
}
