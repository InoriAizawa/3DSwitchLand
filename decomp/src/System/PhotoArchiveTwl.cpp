#include "System/PhotoArchiveTwlParts.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/FsRegisterArchive.hpp"
#include "Library/Nn/ServerArchive.hpp"
#include "Library/Resource/Resource.hpp"
#include "Raw.hpp"
#include "System/PhotoArchiveSdmcParts.hpp"
#include "System/PhotoArchiveTwl.hpp"
#include "Types.hpp"

extern u8 data_003DAE48[];
extern u8 data_003DAEC8[];
extern const char* sPhotoTwlArchiveName;

s32 nn::fs::getTwlPhotoSize(s64* outTotalSize, s64* outFreeSize)
{
    return nn::fs::getArchiveSize(outTotalSize, outFreeSize, 3);
}

s32 nn::fs::mountArchive(const char* archiveName, s32 archiveId)
{
    void* archive;
    s32 result = nn::fs::openSaveDataArchive(&archive, archiveId);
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

// How big a medium is and how much is free: 2 is the SD card, 3 the photos in the console's own memory.
s32 nn::fs::getArchiveSize(s64* outTotalSize, s64* outFreeSize, s32 mediaType)
{
    s32 session;
    nn::fs::ArchiveResource archiveResource;
    field<s32>(outFreeSize, 0x0) = 0;
    field<s32>(outFreeSize, 0x4) = 0;
    field<s32>(outTotalSize, 0x0) = 0;
    field<s32>(outTotalSize, 0x4) = 0;
    session = sFsSession;
    s32 result = nn::fs::ipcGetArchiveResource(&session, &archiveResource, mediaType);
    if ((s32)((u32)result >> 0x1F) == 0) {
        u32 freeClusterNum = archiveResource.mFreeClusterNum;
        u32 clusterSize = archiveResource.mClusterSize;
        field<s32>(outFreeSize, 0x0) = (s32)((s64)((u64)(u32)freeClusterNum * (u32)clusterSize));
        field<s32>(outFreeSize, 0x4) = (s32)(((s64)((u64)(u32)freeClusterNum * (u32)clusterSize)) >> 32);
        u32 clusterNum = archiveResource.mClusterNum;
        u32 clusterSize2 = archiveResource.mClusterSize;
        field<s32>(outTotalSize, 0x0) = (s32)((s64)((u64)(u32)clusterNum * (u32)clusterSize2));
        field<s32>(outTotalSize, 0x4) = (s32)(((s64)((u64)(u32)clusterNum * (u32)clusterSize2)) >> 32);
        result = 0;
    }
    return result;
}

bool PhotoArchiveTwl::mount()
{
    if (mIsMounted) return false;
    s32 isMounted = (nn::fs::mountArchive(sPhotoTwlArchiveName, 0x567890AC) >> 0x1F) + 1;
    mIsMounted = isMounted;
    return isMounted;
}

void PhotoArchiveTwl::unmount()
{
    if (mIsMounted) {
        s32 v = nn::fs::Unmount(sPhotoTwlArchiveName);
        if ((v & (s32)0x80000000) < 0) nn::applet::handleFailedResult(v);
        mIsMounted = false;
    }
}

PhotoArchiveTwl::PhotoArchiveTwl()
{
    unk4 = (s32)data_003DAE48;
    mIsMounted = false;
}

PhotoArchiveTwl::~PhotoArchiveTwl()
{
    field<s32>(this, 0x0) = (s32)data_003DAEC8; // the table of its parent, which has no other trace in the game
}

s64 PhotoArchiveTwl::getFreeSize()
{
    s64 freeSize = 0;
    if (isMounted()) {
        s64 totalSize = 0;
        if ((nn::fs::getTwlPhotoSize(&totalSize, &freeSize) & (s32)0x80000000) < 0) freeSize = 0;
    }
    return freeSize;
}

bool PhotoArchiveTwl::isMounted()
{
    return mIsMounted;
}
