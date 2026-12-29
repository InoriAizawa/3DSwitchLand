#include "Library/Nn/FsArchiveSize.hpp"

#include "Library/Nn/ServerArchive.hpp"
#include "System/PhotoArchiveSdmcParts.hpp"
#include "Types.hpp"

// How much memory an archive needs for so many open files and directories.
s32 nn::fs::getContentArchiveWorkSize(s32 mediaType, s32 unused, u32 programIdLow, u32 programIdHigh, s32 contentIndex, s32 maxFileNum, s32 maxDirectoryNum)
{
    return (maxFileNum << 4) + maxDirectoryNum * 0x14;
}

s32 nn::fs::getSharedExtSaveDataSize(s64* outTotalBlockNum, s64* outFreeBlockNum, s32* outBlockSize, s32 id)
{
    s32 session;
    session = nn::fs::getUserSession();
    return nn::fs::ipcGetExtDataBlockSize(&session, outTotalBlockNum, outFreeBlockNum, outBlockSize, 0, 0, id, 0x48000);
}
