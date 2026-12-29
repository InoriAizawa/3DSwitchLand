#include "Library/Nn/DspComponent.hpp"

#include "Library/Nn/AppletIpc.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/FatalErrorInfo.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/RomFsArchive.hpp"
#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Library/Nn/ServerFile.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern u8 data_003D0040[];
extern u8 sFatalErrorType;
extern u8 sFatalErrorRevisionHigh;
extern u16 sFatalErrorRevisionLow;
extern s32 sFatalErrorResult;
extern u32 sFatalErrorAddress;

s32 nn::cam::ipcActivate(u8 cameras)
{
    s32 v2;
    field<s32>(tls(), 0x80) = (s32)"SwimBlowDown";
    field<u8>(tls(), 0x84) = cameras;
    s32 result = ::svc<0x32, 0x1>(v2, sCameraSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::cam::ipcSetSleepCamera(u8 cameras)
{
    s32 v2;
    field<s32>(tls(), 0x80) = (s32)data_003D0040;
    field<u8>(tls(), 0x84) = cameras;
    s32 result = ::svc<0x32, 0x1>(v2, sCameraSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

// Unlike enterSleep it does not ask for the sound processor to be woken up again.
void nn::dsp::sleepForApplet()
{
    if ((sIsDspComponentLoaded & ~sIsDspSleeping) != 0) {
        for (s32 i = 0; i < 8; i++) {
            s32 callback = sDspSleepCallbacks[i];
            if (callback != 0) ((void (*)())callback)();
        }
        if (sIsDspComponentLoaded) {
            nn::dsp::ipcUnloadComponent((s32*)sDspComponent);
            sIsDspComponentLoaded = false;
        }
        sIsDspSleeping = true;
    }
}

bool nn::dsp::isComponentLoaded()
{
    return sIsDspComponentLoaded;
}

s32* nn::gxlow::getSession()
{
    return &sGspSession;
}

bool nn::gxlow::isInitialized()
{
    return sIsGxlowInitialized;
}

void __aeabi_memcpy(void* dst, void* src, u32 size)
{
    u8* to = (u8*)dst;
    const u8* from = (u8*)src;
    if (size > 3) {
        for (; ((u32)to & 3) != 0; --size) *to++ = *from++;
        if (((u32)from & 3) == 0) {
            memcpy(to, from, size);
            return;
        }
        for (; size >= 4; size -= 4) {
            copy<1>(to, from);
            to += 4;
            from += 4;
        }
    }
    for (; size != 0; --size) *to++ = *from++;
}

// The remainder comes back in the third and fourth register, which the declaration can't show.
s32 func_0028BAC4(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 v3;
    s32 v = a1 >> 1 ^ (u32)a3 >> 1;
    if (a1 >> 1 >= 0) {
        if ((a3 & a3) >= 0) goto LA;
    } else {
        s32 v2 = a0;
        a0 = -a0;
        a1 = -a1 - ((0 >= (u32)v2) ^ 1);
        if ((a3 & a3) >= 0) goto LA;
    }
    v3 = a2;
    a2 = -a2;
    a3 = -a3 - ((0 >= (u32)v3) ^ 1);
LA:;
    s32 v4 = (s32)((s64)((u64)join(a0, a1) / (u64)join(a2, a3)));
    if ((v & 0x40000000) != 0) v4 = -v4;
    if ((v & (s32)0x80000000) != 0) {
    }
    return v4;
}

s32 nn::os::LightEvent::wait()
{
    s32 state;
    s32 isStoreFailed;
    s32 v4;
    for (;;) {
        state = mState;
        if (state == -2) return nn::os::arbitrateAddress(sAddressArbiter, this, 1, 0);
        if (state != -1) {
            if (state == 0) {
                do {
                    state = ldrex((s32)this);
                    if (state != 0) {
                        clrex();
                        break;
                    }
                    isStoreFailed = strex(-1, (s32)this);
                } while (isStoreFailed != 0);
                if (state == 0) break;
            } else if (state == 1) {
                break;
            }
        }
        s32 v3 = ::svc<0x22, 0x3f>(v4, sAddressArbiter, (s32)this, 1, 0, (s32)&sAddressArbiter, -1);
    }
    return state;
}

s32 nn::svc::GetProcessId(u32* processId, nn::Handle process)
{
    s32 id;
    s32 result = ::svc<0x35, 0x2>(id, process.mValue);
    *processId = id;
    return result;
}

s32 nn::dsp::ipcLoadComponent(s32* session, s32 component, s32 size, s32 programMask, s32 dataMask, bool* outIsLoaded)
{
    s32 args[] = { dataMask, (s32)outIsLoaded };
    s32 v3;
    s32 isLoaded = field<s32>(args, 0x4);
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x80) = 0x1100C2;
    field<u16>(tls(), 0x88) = programMask;
    field<u16>(tls(), 0x8C) = field<u16>(args, 0x0);
    field<s32>(tls(), 0x94) = component;
    field<s32>(tls(), 0x90) = 0xA | size << 4;
    s32 result = ::svc<0x32, 0x1>(v3, *session);
    if ((result & (s32)0x80000000) >= 0) {
        field<u8>(isLoaded, 0x0) = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

void nn::os::Thread::yield()
{
    nn::svc::SleepThread(0, 0);
}

s32 nn::svc::SleepThread(s32 nanosecondsLow, s32 nanosecondsHigh)
{
    s32 v2;
    s32 result = ::svc<0xa, 0x3>(v2, nanosecondsLow, nanosecondsHigh);
    return result;
}

void nn::err::throwFatalError(s32 result, s32 type, u32 address)
{
    sFatalErrorRevisionHigh = 0;
    sFatalErrorRevisionLow = 0xA037;
    sFatalErrorType = type;
    sFatalErrorAddress = address;
    sFatalErrorResult = result;
    nn::err::reportFatalError((nn::err::FatalErrorInfo*)&sFatalErrorType);
}

s32 nn::os::arbitrateAddress(s32 arbiter, void* address, s32 type, s32 value)
{
    s32 r4;
    s32 r5;
    s32 v2;
    s32 result = ::svc<0x22, 0x3f>(v2, arbiter, (s32)address, type, value, r4, r5);
    return result;
}

s32 nn::fs::RomFsArchive::initialize(nn::fs::ServerFile* storage, s32 maxFileNum, s32 maxDirectoryNum, void* buffer, u32 bufferSize, bool usesCache)
{
    s32 cacheHeader[22];
    s32 v35;
    s32 v39;
    s32 requiredSize;
    void* memory = buffer;
    s32 result = storage->read((s32*)((s32)cacheHeader + 0x54), 0, 0, (void*)((s32)cacheHeader + 0x2C), 0x28);
    if ((s32)((u32)result >> 0x1F) == 0) {
        s32 headerSize = field<s32>(cacheHeader, 0x54);
        if (headerSize == 0x28) {
            s32 cacheSize = 0;
            if (usesCache) {
                s32 v6 = storage->read((s32*)((s32)cacheHeader + 0x28), 0, 0, cacheHeader, 0x28) & (s32)0x80000000;
                s32 v7 = 0;
                requiredSize = -1;
                if (v6 >= v7) {
                    v6 = field<s32>(cacheHeader, 0x28);
                    v7 = 0x28;
                }
                cacheSize = v6 != v7 ? requiredSize : field<s32>(cacheHeader, 0x8) + field<s32>(cacheHeader, 0x10) + (field<s32>(cacheHeader, 0x18) + field<s32>(cacheHeader, 0x20));
                if (cacheSize < 0) goto L3C;
            }
            requiredSize = (maxFileNum << 4) + maxDirectoryNum * 0x14 + cacheSize;
        L3C:;
            if ((u32)requiredSize > bufferSize) return (s32)(s32)0xD8604659;
            if (!usesCache) {
                s32 v9 = field<s32>(cacheHeader, 0x34);
                s32 v10 = field<s32>(cacheHeader, 0x30);
                mDirectoryBuckets.mMemory = NULL;
                mDirectoryBuckets.mSize = v9;
                mDirectoryBuckets.mStorage = storage;
                mDirectoryBuckets.mOffset = v10;
                s32 v11 = field<s32>(cacheHeader, 0x3C);
                s32 v12 = field<s32>(cacheHeader, 0x38);
                mDirectoryEntries.mMemory = NULL;
                mDirectoryEntries.mSize = v11;
                mDirectoryEntries.mStorage = storage;
                mDirectoryEntries.mOffset = v12;
                s32 v13 = field<s32>(cacheHeader, 0x44);
                s32 v14 = field<s32>(cacheHeader, 0x40);
                mFileBuckets.mMemory = NULL;
                mFileBuckets.mSize = v13;
                mFileBuckets.mStorage = storage;
                mFileBuckets.mOffset = v14;
                s32 v15 = field<s32>(cacheHeader, 0x4C);
                s32 v16 = field<s32>(cacheHeader, 0x48);
                mFileEntries.mMemory = NULL;
                mFileEntries.mSize = v15;
                mFileEntries.mStorage = storage;
                mFileEntries.mOffset = v16;
            } else {
                result = storage->read((s32*)((s32)cacheHeader + 0x54), headerSize, headerSize >> 0x1F, memory, field<s32>(cacheHeader, 0x34));
                if ((s32)((u32)result >> 0x1F) != 0) return result;
                s32 directoryEntryOffset = headerSize + field<s32>(cacheHeader, 0x54);
                void* directoryBuckets = memory;
                void* directoryEntries = (u8*)memory + field<s32>(cacheHeader, 0x34);
                result = storage->read((s32*)((s32)cacheHeader + 0x54), directoryEntryOffset, directoryEntryOffset >> 0x1F, directoryEntries, field<s32>(cacheHeader, 0x3C));
                if ((s32)((u32)result >> 0x1F) != 0) return result;
                s32 fileBucketOffset = directoryEntryOffset + field<s32>(cacheHeader, 0x54);
                void* fileBuckets = (u8*)directoryEntries + field<s32>(cacheHeader, 0x3C);
                result = storage->read((s32*)((s32)cacheHeader + 0x54), fileBucketOffset, fileBucketOffset >> 0x1F, fileBuckets, field<s32>(cacheHeader, 0x44));
                if ((s32)((u32)result >> 0x1F) != 0) return result;
                s32 fileEntryOffset = field<s32>(cacheHeader, 0x54) + fileBucketOffset;
                void* fileEntries = (u8*)fileBuckets + field<s32>(cacheHeader, 0x44);
                result = storage->read((s32*)((s32)cacheHeader + 0x54), fileEntryOffset, fileEntryOffset >> 0x1F, fileEntries, field<s32>(cacheHeader, 0x4C));
                if ((s32)((u32)result >> 0x1F) != 0) return result;
                s32 fileEntrySize = field<s32>(cacheHeader, 0x4C);
                mDirectoryBuckets.mSize = field<s32>(cacheHeader, 0x34);
                mDirectoryBuckets.mStorage = NULL;
                mDirectoryBuckets.mMemory = (u8*)directoryBuckets;
                s32 v25 = field<s32>(cacheHeader, 0x3C);
                mDirectoryEntries.mStorage = NULL;
                memory = (u8*)fileEntries + fileEntrySize;
                mDirectoryEntries.mSize = v25;
                mDirectoryEntries.mMemory = (u8*)directoryEntries;
                s32 v26 = field<s32>(cacheHeader, 0x44);
                mFileBuckets.mStorage = NULL;
                mFileBuckets.mSize = v26;
                mFileBuckets.mMemory = (u8*)fileBuckets;
                s32 v27 = field<s32>(cacheHeader, 0x4C);
                mFileEntries.mStorage = NULL;
                mFileEntries.mMemory = (u8*)fileEntries;
                mFileEntries.mSize = v27;
            }
            s32 v28 = field<s32>(cacheHeader, 0x3C);
            s32 v29 = field<s32>(cacheHeader, 0x34);
            field<s32>(cacheHeader, 0x28) = (s32)&mFileBuckets;
            s32 v30 = field<s32>(cacheHeader, 0x44);
            s32 v31 = field<s32>(cacheHeader, 0x4C);
            mTables.mDirectories.mBucketStorage = &mDirectoryBuckets;
            mTables.mDirectories.mBucketOffset[0] = 0;
            mTables.mDirectories.mEntryStorage = &mDirectoryEntries;
            mTables.mDirectories.mBucketOffset[1] = 0;
            mTables.mDirectories.mBucketNum = (u32)v29 >> 2;
            mTables.mDirectories.mEntryOffset[0] = 0;
            mTables.mDirectories.mEntryOffset[1] = 0;
            mTables.mDirectories.mEntrySize = v28;
            mTables.mFiles.mBucketStorage = (nn::fs::RomFsSubStorage*)field<s32>(cacheHeader, 0x28);
            mTables.mFiles.mBucketOffset[0] = 0;
            mTables.mFiles.mBucketNum = (u32)v30 >> 2;
            mTables.mFiles.mBucketOffset[1] = 0;
            mTables.mFiles.mEntryStorage = &mFileEntries;
            mTables.mFiles.mEntryOffset[0] = 0;
            mTables.mFiles.mEntryOffset[1] = 0;
            mTables.mFiles.mEntrySize = v31;
            mFileHeap.initialize(16, (s32)memory, maxFileNum << 4, 4, 0);
            do {
                s32 v34 = ldrex((s32)&mFileHeap.mLock);
                v35 = strex(1, (s32)&mFileHeap.mLock);
            } while (v35 != 0);
            mFileHeap.mLock.mOwner = 0;
            mFileHeap.mLock.mLockCount = 0;
            mDirectoryHeap.initialize(0x14, (s32)((u8*)memory + maxFileNum * 16), maxDirectoryNum * 0x14, 4, 0);
            do {
                s32 v38 = ldrex((s32)&mDirectoryHeap.mLock);
                v39 = strex(1, (s32)&mDirectoryHeap.mLock);
            } while (v39 != 0);
            mDirectoryHeap.mLock.mOwner = 0;
            mDirectoryHeap.mLock.mLockCount = 0;
            s32 bodyOffset = field<s32>(cacheHeader, 0x50);
            mStorage = storage;
            mBodyOffset = bodyOffset;
            return 0;
        }
        result = (s32)(s32)0xC8A04554;
    }
    return result;
}
