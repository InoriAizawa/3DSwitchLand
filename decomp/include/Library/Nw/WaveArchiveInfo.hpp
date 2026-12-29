#pragma once

#include "Library/Nw/SequenceFileBlockReference.hpp"
#include "Library/Nw/SequenceLabelTable.hpp"
#include "Library/Nw/SoundArchiveInfo.hpp"
#include "Library/Sound/AudioEffect.hpp"
#include "Types.hpp"

struct S_0022AB40__8;
struct S_0022AB40__8_0;
struct S_0022ABB8_0;
struct S_0022ABB8_1C;
struct S_0022ABB8_1C_0;
struct S_0022ABB8_20;
struct S_0022ABB8_20_0;
struct S_0022ABB8_80;
struct S_0022ABB8_94;
struct S_0022ABB8__0;
struct S_0022ABB8__0_0;
struct S_0022ABB8__8;
struct S_0022ABB8__8_0;
struct S_0022B1D8;
struct S_0022C01C_4;
struct S_0022C01C__0;
struct S_002BC590;
struct S_002BF8CC_C;
struct S_002BFCB8_;
struct S_002BFCB8__;
struct S_002C0E20_4;
struct S_002C0F50_4;
struct S_002C1104_4;
struct S_002C897C;
struct S_0033F67C_;
struct S_0033F9CC;
struct S_0034005C_4;
struct S_003400D8_4;
struct S_003400F4__4;
struct S_00340270__4;
struct S_003404A8__4;
namespace nw { namespace snd { class PlayerInfo; } }
namespace nw { namespace snd { class SequenceDataInfo; } }
namespace nw { namespace snd { class SequenceSoundInfo; } }
namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundArchivePlayerInfo; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { class SoundGroupInfo; } }
namespace nw { namespace snd { class SoundInfo; } }
namespace nw { namespace snd { class SoundPlayer; } }
namespace nw { namespace snd { class StreamSoundInfo; } }
namespace nw { namespace snd { class WaveArchiveInfo; } }
namespace nw { namespace snd { class WaveSoundInfo; } }
namespace nw { namespace snd { namespace internal { class AmbientInfo; } } }
namespace nw { namespace snd { namespace internal { class SequenceDataBlock; } } }
namespace nw { namespace snd { namespace internal { class SequenceFileHeader; } } }
namespace nw { namespace snd { namespace internal { class SequenceLabelBlock; } } }
namespace nw { namespace snd { namespace internal { class SequenceSoundFileReader; } } }
namespace nw { namespace snd { namespace internal { class SequenceSoundLoadInfo; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveInfoBlock; } } }
namespace nw { namespace snd { namespace internal { class SoundArchivePlayerEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveSequenceEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveWaveArchiveEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveWaveEntry; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundCallback; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundLoadInfo; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundStartInfo; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundStartInfo; } } } }
namespace nw { namespace ut { namespace internal { class LinkListNode; } } }

// 0xc bytes, as far as is known
class nw::snd::WaveArchiveInfo
{
public:
    s32 mFileId; // 0
    s32 mWaveCount; // 4
    bool mIsLoadIndividual; // 8
    u8 unk9[0x3];
};

// 0xc bytes, as far as is known
class nw::snd::internal::SequenceSoundFileReader
{
public:
    SequenceSoundFileReader(nw::snd::internal::SequenceFileHeader* file); // 0022AB40
    bool getOffsetByLabel(const char* label, u32* outOffset); // 0033F9CC

    nw::snd::internal::SequenceFileHeader* mHeader; // 0
    u8* mSequenceData; // 4
    nw::snd::internal::SequenceLabelTable* mLabelTable; // 8
};

// 0xc bytes, as far as is known
struct S_0022ABB8__8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0022B1D8
{
    S_0022B1D8* unk0; // 0
};

// 0x18 bytes, as far as is known
class nw::snd::SoundInfo
{
public:
    s32 mFileId; // 0
    u32 mPlayerId; // 4
    s32 mActorPlayerId; // 8
    s32 mPlayerPriority; // C
    s32 mVolume; // 10
    u8 mPanMode; // 14
    u8 mPanCurve; // 15
    bool mIsFrontBypass; // 16
    u8 unk17[0x1];
};

// 0x14 bytes, as far as is known
struct S_0022ABB8_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x1c bytes, as far as is known
class nw::snd::SequenceSoundInfo
{
public:
    s32 mStartOffset; // 0
    s32 mBankIds[4]; // 4
    u32 mAllocateTrackFlags; // 14
    u8 mChannelPriority; // 18
    bool mIsReleasePriorityFix; // 19
    u8 unk1A[0x2];
};

