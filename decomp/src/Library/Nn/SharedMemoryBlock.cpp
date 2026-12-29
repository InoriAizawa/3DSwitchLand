#include "Library/Nn/SharedMemoryBlock.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::os::CriticalSection::enterImpl()
{
    s32 isStoreFailed;
    s32 isLocked;
    s32 v5;
    s32 lockValue;
    for (;;) {
        if (mLock > 0) {
            for (;;) {
                lockValue = ldrex((s32)this);
                if (lockValue <= 0) break;
                isStoreFailed = strex(-lockValue, (s32)this);
                if (isStoreFailed != 0) continue;
                isLocked = 1;
            L10:;
                set_cp15<7, 10, 0, 4>(0);
                if (isLocked != 0) goto L12_1;
                goto L15;
            }
            clrex();
            isLocked = 0;
            goto L10;
        }
    L15:;
        s32 result = ::svc<0x22, 0x3f>(v5, sAddressArbiter, (s32)this, 2, 0, (s32)this, 0);
    }
L12_1:;
    mOwner = tls();
}

void nn::os::SharedMemoryBlock::finalize()
{
    s32 v2;
    s32 v5;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 address = mAddress;
        if (address != 0) {
            if (!mIsMapped) {
                mAddress = 0;
                mSize = 0;
            } else {
                s32 result = ::svc<0x20, 0x3>(v2, handle, address);
                freeAddress();
                handle = mHandle;
                if (handle == 0) return;
            }
        }
        handle = ::svc<0x23, 0x1>(v5, handle);
        mHandle = 0;
    }
}

void nn::os::SharedMemoryBlock::finalizeMapped()
{
    s32 v2;
    s32 v7;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 address = mAddress;
        if (address != 0) {
            if (!mIsMapped) {
                mAddress = 0;
                mSize = 0;
            } else {
                s32 result = ::svc<0x20, 0x3>(v2, handle, address);
                if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailedResult(result);
                sMemoryBlockAddressSpace.free(this);
                handle = mHandle;
                if (handle == 0) return;
            }
        }
        handle = ::svc<0x23, 0x1>(v7, handle);
        mHandle = 0;
    }
}

void nn::os::AddressSpaceManager::free(nn::os::SharedMemoryBlock* block)
{
    s32 isStoreFailed;
    s32 lockValue2;
    s32 isStoreFailed2;
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 lockValue = ldrex((s32)&mLock);
            if (lockValue <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            isStoreFailed = strex(-lockValue, (s32)&mLock);
        } while (isStoreFailed != 0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImplWithoutBarrier();
        }
    }
    mLock.mLockCount++;
    if (block->mPrev == block) {
        mBlocks = NULL;
    } else {
        nn::os::SharedMemoryBlock* blocks = mBlocks;
        if (blocks == block) mBlocks = blocks->mNext;
        block->mNext->mPrev = block->mPrev;
        block->mPrev->mNext = block->mNext;
    }
    block->mNext = NULL;
    block->mPrev = NULL;
    block->mAddress = 0;
    block->mSize = 0;
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            lockValue2 = ldrex((s32)&mLock);
            isStoreFailed2 = strex(-lockValue2, (s32)&mLock);
        } while (isStoreFailed2 != 0);
        if (-lockValue2 > 1) nn::os::arbitrateAddress(sAddressArbiter, &mLock, 0, 1);
    }
}

s32 nn::fs::getFileSize(s64* outSize, void* file)
{
    if (outSize && file) return vcall<s32>(file, 0x8, (s32)outSize);
    return (s32)(s32)0xE0E046BC;
}
