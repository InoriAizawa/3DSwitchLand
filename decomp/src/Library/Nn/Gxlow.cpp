#include "Library/Nn/Gxlow.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/FileLoadState.hpp"
#include "Library/Nn/AppletCommands.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/CecMessageSize.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/FndExpHeap.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowCommands.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Resource/ArchiveFileEntry.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/Resource.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sead/Thread.hpp"
#include "Library/Sead/ThreadMgr.hpp"
#include "Library/Sead/sead__ArchiveRes.hpp"
#include "Raw.hpp"
#include "Scene/FileLoader.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"
#include <stdarg.h>

s32 vsnprintf(const char* buffer, u32 size, const char* format, va_list args)
{
    const char* out[2] = { buffer, size != 0 ? buffer + size - 1 : buffer };   // where the next one goes, and the end
    s32 length = _printf_char_common(format, out, args, (void*)&_snputc);
    if (size != 0) putCharToBuffer(0, out);
    return length;
}

sead::ArchiveRes* al::FileLoader::loadArchive(const sead::SafeString& path, sead::FileDevice* device)
{
    sead::ResourceLoadArg resourceLoadArg;
    sead::FileDevice* fileDevice = device;
    al::ArchiveEntry* archiveEntry = mArchiveEntries->find(path);
    if (!archiveEntry) {
        if (sThreadMgr->isMainThread()) {
            resourceLoadArg.mInstanceHeap = NULL;
            new (&resourceLoadArg) sead::SafeString(&cEmptyString[0]);
            resourceLoadArg.mLoadDataHeap = NULL;
            resourceLoadArg.mInstanceAlignment = 32;
            resourceLoadArg.mLoadDataAlignment = 0;
            resourceLoadArg.mLoadDataBuffer = NULL;
            resourceLoadArg.mLoadDataBufferSize = 0;
            field<s32>(&resourceLoadArg, 0x20) = 0;
            resourceLoadArg.mDevice = NULL;
            resourceLoadArg.mDivSize = 0;
            if (!fileDevice) fileDevice = mFileDevice;
            resourceLoadArg.mDevice = fileDevice;
            resourceLoadArg.mPath.mStringTop = path.mStringTop;
            sead::Resource* resource = sResourceMgr->tryLoad(resourceLoadArg, "narc", NULL);
            sead::ArchiveRes* archiveRes = sead::DynamicCast<sead::ArchiveRes>(resource);
            return archiveRes;
        }
        sead::Heap* current = sead::Heap::getCurrent();
        sead::FileDevice* fileDevice2 = fileDevice;
        if (!fileDevice2) fileDevice2 = mFileDevice;
        al::ArchiveEntryList* archiveEntries = mArchiveEntries;
        if (!fileDevice2) fileDevice2 = mFileDevice;
        archiveEntry = archiveEntries->add(path, current, fileDevice2);
        mThread->request(archiveEntry);
    } else if (archiveEntry->mState == cFileLoadState_Done) {
        return archiveEntry->getResource();
    }
    archiveEntry->waitLoadDone();
    return archiveEntry->getResource();
}

void* nn::fnd::ExpHeapHead::alloc(u32 size, s32 alignment)
{
    nn::fnd::ExpMemBlock* expMemBlock;
    s32 direction;
    s32 v6;
    nn::fnd::ExpMemBlock* expMemBlock2;
    nn::fnd::ExpHeapInfo* expHeapInfo;
    if ((s32)size == 0) size = 1;
    s32 alignedSize = (s32)size + 3 & ~3;
    void* memory = NULL;
    s32 isFirstFit = 1 & ~mInfo.mFeature;
    if (alignment < 0) {
        nn::fnd::ExpMemBlock* freeTail = mInfo.mFreeTail;
        expMemBlock = NULL;
        u32 bestTailSize = -1;
        expMemBlock2 = expMemBlock;
        if (!freeTail) return memory;
        do {
            u32 size2 = freeTail->mSize;
            s32 blockAddress = (s32)((u8*)freeTail + size2 - alignedSize + 0x10) & ~(-alignment - 1);
            if (blockAddress - (s32)((u8*)freeTail + 0x10) >= 0 && size2 < bestTailSize) {
                expMemBlock = freeTail;
                bestTailSize = size2;
                expMemBlock2 = (nn::fnd::ExpMemBlock*)blockAddress;
                if (isFirstFit != 0 || (s32)bestTailSize == alignedSize) break;
            }
            freeTail = freeTail->mPrev;
        } while (freeTail);
        if (!expMemBlock) return memory;
        direction = 1;
        v6 = alignedSize;
        expHeapInfo = &mInfo;
    } else {
        expMemBlock = NULL;
        nn::fnd::ExpMemBlock* freeHead = mInfo.mFreeHead;
        u32 bestHeadSize = -1;
        nn::fnd::ExpMemBlock* expMemBlock3 = expMemBlock;
        if (!freeHead) return memory;
        do {
            s32 alignedAddress = (s32)((u8*)freeHead + alignment + 0xF) & ~(alignment - 1);
            u32 size3 = freeHead->mSize;
            if (size3 >= (u32)(alignedAddress - (s32)((u8*)freeHead + 0x10) + alignedSize) && size3 < bestHeadSize) {
                expMemBlock = freeHead;
                bestHeadSize = size3;
                expMemBlock3 = (nn::fnd::ExpMemBlock*)alignedAddress;
                if (isFirstFit != 0 || (s32)bestHeadSize == alignedSize) break;
            }
            freeHead = freeHead->mNext;
        } while (freeHead);
        if (!expMemBlock) return memory;
        direction = 0;
        v6 = alignedSize;
        expMemBlock2 = expMemBlock3;
        expHeapInfo = &mInfo;
    }
    memory = nn::fnd::ExpHeapInfo::allocUsedBlockFromFreeBlock(expHeapInfo, expMemBlock, expMemBlock2, v6, direction);
    return memory;
}