// 0x18 bytes, as far as is known
class nw::snd::SequenceDataInfo
{
public:
    void* mSequenceData; // 0
    const char* mStartLabel; // 4
    s32 mBankIds[4]; // 8
};

// 0x4 bytes, as far as is known
class nw::snd::StreamSoundInfo
{
public:
    u16 mAllocateTrackFlags; // 0
    u16 mAllocateChannelCount; // 2
};

// 0xc bytes, as far as is known
class nw::snd::WaveSoundInfo
{
public:
    s32 mIndex; // 0
    s32 mAllocateTrackCount; // 4
    u8 mChannelPriority; // 8
    bool mIsReleasePriorityFix; // 9
    u8 unkA[0x2];
};

// 0x4 bytes, as far as is known
struct S_0022C01C__0
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
class nw::snd::PlayerInfo
{
public:
    s32 mPlayableSoundCount; // 0
    s32 mHeapSize; // 4
};

// 0x4 bytes, as far as is known
struct S_002BC590
{
    nw::snd::SoundPlayer* unk0; // 0
};

// 0x1c bytes, as far as is known
class nw::snd::SoundArchivePlayerInfo
{
public:
    s32 mSequenceSoundCount; // 0
    s32 mSequenceTrackCount; // 4
    s32 mStreamSoundCount; // 8
    s32 mStreamTrackCount; // C
    s32 mStreamChannelCount; // 10
    s32 mWaveSoundCount; // 14
    s32 mWaveTrackCount; // 18
};

// 0x14 bytes, as far as is known
class nw::snd::internal::driver::WaveSoundStartInfo
{
public:
    s32 mIndex; // 0
    u8 mStartOffsetType; // 4
    u8 unk5[0x3];
    s32 mStartOffset; // 8
    nw::snd::internal::WaveSoundCallback* mCallback; // C
    s32 mCallbackArg; // 10
};

// 0xc bytes, as far as is known
class nw::snd::internal::WaveSoundLoadInfo
{
public:
    nw::snd::SoundArchive* mSoundArchive; // 0
    nw::snd::SoundDataManager* mSoundDataManager; // 4
    nw::snd::internal::LoadItemInfo* mWaveSoundData; // 8
};

// 0x10 bytes, as far as is known
class nw::snd::internal::SequenceSoundLoadInfo
{
public:
    nw::snd::SoundArchive* mSoundArchive; // 0
    nw::snd::SoundDataManager* mSoundDataManager; // 4
    nw::snd::internal::LoadItemInfo* mSequenceData; // 8
    nw::snd::internal::LoadItemInfo* mBanks; // C
};

// 0x8 bytes, as far as is known
struct S_002BFCB8_
{
    s32 unk0; // 0
    nw::snd::internal::SequenceFileHeader* unk4; // 4
};

// 0x1c bytes, as far as is known
struct S_002BF8CC_C
{
    nw::snd::internal::LoadItemInfo unk0; // 0
    s32 unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    u8 unk14[0x4];
    s32 unk18; // 18
};

// 0xc bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundStartInfo
{
public:
    s32 mSequenceOffset; // 0
    u8 mStartOffsetType; // 4
    u8 unk5[0x3];
    s32 mStartOffset; // 8
};

// 0x10 bytes, as far as is known
struct S_0022ABB8__0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_0022ABB8_20_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0022ABB8_1C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x20 bytes, as far as is known
struct S_002BFCB8__
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
    u8 unk18[0x4];
    s32 unk1C; // 1C
};

// 0xc bytes, as far as is known
class nw::snd::SoundGroupInfo
{
public:
    s32 mStartId; // 0
    s32 mEndId; // 4
    s32 mFileIdTable; // 8
};

// 0x4 bytes, as far as is known
struct S_002C897C
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class nw::snd::internal::SoundArchivePlayerEntry
{
public:
    s32 getHeapSize(); // 0033EFF8

    s32 mPlayableSoundCount; // 0
    nw::snd::internal::OptionalParameters mOptions; // 4
};

// 0xc bytes, as far as is known
class nw::snd::internal::SoundArchiveWaveEntry
{
public:
    s32 getChannelPriority(); // 0033F4C4
    bool isReleasePriorityFix(); // 0033F4EC

