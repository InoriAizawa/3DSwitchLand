#include "Library/Sound/SoundArchiveAccessorParts.hpp"

#include "Library/Crt/StringCompare.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Sead/AudioDataMgr.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/MemorySoundArchive.hpp"
#include "Library/Sead/RomSoundArchiveImpl.hpp"
#include "Library/Sead/SoundArchiveBase.hpp"
#include "Library/Sound/SoundArchiveAccessor.hpp"
#include "Raw.hpp"
#include "System/GameSystem.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::SoundArchiveAccessor::vf00()
{

}

s32 sead::AudioPlayer::getItemId(const sead::SafeString& name)
{
    nw::snd::SoundArchive* soundArchive6 = mAudioDataMgr->getSoundArchive();
    return soundArchive6->getItemId(name.cstr());
}

s32 nw::snd::SoundArchive::getItemId(const char* name)
{
    return mFileReader->getItemId(name);
}

nw::snd::SoundArchive* sead::AudioDataMgr::getSoundArchive()
{
    sead::SoundArchive* soundArchive = mSoundArchive;
    if (soundArchive) {
        u8 type = soundArchive->mType;
        if (type == 0) {
            if (!sead::IsDerivedFrom<sead::RomSoundArchiveImpl>(soundArchive)) soundArchive = NULL;
            if (!soundArchive) return NULL;
        } else {
            if (type != 1) return NULL;
            if (!sead::IsDerivedFrom<sead::MemorySoundArchive>(soundArchive)) soundArchive = NULL;
            if (!soundArchive) return NULL;
        }
        return (nw::snd::SoundArchive*)((u8*)soundArchive + 0x8);
    }
    return NULL;
}

s32 al::SoundArchiveAccessor::getSoundId(const sead::SafeString& name)
{
    return al::getAudioPlayer()->getItemId(name);
}

const char* al::SoundArchiveAccessor::getSoundName(s32 soundId)
{
    return al::getAudioPlayer()->getItemName(soundId);
}

s32 al::SoundArchiveAccessor::getSoundPlayerId(s32 soundId)
{
    nw::snd::SoundInfo soundInfo;
    nw::snd::SoundArchivePlayer* soundArchivePlayer = &((nw::snd::SoundArchivePlayer&)*al::getAudioPlayer());
    soundInfo.mPlayerId = cInvalidSoundId;
    soundArchivePlayer->mSoundArchive->readSoundInfo(soundId, &soundInfo);
    return soundInfo.mPlayerId;
}

// Walks the archive's tree of names, which branches on single bits of the name.
s32 nw::snd::internal::SoundArchiveFileReader::getItemId(const char* name)
{
    s32 nameTree;
    s32 leaf;
    S_0033F514_38* stringBlock = mStringBlock;
    if (!stringBlock) return -1;
    S_0033F514_38* s_0033F514_38 = stringBlock;
    if (1 <= 1) {
        stringBlock = (S_0033F514_38*)((u8*)s_0033F514_38 + 0x8);
    } else {
        nameTree = 0;
    }
    if (1 <= 1) nameTree = (s32)((u8*)s_0033F514_38 + stringBlock->unk4);
    s32 v = field<s32>(nameTree, 0x0);
    if ((u32)v >= (u32)field<s32>(nameTree, 0x4)) {
        leaf = 0;
    } else {
        s32 node = nameTree + v * 0x14 + 8;
        u32 nameLength = strlen(name);
        if ((field<u16>(node, 0x0) & 1) == 0) {
            for (;;) {
                u16 bitIndex = field<u16>(node, 0x2);
                if ((s32)(bitIndex >> 3) >= (s32)nameLength) {
                    s32 v7 = field<s32>(node, 0x4);
                    s32 v8 = nameTree + v7 * 0x14;
                    node = v8 + 8;
                    if ((field<u16>(v8, 0x8) & 1) != 0) break;
                } else if (((s8)name[(bitIndex >> 3)] & lsl(1, 7 - (bitIndex & 7))) != 0) {
                    s32 v9 = field<s32>(node, 0x8);
                    s32 v10 = nameTree + v9 * 0x14;
                    node = v10 + 8;
                    if ((field<u16>(v10, 0x8) & 1) != 0) break;
                } else {
                    s32 v11 = field<s32>(node, 0x4);
                    s32 v12 = nameTree + v11 * 0x14;
                    node = v12 + 8;
                    if ((field<u16>(v12, 0x8) & 1) != 0) break;
                }
            }
        }
        leaf = node + 0xC;
    }
    if (leaf != 0) {
        s32 stringId = field<s32>(leaf, 0x0);
        const char* foundName = NULL;
        if (stringId != -1) {
            s32 v14 = s_0033F514_38->unk4;
            if ((s32)((u8*)s_0033F514_38 + v14) != 0) foundName = (const char*)((u8*)s_0033F514_38 + field<s32>(s_0033F514_38, v14 + stringId * 12 + 0x8) + v14);
        }
        if (strcmp(name, foundName) == 0) return field<s32>(leaf, 0x4);
    }
    return -1;
}

const char* nw::snd::internal::getSoundArchiveString(S_0033F514_38* stringBlock, s32 stringId)
{
    if (stringId != -1) {
        s32 v = stringBlock->unk4;
        if ((s32)((u8*)stringBlock + v) != 0) return (const char*)((u8*)stringBlock + v + field<s32>(stringBlock, v + stringId * 12 + 0x8));
    }
    return NULL;
}