u16 nn::fnd::ExpHeapHead::setGroupId(s32 groupId)
{
    u16 groupId2 = mInfo.mGroupId;
    mInfo.mGroupId = groupId;
    return groupId2;
}

s32 nn::fnd::ExpHeapHead::setAllocMode(s32 mode)
{
    u16 feature = mInfo.mFeature;
    mInfo.mFeature = mode & 1 | (u16)(feature & ~1);
    return feature & 1;
}

bool nn::fnd::ExpHeapHead::useMarginOfAlignment(bool isUsed)
{
    bool usesMarginOfAlignment = mInfo.mUsesMarginOfAlignment;
    mInfo.mUsesMarginOfAlignment = isUsed;
    return usesMarginOfAlignment;
}

void nn::gxlow::readHwRegs(u32 address, void* data, u32 size)
{
    nn::gxlow::ipcReadHwRegs(nn::gxlow::getSession(), address, data, size);
}

s32 nn::gxlow::initializeInterruptReceiver(void* receiver)
{
    nn::os::ThreadArgumentInfo threadArgumentInfo;
    nn::Handle handle;
    s32 threadIndex;
    s32 sharedMemoryHandle;
    s32 v31;
    s32 v32;
    s32 v3;
    s32 v5;
    s32 v4;
    s32 v13;
    s32 v2;
    s32 flags;
    sharedMemoryHandle = 0;
    do {
        s32 v = ldrex((s32)receiver);
        v2 = strex(1, (s32)receiver);
    } while (v2 != 0);
    field<s32>(receiver, 0x4) = 0;
    field<s32>(receiver, 0x8) = 0;
    if (tls() != 0) {
        for (;;) {
            v3 = ldrex((s32)receiver);
            if (v3 <= 0) break;
            v5 = strex(-v3, (s32)receiver);
            if (v5 != 0) continue;
            v4 = 1;
        L17:;
            if (v4 != 0) {
                field<s32>(receiver, 0x4) = tls();
                goto L1D;
            }
            ((nn::os::CriticalSection*)receiver)->enterImplWithoutBarrier();
            goto L1D;
        }
        clrex();
        v4 = 0;
        goto L17;
    }
L1D:;
    field<s32>(receiver, 0x8)++;
    field<s32>(receiver, 0x10) = 0;
    field<s32>(receiver, 0x14) = 0;
    field<s32>(receiver, 0x18) = 0;
    field<s32>(receiver, 0x1C) = 0;
    field<s32>(receiver, 0x20) = 0;
    field<s32>(receiver, 0x24) = 0;
    field<s32>(receiver, 0x28) = 0;
    handle.mValue = 0;
    s32 eventResult = nn::svc::CreateEvent(&handle, 0);
    if ((s32)((u32)eventResult >> 0x1F) == 0) {
        field<s32>(receiver, 0x2C) = handle.mValue;
        eventResult = 0;
    }
    if ((s32)((u32)eventResult >> 0x1F) != 0) nn::err::handleFailedResult(eventResult);
    field<u8>(receiver, 0x77) = 0;
    field<u8>(receiver, 0x76) = 0;
    do {
        s32 v12 = ldrex((s32)((u8*)receiver + 0x68));
        v13 = strex(-1, (s32)((u8*)receiver + 0x68));
    } while (v13 != 0);
    s32* session = nn::gxlow::getSession();
    if (!nn::gxlow::isVramShared()) {
        flags = 1;
    } else {
        flags = 2;
    }
    s32 acquireFlag = nn::gxlow::getAcquireRightFlag();
    s32 event = field<s32>(receiver, 0x2C);
    if (acquireFlag != 0) flags |= 4;
    s32 registerResult = nn::gxlow::ipcRegisterInterruptRelayQueue(session, event, flags, &sharedMemoryHandle, &threadIndex);
    field<u8>(receiver, 0x74) = threadIndex;
    ((nn::os::SharedMemoryBlock*)((u8*)receiver + 0x38))->attachAndMap(sharedMemoryHandle, 0x1000, false);
    s32 sharedMemory = field<s32>(receiver, 0x40);
    s32 v22 = sharedMemory + (threadIndex << 6);
    field<s32>(receiver, 0x30) = field<s32>(receiver, 0x2C);
    field<s32>(receiver, 0x34) = v22;
    ((nn::gxlow::CommandQueue*)((u8*)receiver + 0x58))->initialize(sharedMemory + (threadIndex << 9) + 0x800);
    s32 v24 = field<s32>(receiver, 0x40) + (threadIndex << 7) + 0x200;
    field<s32>(receiver, 0x5C) = v24;
    field<s32>(receiver, 0x60) = v24 + 64;
    if (registerResult - 0x2A00 != 7) {
        field<u8>(receiver, 0x75) = 0;
    } else {
        field<u8>(receiver, 0x75) = 1;
    }
    threadArgumentInfo.mSize = 4;
    threadArgumentInfo.mCopy = (void*)&nn::os::copyThreadParameter;
    handle.mValue = (s32)receiver;
    threadArgumentInfo.mDestroy = (void*)&nn::os::destroyThreadParameter;
    threadArgumentInfo.mInvoke = (void*)&nn::os::invokeThreadFunction;
    s32 threadResult = nn::os::startThread((nn::os::Thread*)((u8*)receiver + 0x6C), &threadArgumentInfo, (void*)&method<nn::gxlow::InterruptReceiver, &nn::gxlow::InterruptReceiver::run>, &handle, (s32)((u8*)receiver + 0x1078), 0x5109D502, -2, false);
    if ((s32)((u32)threadResult >> 0x1F) != 0) nn::err::handleFailedResult(threadResult);
    s32 v29 = field<s32>(receiver, 0x8) - 1;
    field<s32>(receiver, 0x8) = v29;
    if (v29 == 0) {
        field<s32>(receiver, 0x4) = 0;
        do {
            s32 v30 = ldrex((s32)receiver);
            v29 = -v30;
            v31 = strex(v29, (s32)receiver);
        } while (v31 != 0);
        if (v29 > 1) v29 = ::svc<0x22, 0x3f>(v32, sAddressArbiter, (s32)receiver, 0, 1, (s32)receiver, (s32)((u8*)receiver + 0x6C));
    }
    return v29;
}