    s32 mIndex; // 0
    s32 mAllocateTrackCount; // 4
    nw::snd::internal::OptionalParameters mOptions; // 8
};

// 0xc bytes, as far as is known
class nw::snd::internal::SoundArchiveWaveArchiveEntry
{
public:
    s32 getWaveCount(); // 0033F65C

    s32 mFileId; // 0
    bool mIsLoadIndividual; // 4
    u8 unk5[0x3];
    nw::snd::internal::OptionalParameters mOptions; // 8
};

// 0x10 bytes, as far as is known
class nw::snd::internal::SoundArchiveSequenceEntry
{
public:
    void getBankIds(s32* outBankIds); // 0033F67C
    s32 getStartOffset(); // 0033F6D8
    s32 getChannelPriority(); // 0033F6F8
    bool isReleasePriorityFix(); // 0033F720

    u8 unk0[0x4];
    u32 mBankTableOffset; // 4
    s32 mAllocateTrackFlags; // 8
    nw::snd::internal::OptionalParameters mOptions; // C
};

// 0x10 bytes, as far as is known
struct S_0033F67C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0033F9CC
{
    s32 unk0; // 0
};

// 0x40 bytes, as far as is known
struct S_0034005C_4
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_003400D8_4
{
    u8 unk0[0x3c];
    nw::snd::internal::SoundArchiveInfoBlock* unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_003400F4__4
{
    u8 unk0[0x3c];
    nw::snd::internal::SoundArchiveInfoBlock* unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_00340270__4
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_003404A8__4
{
    u8 unk0[0x3c];
    nw::snd::internal::SoundArchiveInfoBlock* unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_0022ABB8__8
{
    S_0022ABB8__8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0022C01C_4
{
    nw::ut::internal::LinkListNode* unk0; // 0
};

// The file of a sequence (signature CSEQ): block 0x5000 holds the sequence data, block 0x5001 the labels' names and places.
// 0x2c bytes, as far as is known
class nw::snd::internal::SequenceFileHeader
{
public:
    u32 mSignature; // 0
    u16 mByteOrder; // 4
    u16 mHeaderSize; // 6
    u32 mVersion; // 8
    u32 mFileSize; // C
    u16 mBlockCount; // 10
    u8 unk12[0x2];
    nw::snd::internal::SequenceFileBlockReference mBlocks[2]; // 14
};

// 0x4 bytes, as far as is known
struct S_0022ABB8__0
{
    S_0022ABB8__0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0022ABB8_94
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0022ABB8_80
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0022ABB8_20
{
    S_0022ABB8_20_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0022ABB8_1C
{
    S_0022ABB8_1C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002C0E20_4
{
    S_002C0E20_4* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002C0F50_4
{
    S_002C0F50_4* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002C1104_4
{
    S_002C1104_4* unk0; // 0
};

// 0xc bytes, as far as is known
class nw::snd::internal::SequenceDataBlock
{
public:
    u32 mSignature; // 0
    u32 mSize; // 4
    u8 mSequenceData[4]; // 8
};

// 0x14 bytes, as far as is known
class nw::snd::internal::SequenceLabelBlock
{
public:
    u32 mSignature; // 0
    u32 mSize; // 4
    nw::snd::internal::SequenceLabelTable mTable; // 8
};

// 0xc bytes, as far as is known
struct S_0022AB40__8
{
    S_0022AB40__8_0* unk0; // 0
    u8 unk4[0x8];
};

// 0xc bytes, as far as is known
struct S_0022AB40__8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x14 bytes, as far as is known
class nw::snd::internal::AmbientInfo
{
public:
    S_0022ABB8__0* mParamUpdateCallback; // 0
    s32 mArgUpdateCallback; // 4
    S_0022ABB8__8* mArgAllocator; // 8
    void* mArg; // C
    s32 mArgSize; // 10
};

s32 strncmp(const char* a, const char* b, u32 length); // 0022C068
namespace nw { namespace snd { namespace internal { u32 parseAllocateTracks(void* sequenceData, u32 offset, u32* outTracks); } } } // 002C897C
namespace nw { namespace snd { namespace internal { nw::snd::internal::SequenceDataBlock* getSequenceDataBlock(nw::snd::internal::SequenceFileHeader* header); } } } // 0033F8FC
namespace nw { namespace snd { namespace internal { nw::snd::internal::SequenceLabelBlock* getSequenceLabelBlock(nw::snd::internal::SequenceFileHeader* header); } } } // 0033F960
