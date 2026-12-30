#include "Library/Nw/SoundArchiveReadFile.hpp"

#include "Library/Nw/MemorySoundArchive.hpp"
#include "Library/Nw/SoundArchiveEntry.hpp"
#include "Library/Nw/SoundArchiveFileLocation.hpp"
#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Library/Nw/SoundArchiveInfoBlockFileTable.hpp"
#include "Library/Nw/SoundArchiveInternalFileInfo.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool nw::snd::internal::SoundArchiveFileReader::readFileInfo(u32 fileId, nw::snd::SoundArchiveFileInfo* outInfo)
{
    nw::snd::internal::SoundArchiveFileEntry* soundArchiveFileEntry = mInfoBlock->getFileInfo(fileId);
    if (soundArchiveFileEntry) {
        SoundArchiveFileLocation location = soundArchiveFileEntry->getLocation();
        if (location == cSoundArchiveFileLocation_Internal) {
            nw::snd::internal::SoundArchiveInternalFileInfo* internalFileInfo = soundArchiveFileEntry->getInternalFileInfo();
            outInfo->mFileSize = internalFileInfo->mFileSize;
            outInfo->mOffsetFromFileBlock = internalFileInfo->mOffsetFromFileBlock + 8;
        } else if (location == cSoundArchiveFileLocation_External) {
            outInfo->mExternalFilePath = soundArchiveFileEntry->getExternalFilePath();
        } else if (location == cSoundArchiveFileLocation_None) {
            return false;
        }
        return true;
    }
    return false;
}

s32 nw::snd::SoundArchive::getItemFileId(u32 itemId)
{
    return mFileReader->mInfoBlock->getItemFileId(itemId);
}

bool nw::snd::SoundArchive::readGroupInfo(u32 groupId, nw::snd::SoundArchiveGroupInfo* outInfo)
{
    return mFileReader->readGroupInfo(groupId, outInfo);
}

bool nw::snd::internal::SoundArchiveFileReader::readGroupInfo(u32 groupId, nw::snd::SoundArchiveGroupInfo* outInfo)
{
    s32 groupInfo = (s32)mInfoBlock->getGroupInfo(groupId);
    if (groupInfo != 0) {
        outInfo->mFileId = field<s32>(groupInfo, 0x0);
        groupInfo = 1;
    }
    return groupInfo;
}
