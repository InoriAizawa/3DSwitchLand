#include "Library/Nn/ServerArchive.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/FsExtSaveData.hpp"
#include "Library/Nn/FsFileAccess.hpp"
#include "Library/Nn/FsPathType.hpp"
#include "Library/Nn/ServerDirectory.hpp"
#include "Library/Nn/ServerFile.hpp"
#include "Library/Nn/UnitHeap.hpp"
#include "Library/Nn/UnitHeapUnit.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003D7DC0[];

s32 nn::fs::ServerArchive::createFile(nn::fs::Path* path, s32 sizeLow, s32 sizeHigh)
{
    s32 session;
    s32 size = path->mSize;
    if ((u32)size > 0x200) return (s32)(s32)0xE0E046BF;
    void* data = path->mData;
    FsPathType type = path->mType;
    s32 archiveLow = mArchiveLow;
    s32 archiveHigh = mArchiveHigh;
    session = getSession();
    return nn::fs::ipcCreateFile(&session, 0, archiveLow, archiveHigh, type, data, size, 0, sizeLow, sizeHigh);
}

s32 nn::fs::ServerArchive::deleteFile(nn::fs::Path* path)
{
    s32 session;
    s32 size = path->mSize;
    if ((u32)size > 0x200) return (s32)(s32)0xE0E046BF;
    void* data = path->mData;
    FsPathType type = path->mType;
    s32 archiveLow = mArchiveLow;
    s32 archiveHigh = mArchiveHigh;
    session = getSession();
    return nn::fs::ipcDeleteFile(&session, 0, archiveLow, archiveHigh, type, data, size);
}

void nn::fs::ServerArchive::destroy()
{
    vcall<void>(this, 0x2C);
    sServerArchiveHeap.free(this);
}

s32 nn::fs::ServerArchive::openDirectory(nn::fs::ServerDirectory** outDirectory, nn::fs::Path* path)
{
    s32 session;
    s32 handle;
    s32 result;
    s32 v5;
    if ((u32)path->mSize <= 0x200) {
        handle = 0;
        session = getSession();
        result = nn::fs::ipcOpenDirectory(&session, &handle, mArchiveLow, mArchiveHigh, path->mType, path->mData, path->mSize);
        if ((s32)((u32)result >> 0x1F) == 0) {
            void* serverDirectory = sServerDirectoryHeap.alloc();
            if (serverDirectory) {
                field<s32>(serverDirectory, 0x4) = handle;
                field<s32>(serverDirectory, 0x0) = (s32)data_003D7DC0;
            }
            *outDirectory = (nn::fs::ServerDirectory*)serverDirectory;
            if (serverDirectory) return 0;
            s32 v4 = ::svc<0x23, 0x1>(v5, handle);
            return (s32)(s32)0xD8604659;
        }
    } else {
        result = (s32)(s32)0xE0E046BF;
    }
    return result;
}

s32 nn::fs::ServerArchive::createDirectory(nn::fs::Path* path)
{
    s32 session;
    s32 size = path->mSize;
    if ((u32)size > 0x200) return (s32)(s32)0xE0E046BF;
    void* data = path->mData;
    FsPathType type = path->mType;
    s32 archiveLow = mArchiveLow;
    s32 archiveHigh = mArchiveHigh;
    session = getSession();
    return nn::fs::ipcCreateDirectory(&session, 0, archiveLow, archiveHigh, type, data, size, 0);
}

s32 nn::fs::ServerArchive::deleteDirectory(nn::fs::Path* path)
{
    s32 session;
    s32 size = path->mSize;
    if ((u32)size > 0x200) return (s32)(s32)0xE0E046BF;
    void* data = path->mData;
    FsPathType type = path->mType;
    s32 archiveLow = mArchiveLow;
    s32 archiveHigh = mArchiveHigh;
    session = getSession();
    return nn::fs::ipcDeleteDirectory(&session, 0, archiveLow, archiveHigh, type, data, size);
}

s32 nn::fs::ServerArchive::openFile(nn::fs::ServerFile** outFile, nn::fs::Path* path, s32 openMode)
{
    s32 session;
    s32 handle;
    s32 result;
    s32 v6;
    if ((u32)path->mSize <= 0x200) {
        handle = 0;
        session = getSession();
        result = nn::fs::ipcOpenFile(&session, &handle, 0, 0, mArchiveLow, mArchiveHigh, path->mType, path->mData, path->mSize, openMode, 0);
        if ((s32)((u32)result >> 0x1F) == 0) {
            void* serverFile = sServerFileHeap.alloc();
            if (serverFile) {
                field<s32>(serverFile, 0x4) = handle;
                field<s32>(serverFile, 0x0) = (s32)data_003D7D8C;
            }
            *outFile = (nn::fs::ServerFile*)serverFile;
            if (serverFile) return 0;
            s32 v5 = ::svc<0x23, 0x1>(v6, handle);
            return (s32)(s32)0xD8604659;
        }
    } else {
        result = (s32)(s32)0xE0E046BF;
    }
    return result;
}

