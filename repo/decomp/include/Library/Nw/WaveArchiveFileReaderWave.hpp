#pragma once

#include "Library/Nw/SoundType.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_0033FEE8_4;
namespace nw { namespace snd { class PlayerInfo; } }
namespace nw { namespace snd { class SequenceSoundInfo; } }
namespace nw { namespace snd { class Sound3DInfo; } }
namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundArchiveFileInfo; } }
namespace nw { namespace snd { class SoundArchiveGroupInfo; } }
namespace nw { namespace snd { class SoundArchivePlayerInfo; } }
namespace nw { namespace snd { class SoundGroupInfo; } }
namespace nw { namespace snd { class SoundInfo; } }
namespace nw { namespace snd { class StreamSoundInfo; } }
namespace nw { namespace snd { class WaveArchiveInfo; } }
namespace nw { namespace snd { class WaveSoundInfo; } }
namespace nw { namespace snd { namespace internal { class RomFileStream; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveFileReader; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveInfoBlock; } } }

// 0x40 bytes, as far as is known
struct S_0033FEE8_4
{
    u8 unk0[0x3c];
    nw::snd::internal::SoundArchiveInfoBlock* unk3C; // 3C
};

// 0x10c bytes, as far as is known
class nw::snd::SoundArchive
{
public:
    SoundArchive(); // 002BAD10
    virtual ~SoundArchive(); // 002BAD34 v00
    virtual void* getFileAddress(u32 fileId) = 0; // v08
    virtual s32 sf0C() = 0; // v0C
    virtual nw::snd::internal::RomFileStream* openStream(void* buffer, u32 bufferSize, s32 startOffset, u32 length) = 0; // v10
    virtual nw::snd::internal::RomFileStream* openExtStream(void* buffer, u32 bufferSize, const char* path, s32 startOffset, u32 length) = 0; // v14
    s32 getItemId(const char* name); // 00240208
    bool readSoundInfo(s32 soundId, nw::snd::SoundInfo* outInfo); // 0034005C
    bool isAvailable(); // 0022AC10
    s32 getPlayerCount(); // 003400D8
    bool readPlayerInfo(u32 playerId, nw::snd::PlayerInfo* outInfo); // 003400F4
    bool readWaveSoundInfo(u32 soundId, nw::snd::WaveSoundInfo* outInfo); // 003401B0
    bool readSoundGroupInfo(u32 soundGroupId, nw::snd::SoundGroupInfo* outInfo); // 0034022C
    bool readStreamSoundInfo(u32 soundId, nw::snd::StreamSoundInfo* outInfo); // 00340270
    bool readWaveArchiveInfo(u32 waveArchiveId, nw::snd::WaveArchiveInfo* outInfo); // 003402C8
    bool readSequenceSoundInfo(u32 soundId, nw::snd::SequenceSoundInfo* outInfo); // 00340424
    bool readSoundArchivePlayerInfo(nw::snd::SoundArchivePlayerInfo* outInfo); // 003404A8
    SoundType getSoundType(u32 soundId); // 0033FF4C
    bool readBankInfo(u32 bankId, s32* outFileId); // 0033FF74
    s32 getItemFileId(u32 itemId); // 00340020
    s32* getWaveArchiveTable(u32 itemId); // 0034030C
    const char* getItemLabel(u32 itemId); // 0033FF04
    void finalize(); // 0022AD80
    bool readSound3DInfo(u32 soundId, nw::snd::Sound3DInfo* outInfo); // 0034012C
    s32 getSoundUserParam(u32 soundId); // 00340188
    void initialize(nw::snd::internal::SoundArchiveFileReader* fileReader); // 002BABB0
    void setExternalFileRoot(const char* path); // 002BABCC
    nw::snd::internal::RomFileStream* openFileStream(u32 fileId, void* buffer, u32 size); // 002BAC68
    bool readFileInfo(u32 fileId, nw::snd::SoundArchiveFileInfo* outInfo); // 0033FFA0
    nw::snd::internal::RomFileStream* openExtStreamImpl(void* buffer, u32 bufferSize, const char* path, s32 startOffset, u32 length); // 0033E084
    s32 getFileNum(); // 0033FEE8
    bool readGroupInfo(u32 groupId, nw::snd::SoundArchiveGroupInfo* outInfo); // 00340030

    nw::snd::internal::SoundArchiveFileReader* mFileReader; // 4
    char mExtFileRoot[256]; // 8
    s32 mFileBlockOffset; // 108
};
