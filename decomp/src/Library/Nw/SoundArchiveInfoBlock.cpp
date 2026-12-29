#include "Library/Nw/SoundArchiveBankEntry.hpp"
#include "Library/Nw/SoundArchiveEntry.hpp"
#include "Library/Nw/SoundArchiveGroupEntry.hpp"
#include "Library/Nw/SoundArchiveInfoBlockFileTable.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::snd::internal::SoundArchiveBankEntry* nw::snd::internal::SoundArchiveInfoBlock::getBankInfo(u32 bankId)
{
    s32 bankInfo;
    if ((s32)(bankId >> 0x18) == 3) {
        s32 bankTableOffset = mBankTableOffset;
        if ((u32)field<s32>(this, bankTableOffset) > (bankId & 0xFFFFFF)) {
            bankInfo = (s32)((u8*)this + bankTableOffset + field<s32>(this, bankTableOffset + (bankId & 0xFFFFFF) * 8 + 0x8));
            return (nw::snd::internal::SoundArchiveBankEntry*)bankInfo;
        }
    }
    bankInfo = 0;
    return (nw::snd::internal::SoundArchiveBankEntry*)bankInfo;
}

nw::snd::internal::SoundArchiveFileEntry* nw::snd::internal::SoundArchiveInfoBlock::getFileInfo(u32 fileId)
{
    s32 fileTableOffset = mFileTableOffset;
    return (u32)field<s32>(this, fileTableOffset) > (fileId & 0xFFFFFF) ? (nw::snd::internal::SoundArchiveFileEntry*)((u8*)this + fileTableOffset + field<s32>(this, fileTableOffset + (fileId & 0xFFFFFF) * 8 + 0x8)) : NULL;
}

nw::snd::internal::SoundArchiveGroupEntry* nw::snd::internal::SoundArchiveInfoBlock::getGroupInfo(u32 groupId)
{
    s32 groupInfo;
    if ((s32)(groupId >> 0x18) == 6) {
        s32 groupTableOffset = mGroupTableOffset;
        if ((u32)field<s32>(this, groupTableOffset) > (groupId & 0xFFFFFF)) {
            groupInfo = (s32)((u8*)this + groupTableOffset + field<s32>(this, groupTableOffset + (groupId & 0xFFFFFF) * 8 + 0x8));
            return (nw::snd::internal::SoundArchiveGroupEntry*)groupInfo;
        }
    }
    groupInfo = 0;
    return (nw::snd::internal::SoundArchiveGroupEntry*)groupInfo;
}

// The file an item of the archive lies in; for a group of sounds, the first sound's.
s32 nw::snd::internal::SoundArchiveInfoBlock::getItemFileId(u32 itemId)
{
    s32 soundGroupInfo;
    s32 firstSoundId;
    s32 fileId = -1;
    s32 info = 0;
    switch (itemId >> 0x18) {
    case 1:
        if ((s32)(itemId >> 0x18) == 1) {
            s32 soundTableOffset = mSoundTableOffset;
            if ((u32)field<s32>(this, soundTableOffset) > (itemId & 0xFFFFFF)) info = (s32)((u8*)this + soundTableOffset + field<s32>(this, soundTableOffset + (itemId & 0xFFFFFF) * 8 + 0x8));
        }
        if (info == 0) return fileId;
        break;
    case 2:
        if ((s32)(itemId >> 0x18) == 2) {
            s32 soundGroupTable = (s32)((u8*)this + mSoundGroupTableOffset);
            if ((u32)field<s32>(soundGroupTable, 0x0) > (itemId & 0xFFFFFF)) {
                soundGroupInfo = soundGroupTable + field<s32>(soundGroupTable, (itemId & 0xFFFFFF) * 8 + 0x8);
                goto L4A;
            }
        }
        soundGroupInfo = info;
    L4A:;
        if (soundGroupInfo == 0) return fileId;
        firstSoundId = field<s32>(soundGroupInfo, 0x0);
        if ((s32)((u32)firstSoundId >> 0x18) == 1) {
            s32 soundTableOffset2 = mSoundTableOffset;
            if ((u32)field<s32>(this, soundTableOffset2) > (u32)(firstSoundId & 0xFFFFFF)) info = (s32)((u8*)this + soundTableOffset2 + field<s32>(this, soundTableOffset2 + (firstSoundId & 0xFFFFFF) * 8 + 0x8));
        }
        if (info == 0) return fileId;
        break;
    case 3:
        if ((s32)(itemId >> 0x18) == 3) {
            s32 bankTableOffset = mBankTableOffset;
            if ((u32)field<s32>(this, bankTableOffset) > (itemId & 0xFFFFFF)) info = (s32)((u8*)this + bankTableOffset + field<s32>(this, bankTableOffset + (itemId & 0xFFFFFF) * 8 + 0x8));
        }
        if (info == 0) return fileId;
        break;
    case 5:
        if ((s32)(itemId >> 0x18) == 5) {
            s32 waveArchiveTableOffset = mWaveArchiveTableOffset;
            if ((u32)field<s32>(this, waveArchiveTableOffset) > (itemId & 0xFFFFFF)) info = (s32)((u8*)this + waveArchiveTableOffset + field<s32>(this, waveArchiveTableOffset + (itemId & 0xFFFFFF) * 8 + 0x8));
        }
        if (info == 0) return fileId;
        break;
    case 6:
        if ((s32)(itemId >> 0x18) == 6) {
            s32 groupTableOffset = mGroupTableOffset;
            if ((u32)field<s32>(this, groupTableOffset) > (itemId & 0xFFFFFF)) info = (s32)((u8*)this + groupTableOffset + field<s32>(this, groupTableOffset + (itemId & 0xFFFFFF) * 8 + 0x8));
        }
        if (info == 0) return fileId;
        break;
    case 0: case 4: default:
        return fileId;
    }
    fileId = field<s32>(info, 0x0);
    return fileId;
}