nn::fs::ServerArchive::~ServerArchive()
{
    s32 sessionHandle;
    s32 archiveLow = mArchiveLow;
    s32 archiveHigh = mArchiveHigh;
    if (archiveHigh != 0 || archiveLow != 0) {
        sessionHandle = getSession();
        nn::fs::ipcCloseArchive(&sessionHandle, 0, archiveLow, archiveHigh);
        mArchiveLow = 0;
        mArchiveHigh = 0;
    }
    mSession = 0;
}

s32 nn::fs::ipcCreateFile(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize, s32 attributes, s32 sizeLow, s32 sizeHigh)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8080202;
    field<s32>(tls(), 0x84) = transaction;
    field<s32>(tls(), 0x88) = archiveLow;
    field<s32>(tls(), 0x8C) = archiveHigh;
    field<s32>(tls(), 0x90) = pathType;
    field<s32>(tls(), 0x94) = pathSize;
    field<u8>(tls(), 0x98) = attributes;
    field<u8>(tls(), 0x99) = (u32)(attributes << 16) >> 0x18;
    field<u8>(tls(), 0x9A) = (u32)(attributes << 8) >> 0x18;
    field<u8>(tls(), 0x9B) = (u32)attributes >> 0x18;
    field<s32>(tls(), 0xA4) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0xA8) = (s32)path;
    field<s32>(tls(), 0x9C) = sizeLow;
    field<s32>(tls(), 0xA0) = sizeHigh;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::ipcDeleteFile(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize)
{
    s32 v2;
    field<s32>(tls(), 0x84) = transaction;
    field<s32>(tls(), 0x88) = archiveLow;
    field<s32>(tls(), 0x8C) = archiveHigh;
    field<s32>(tls(), 0x90) = pathType;
    field<s32>(tls(), 0x94) = pathSize;
    field<s32>(tls(), 0x98) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0x9C) = (s32)path;
    field<s32>(tls(), 0x80) = 0x8040142;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::ipcGetFormatInfo(s32* session, u32* totalSize, s32* maxDirectoryNum, s32* maxFileNum, bool* isDuplicateAll, s32 archiveId, s32 pathType, void* path, u32 pathSize)
{
    s32 v2;
    field<s32>(tls(), 0x8C) = pathSize;
    field<s32>(tls(), 0x90) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0x94) = (s32)path;
    field<s32>(tls(), 0x88) = pathType;
    field<s32>(tls(), 0x84) = archiveId;
    field<s32>(tls(), 0x80) = 0x84500C2;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *totalSize = field<s32>(tls(), 0x88);
        *maxDirectoryNum = field<s32>(tls(), 0x8C);
        *maxFileNum = field<s32>(tls(), 0x90);
        *(u8*)isDuplicateAll = field<u8>(tls(), 0x94);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::ipcOpenDirectory(s32* session, s32* outDirectory, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize)
{
    s32 v2;
    field<s32>(tls(), 0x90) = pathSize;
    field<s32>(tls(), 0x94) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0x98) = (s32)path;
    field<s32>(tls(), 0x84) = archiveLow;
    field<s32>(tls(), 0x88) = archiveHigh;
    field<s32>(tls(), 0x8C) = pathType;
    field<s32>(tls(), 0x80) = 0x80B0102;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *outDirectory = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::ipcControlArchive(s32* session, s32 a1, s32 archiveLow, s32 archiveHigh, s32 action, void* input, u32 inputSize, void* output, u32 outputSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80D0144;
    field<s32>(tls(), 0x84) = archiveLow;
    field<s32>(tls(), 0x88) = archiveHigh;
    field<s32>(tls(), 0x8C) = action;
    field<s32>(tls(), 0x90) = inputSize;
    field<s32>(tls(), 0x94) = outputSize;
    field<s32>(tls(), 0x98) = 0xA | inputSize << 4;
    field<s32>(tls(), 0x9C) = (s32)input;
    field<s32>(tls(), 0xA0) = 0xC | outputSize << 4;
    field<s32>(tls(), 0xA4) = (s32)output;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::ipcIsSdmcWritable(s32* session, bool* outIsWritable)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8180000;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *(u8*)outIsWritable = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::ipcCreateDirectory(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize, s32 attributes)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8090182;
    field<s32>(tls(), 0x84) = transaction;
    field<s32>(tls(), 0x88) = archiveLow;
    field<s32>(tls(), 0x8C) = archiveHigh;
    field<s32>(tls(), 0x90) = pathType;
    field<s32>(tls(), 0x94) = pathSize;
    field<u8>(tls(), 0x98) = attributes;
    field<u8>(tls(), 0x99) = (u32)(attributes << 16) >> 0x18;
    field<u8>(tls(), 0x9A) = (u32)(attributes << 8) >> 0x18;
    field<u8>(tls(), 0x9B) = (u32)attributes >> 0x18;
    field<s32>(tls(), 0x9C) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0xA0) = (s32)path;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::ipcDeleteDirectory(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize)
{
    s32 v2;
    field<s32>(tls(), 0x84) = transaction;
    field<s32>(tls(), 0x88) = archiveLow;
    field<s32>(tls(), 0x8C) = archiveHigh;
    field<s32>(tls(), 0x90) = pathType;
    field<s32>(tls(), 0x94) = pathSize;
    field<s32>(tls(), 0x98) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0x9C) = (s32)path;
    field<s32>(tls(), 0x80) = 0x8060142;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::ipcGetArchiveResource(s32* session, nn::fs::ArchiveResource* outResource, s32 mediaType)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8490040;
    field<u8>(tls(), 0x84) = mediaType;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        copy<4>(outResource, (void*)(tls() + 0x88));
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::ipcGetExtDataBlockSize(s32* session, s64* outTotalBlockNum, s64* outFreeBlockNum, s32* outBlockSize, s32 mediaType, s32 unused, s32 idLow, s32 idHigh)
{
    s32 args[] = { mediaType, unused, idLow, idHigh };
    s32 v4;
    s32 v = field<s32>(args, 0x8);
    s32 v2 = field<s32>(args, 0xC);
    field<s32>(tls(), 0x80) = 0x83F00C0;
    field<u8>(tls(), 0x84) = field<u8>(args, 0x0);
    field<s32>(tls(), 0x88) = v;
    field<s32>(tls(), 0x8C) = v2;
    s32 result = ::svc<0x32, 0x1>(v4, *session);
    if ((result & (s32)0x80000000) >= 0) {
        copy<2>(outTotalBlockNum, (void*)(tls() + 0x88));
        copy<2>(outFreeBlockNum, (void*)(tls() + 0x90));
        *outBlockSize = field<s32>(tls(), 0x98);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::ipcOpenFile(s32* session, s32* outFile, s32 transaction, s32 unused, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize, s32 openMode, s32 attributes)
{
    s32 v2;
    field<s32>(tls(), 0x84) = transaction;
    field<s32>(tls(), 0x88) = archiveLow;
    field<s32>(tls(), 0x8C) = archiveHigh;
    field<s32>(tls(), 0x94) = pathSize;
    field<s32>(tls(), 0x98) = openMode;
    field<s32>(tls(), 0x90) = pathType;
    field<s32>(tls(), 0x80) = 0x80201C2;
    field<u8>(tls(), 0x9C) = attributes;
    field<u8>(tls(), 0x9D) = (u32)(attributes << 16) >> 0x18;
    field<u8>(tls(), 0x9E) = (u32)(attributes << 8) >> 0x18;
    field<u8>(tls(), 0x9F) = (u32)attributes >> 0x18;
    field<s32>(tls(), 0xA0) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0xA4) = (s32)path;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *outFile = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

void nn::fnd::UnitHeap::free(void* memory)
{
    s32 isFailed;
    s32 v8;
    s32 v9;
    s32 isLocked = 1;
    if (tls() != mLock.mOwner) {
        do {
            s32 count = ldrex((s32)&mLock);
            if (count <= 0) {
                clrex();
                isLocked = 0;
                break;
            }
            isFailed = strex(-count, (s32)&mLock);
        } while (isFailed != 0);
        if (isLocked != 0) {
            mLock.mOwner = tls();
        } else {
            mLock.enterImplWithoutBarrier();
        }
    }
    mLock.mLockCount++;
    field<s32>(memory, 0x0) = (s32)mFreeUnits;
    mFreeUnits = (nn::fnd::UnitHeapUnit*)memory;
    unk2C = (nn::fnd::UnitHeapUnit*)((u8*)unk2C + -0x1);
    s32 lockCount = mLock.mLockCount - 1;
    mLock.mLockCount = lockCount;
    if (lockCount == 0) {
        mLock.mOwner = 0;
        do {
            s32 v7 = ldrex((s32)&mLock);
            lockCount = -v7;
            v8 = strex(lockCount, (s32)&mLock);
        } while (v8 != 0);
        if (lockCount > 1) lockCount = ::svc<0x22, 0x3f>(v9, sAddressArbiter, (s32)&mLock, 0, 1, (s32)&mLock, (s32)this);
    }
}

s32 nn::fs::ipcCloseArchive(s32* session, s32 unused, s32 archiveLow, s32 archiveHigh)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80E0080;
    field<s32>(tls(), 0x84) = archiveLow;
    field<s32>(tls(), 0x88) = archiveHigh;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::ServerArchive::getSession()
{
    if (mSession == 0) nn::err::throwFatalResult((s32)(s32)0xE0A046DA);
    return mSession;
}
