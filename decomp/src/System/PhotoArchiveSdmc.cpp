#include "System/PhotoArchiveSdmcParts.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Library/Nn/FsExtSaveData.hpp"
#include "Library/Nn/FsRegisterArchive.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/ServerArchive.hpp"
#include "Library/Nn/SharedMemoryBlock.hpp"
#include "Library/Nn/UnitHeap.hpp"
#include "Library/Resource/Resource.hpp"
#include "Raw.hpp"
#include "System/PhotoArchiveSdmc.hpp"
#include "System/PhotoArchiveTwlParts.hpp"
#include "Types.hpp"

extern u8 data_003DAD90[];
extern u8 data_003DAEA8[];
extern const char* sPhotoSdmcArchiveName;

bool nn::fs::IsSdmcInserted()
{
    s32 session;
    bool isInserted;
    session = nn::fs::getUserSession();
    s32 result = nn::fs::ipcIsSdmcInserted(&session, &isInserted);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    return isInserted;
}

s32 nn::fs::ipcIsSdmcInserted(s32* session, bool* outIsInserted)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8170000;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *(u8*)outIsInserted = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::MountSdmc(const char* archiveName)
{
    void* archive;
    s32 result = nn::fs::openSaveDataArchive(&archive, 9);
    if ((s32)((u32)result >> 0x1F) == 0) {
        s32 registerResult = nn::fs::registerArchive(archiveName, archive);
        result = (u32)registerResult >> 0x1F;
        if (result != 0) {
            s32 archive2 = (s32)archive;
            vcall<void>(archive2, 0x28);
            result = registerResult;
        }
    }
    return result;
}

s32 nn::fs::ipcOpenArchive(s32* session, s32* outArchive, s32 archiveId, s32 pathType, void* path, s32 pathSize)
{
    s32 v2;
    field<s32>(tls(), 0x8C) = pathSize;
    field<s32>(tls(), 0x90) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0x94) = (s32)path;
    field<s32>(tls(), 0x84) = archiveId;
    field<s32>(tls(), 0x88) = pathType;
    field<s32>(tls(), 0x80) = 0x80C00C2;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        copy<2>(outArchive, (void*)(tls() + 0x88));
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::FileBase::trySetPosition(s32 unused, s32 positionLow, s32 positionHigh, s32 origin)
{
    s32 fileSize[2];
    s32 r7;
    s32 r8;
    s32 result;
    s32 newLow = positionLow;
    s32 newHigh = positionHigh;
    if (origin != 0) {
        if (origin != 1) {
            if (origin != 2) {
                result = (s32)(s32)0xE0E046BD;
            } else {
                result = nn::fs::getFileSize((s64*)fileSize, (void*)(mFile & ~1));
                if ((result >> 0x1F) + 1 == 0) {
                    mSizeLow = 0;
                    mSizeHigh = 0;
                } else {
                    copy<2>(&mSizeLow, fileSize);
                    r7 = field<s32>(fileSize, 0x0);
                    r8 = field<s32>(fileSize, 0x4);
                }
                unused = (u32)result >> 0x1F;
                if (unused == 0) {
                    s32 v6 = newLow;
                    newLow += r7;
                    newHigh = newHigh + r8 + ((u32)(v6 + r7) < (u32)r7);
                    return trySetPosition(unused, newLow, newHigh);
                }
            }
            return result;
        }
        u32 positionLow2 = mPositionLow;
        unused = mPositionHigh;
        s32 v3 = newLow;
        newLow += positionLow2;
        newHigh = newHigh + unused + ((u32)(v3 + positionLow2) < (u32)positionLow2);
    }
    return trySetPosition(unused, newLow, newHigh);
}

s32 nn::fs::getUserSession()
{
    if (sFsUserSession == 0) nn::err::throwFatalResult((s32)(s32)0xE0A046DB);
    return sFsUserSession;
}

s32 nn::fs::openSaveDataArchive(void** archive, s32 archiveId)
{
    s32 closeSession;
    s32 session;
    s32 archiveHandle[2];
    s32 emptyPath[3];
    field<s32>(emptyPath, 0x0) = (s32)emptyPath;
    field<s32>(emptyPath, 0x4) = 1;
    void* pathData = (void*)field<s32>(emptyPath, 0x0);
    session = sFsSession;
    s32 result = nn::fs::ipcOpenArchive(&session, (s32*)archiveHandle, archiveId, 1, pathData, 1);
    if ((s32)((u32)result >> 0x1F) == 0) {
        s32 handleLow = archiveHandle[0];
        s32 handleHigh = archiveHandle[1];
        s32 sFsSession2 = sFsSession;
        void* serverArchive = sServerArchiveHeap.alloc();
        if (serverArchive) {
            field<s32>(serverArchive, 0x0) = (s32)data_003D7DD8;
            field<s32>(serverArchive, 0x4) = sFsSession2;
            field<s32>(serverArchive, 0x8) = handleLow;
            field<s32>(serverArchive, 0xC) = handleHigh;
        }
        *archive = serverArchive;
        s32 allocResult = (s32)(!serverArchive ? (void*)(s32)0xD8604659 : NULL);
        if ((s32)((u32)allocResult >> 0x1F) == 0) return 0;
        s32 archiveHandle4 = archiveHandle[0];
        s32 archiveHandle5 = archiveHandle[1];
        closeSession = sFsSession;
        nn::fs::ipcCloseArchive(&closeSession, 0, archiveHandle4, archiveHandle5);
        result = allocResult;
    }
    return result;
}

s32 nn::fs::GetSdmcSize(s64* outTotalSize, s64* outFreeSize)
{
    return nn::fs::getArchiveSize(outTotalSize, outFreeSize, 2);
}

bool PhotoArchiveSdmc::mount()
{
    bool isInserted;
    if (mIsMounted) return false;
    s32 isMounted = (nn::fs::MountSdmc(sPhotoSdmcArchiveName) >> 0x1F) + 1;
    mIsMounted = isMounted;
    if (isMounted != 0) {
        isInserted = false;
    } else {
        isInserted = nn::fs::IsSdmcInserted();
    }
    mIsSdmcInserted = isInserted;
    return mIsMounted;
}

void PhotoArchiveSdmc::unmount()
{
    if (mIsMounted) {
        nn::fs::Unmount(sPhotoSdmcArchiveName);
        mIsMounted = false;
    }
}

PhotoArchiveSdmc::PhotoArchiveSdmc()
{
    unk4 = (s32)data_003DAD90;
    mIsMounted = false;
    mIsSdmcInserted = false;
}

PhotoArchiveSdmc::~PhotoArchiveSdmc()
{
    field<s32>(this, 0x0) = (s32)data_003DAEA8; // the table of its parent, which has no other trace in the game
}

s64 PhotoArchiveSdmc::getFreeSize()
{
    s64 freeSize = 0;
    if (isMounted()) {
        s64 totalSize = 0;
        if ((nn::fs::GetSdmcSize(&totalSize, &freeSize) & (s32)0x80000000) < 0) freeSize = 0;
    }
    return freeSize;
}

bool PhotoArchiveSdmc::isMounted()
{
    return mIsMounted;
}