void nn::gxlow::InterruptReceiver::waitInterrupt()
{
    s32 storeResult;
    s32 isAcquired;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v7;
    s32 v8;
    s32 lockState;
    if (tls() != mLock.mOwner) {
        for (;;) {
            lockState = ldrex((s32)this);
            if (lockState <= 0) break;
            storeResult = strex(-lockState, (s32)this);
            if (storeResult != 0) continue;
            isAcquired = 1;
        L10:;
            if (isAcquired != 0) {
                mLock.mOwner = tls();
                goto L16;
            }
            ((nn::os::CriticalSection*)this)->enterImplWithoutBarrier();
            goto L16;
        }
        clrex();
        isAcquired = 0;
        goto L10;
    }
L16:;
    mLock.mLockCount++;
    if (mWaitState == 2) {
        mWaitState = 0;
        s32 v6 = mLock.mLockCount - 1;
        mLock.mLockCount = v6;
        if (v6 == 0) {
            mLock.mOwner = 0;
            do {
                v7 = ldrex((s32)this);
                v8 = strex(-v7, (s32)this);
            } while (v8 != 0);
            if (-v7 > 1) {
                nn::os::arbitrateAddress(sAddressArbiter, this, 0, 1);
                return;
            }
        }
        return;
    }
    mWaitState = 1;
    s32 v11 = mLock.mLockCount - 1;
    mLock.mLockCount = v11;
    if (v11 == 0) {
        mLock.mOwner = 0;
        do {
            v12 = ldrex((s32)this);
            v13 = strex(-v12, (s32)this);
        } while (v13 != 0);
        if (-v12 > 1) v14 = ::svc<0x22, 0x3f>(v15, sAddressArbiter, (s32)this, 0, 1, (s32)this, 0);
    }
    mInterruptEvent.wait();
}

s32 nn::gxlow::ipcWriteHwRegs(u32 address, void* data, u32 size)
{
    s32 v2;
    s32* session = nn::gxlow::getSession();
    field<s32>(tls(), 0x84) = address;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = 0 | size << 0xE | 2;
    field<s32>(tls(), 0x90) = (s32)data;
    field<s32>(tls(), 0x80) = 0x10082;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::gxlow::ipcAcquireRight(s32* session, s32 process, u32 flags)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x160042;
    field<u8>(tls(), 0x84) = flags;
    field<s32>(tls(), 0x8C) = process;
    field<s32>(tls(), 0x88) = 0;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::gxlow::ipcWriteHwRegsWithMask(s32* session, u32 address, void* data, void* mask, u32 size)
{
    s32 v2;
    field<s32>(tls(), 0x84) = address;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = 0 | size << 0xE | 2;
    field<s32>(tls(), 0x90) = (s32)data;
    field<s32>(tls(), 0x94) = 0x400 | size << 0xE | 2;
    field<s32>(tls(), 0x98) = (s32)mask;
    field<s32>(tls(), 0x80) = 0x20084;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::applet::ipcReplySleepNotificationComplete(s32 appletId)
{
    s32 v2;
    field<s32>(tls(), 0x84) = appletId;
    field<s32>(tls(), 0x80) = (s32)&sProductStateKinopioGameOverNrvPlay;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}
