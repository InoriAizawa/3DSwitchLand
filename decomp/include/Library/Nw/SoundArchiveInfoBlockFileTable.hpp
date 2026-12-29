#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class SoundArchivePlayerInfo; } }
namespace nw { namespace snd { namespace internal { class SoundArchiveBankEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveFileEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveGroupEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveInfoBlock; } } }
namespace nw { namespace snd { namespace internal { class SoundArchivePlayerEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveSoundEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveSoundGroupEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveWaveArchiveEntry; } } }

// 0x40 bytes, as far as is known
class nw::snd::internal::SoundArchiveInfoBlock
{
public:
    nw::snd::internal::SoundArchivePlayerEntry* getPlayerInfo(u32 playerId); // 0033F218
    nw::snd::internal::SoundArchiveWaveArchiveEntry* getWaveArchiveInfo(u32 waveArchiveId); // 0033F460
    nw::snd::SoundArchivePlayerInfo* getSoundArchivePlayerInfo(); // 0033F4A0
    s32* getPlayerTable(); // 0033F4AC
    s32* getSoundGroupTable(); // 0033F4B8
    nw::snd::internal::SoundArchiveSoundEntry* getSoundInfo(u32 soundId); // 00214A24
    nw::snd::internal::SoundArchiveSoundGroupEntry* getSoundGroupInfo(u32 soundGroupId); // 002149B8
    s32 getItemFileId(u32 itemId); // 0033F0A4
    nw::snd::internal::SoundArchiveBankEntry* getBankInfo(u32 bankId); // 0033F018
    nw::snd::internal::SoundArchiveFileEntry* getFileInfo(u32 fileId); // 0033F04C
    nw::snd::internal::SoundArchiveGroupEntry* getGroupInfo(u32 groupId); // 0033F070
    s32 getItemStringId(u32 itemId); // 0033F24C
    s32* getFileTable(); // 0033F494

    u8 unk0[0x4];
    s32 mSoundTableOffset; // 4
    u8 unk8[0x4];
    s32 mSoundGroupTableOffset; // C
    u8 unk10[0x4];
    s32 mBankTableOffset; // 14
    u8 unk18[0x4];
    s32 mWaveArchiveTableOffset; // 1C
    u8 unk20[0x4];
    s32 mGroupTableOffset; // 24
    u8 unk28[0x4];
    s32 mPlayerTableOffset; // 2C
    u8 unk30[0x4];
    s32 mFileTableOffset; // 34
    u8 unk38[0x4];
    s32 mArchivePlayerInfoOffset; // 3C
};
