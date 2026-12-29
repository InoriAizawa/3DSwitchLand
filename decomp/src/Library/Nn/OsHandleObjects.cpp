#include "Library/Nn/OsHandleObjects.hpp"

#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/SharedMemoryBlock.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::os::SharedMemoryBlock::attachAndMap(s32 handle, s32 size, s32 otherPermission, s32 permission)
{
    s32 v4;
    if (size << 0x14 != 0) return (s32)(s32)0xE0E01BF2;
    mHandle = handle;
    if (mAddress != 0) return 0x8A01BF9;
    s32 address = allocateAddress(size);
    if (address == 0) return (s32)(s32)0xD8601837;
    mIsReadOnly = 1 & ~((u32)permission >> 1);
    s32 result = ::svc<0x1f, 0xf>(v4, mHandle, address, permission, otherPermission);
    if ((result & (s32)0x80000000) >= 0) mIsMapped = true;
    return result;
}

nn::os::SharedMemoryBlock::~SharedMemoryBlock()
{
    s32 v4;
    finalize();
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, handle);
        mHandle = 0;
    }
}

void nn::os::LightSemaphore::acquire_001EFC8C()
{
    s32 isAcquired;
    s32 isWaitFailed;
    s32 v7;
    s32 isLeaveFailed;
    for (;;) {
        s32 count = ldrex((s32)this);
        if (count <= 0) {
            clrex();
            isAcquired = 0;
        } else {
            s32 isFailed = strex(count - 1, (s32)this);
            if (isFailed != 0) continue;
            isAcquired = 1;
        }
        set_cp15<7, 10, 0, 4>(0);
        if (isAcquired != 0) break;
        do {
            s32 waitingNum = ldrexh((s32)&mWaitingNum);
            isWaitFailed = strexh((s16)(waitingNum + 1), (s32)&mWaitingNum);
        } while (isWaitFailed != 0);
        s32 v6 = ::svc<0x22, 0x3f>(v7, sAddressArbiter, (s32)this, 1, 1, (s32)this, 0);
        do {
            s32 waitingNum2 = ldrexh((s32)&mWaitingNum);
            isLeaveFailed = strexh((s16)(waitingNum2 - 1), (s32)&mWaitingNum);
        } while (isLeaveFailed != 0);
    }
}

// The destructor of a static object with a table and a handle; nothing else in the game uses the object.
S_001EFD44* func_001EFD44(S_001EFD44* a0)
{
    s32 v2;
    s32 v4;
    a0->unk0 = (s32)data_003A20F4;
    if (a0->unk8 != 0) {
        s32 handle = a0->mHandle;
        if (handle != 0) {
            s32 v = svc<0x23, 0x1>(v2, handle);
            a0->mHandle = 0;
        }
        a0->unk8 = 0;
    }
    s32 handle2 = a0->mHandle;
    if (handle2 != 0) {
        s32 v3 = svc<0x23, 0x1>(v4, handle2);
        a0->mHandle = 0;
    }
    return a0;
}

nn::os::Mutex::~Mutex()
{
    s32 v2;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, handle);
        mHandle = 0;
    }
}

nn::os::Event::~Event()
{
    s32 v2;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, handle);
        mHandle = 0;
    }
}

nn::os::Thread::~Thread()
{
    s32 v4;
    join();
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, handle);
        mHandle = 0;
    }
}

void nn::os::SharedMemoryBlock::freeAddress()
{
    sMemoryBlockAddressSpace.free(this);
}

s32 nn::os::SharedMemoryBlock::allocateAddress(s32 size)
{
    return sMemoryBlockAddressSpace.allocate(this, size, 0x1000);
}

nn::os::Semaphore::~Semaphore()
{
    s32 v2;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, handle);
        mHandle = 0;
    }
}
