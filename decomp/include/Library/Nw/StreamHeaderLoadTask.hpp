#pragma once

#include "Library/Nw/StreamFileBlockReference.hpp"
#include "Library/Nw/TaskManagerExecute.hpp"
#include "Types.hpp"

struct S_C_003D8F88_1C;
struct S_C_003D8F9C_18;
namespace nn { namespace snd { class AdpcmContext; } }
namespace nw { namespace snd { namespace internal { class StreamChannelTable; } } }
namespace nw { namespace snd { namespace internal { class StreamDataInfo; } } }
namespace nw { namespace snd { namespace internal { class StreamFileChannelInfo; } } }
namespace nw { namespace snd { namespace internal { class StreamFileHeader; } } }
namespace nw { namespace snd { namespace internal { class StreamFileInfo; } } }
namespace nw { namespace snd { namespace internal { class StreamFileTrackInfo; } } }
namespace nw { namespace snd { namespace internal { class StreamSoundFileReader; } } }
namespace nw { namespace snd { namespace internal { class StreamTrackTable; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamHeaderLoadTask; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamSoundFileLoader; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamTrackInfo; } } } }

// 0x38 bytes, as far as is known
class nw::snd::internal::StreamFileHeader
{
public:
    s32 getInfoBlockSize(); // 0033ECE0
    s32 getDataBlockOffset(); // 0033ED18
    s32 getInfoBlockOffset(); // 0033ED58
    s32 getSeekBlockOffset(); // 0033ED90

    u32 mSignature; // 0
    u8 unk4[0x4];
    u32 mVersion; // 8
    u8 unkC[0x8];
    nw::snd::internal::StreamFileBlockReference mBlocks[3]; // 14
};

// 0x8 bytes, as far as is known
class nw::snd::internal::StreamSoundFileReader
{
public:
    StreamSoundFileReader(); // 002C15F8
    void initialize(nw::snd::internal::StreamFileHeader* header); // 002C15A4
    bool isValidFile(nw::snd::internal::StreamFileHeader* header); // 0033FD3C
    bool readStreamDataInfo(nw::snd::internal::StreamDataInfo* outInfo); // 0033FD64
    bool readTrackInfo(nw::snd::internal::driver::StreamTrackInfo* outInfo, s32 index); // 0033FD94
    bool readAdpcmInfo(u16* outCoefficients, nn::snd::AdpcmContext* outLoopContext, s32 channel); // 0033FE24

    nw::snd::internal::StreamFileHeader* mHeader; // 0
    nw::snd::internal::StreamFileInfo* mInfo; // 4
};

// 0xc bytes, as far as is known
class nw::snd::internal::driver::StreamSoundFileLoader
{
public:
    bool loadFileHeader(void* buffer, u32 size); // 002C13C8
    bool readSeekBlockData(u16* outYn1, u16* outYn2, s32 blockIndex, s32 channelCount); // 002C14B4
    s32 getTrackCount(); // 0033FC74
    bool readStreamDataInfo(nw::snd::internal::StreamDataInfo* outInfo); // 0033FC9C
    s32 getChannelCount(); // 0033FCC4
    bool readTrackInfo(nw::snd::internal::driver::StreamTrackInfo* outInfo, s32 index); // 0033FCEC
    bool readAdpcmInfo(u16* outCoefficients, nn::snd::AdpcmContext* outLoopContext, s32 channel); // 0033FD14

    S_C_003D8F88_1C* mStream; // 0
    nw::snd::internal::StreamSoundFileReader mReader; // 4
};

// 0x87 bytes, as far as is known
struct S_C_003D8F9C_18
{
    u8 unk0[0x86];
    u8 unk86; // 86
};

// 0x8 bytes, as far as is known
class nw::snd::internal::StreamTrackTable
{
public:
    nw::snd::internal::StreamFileTrackInfo* getTrackInfo(s32 index); // 0033EE58

    s32 mTrackCount; // 0
    u8 unk4[0x4];
};

// 0x8 bytes, as far as is known
class nw::snd::internal::StreamChannelTable
{
public:
    nw::snd::internal::StreamFileChannelInfo* getChannelInfo(s32 index); // 0033EE88

    s32 mChannelCount; // 0
    u8 unk4[0x4];
};

// 0x8 bytes, as far as is known
class nw::snd::internal::StreamFileChannelInfo
{
public:
    void* getAdpcmInfo(); // 0033EDD0

    u16 mAdpcmInfoTypeId; // 0
    u8 unk2[0x2];
    s32 mAdpcmInfoOffset; // 4
};

// 0x18 bytes, as far as is known
class nw::snd::internal::StreamFileInfo
{
public:
    nw::snd::internal::StreamTrackTable* getTrackTable(); // 0033EDF0
    nw::snd::internal::StreamDataInfo* getStreamInfo(); // 0033EE14
    nw::snd::internal::StreamChannelTable* getChannelTable(); // 0033EE34

    u16 mStreamInfoTypeId; // 0
    u8 unk2[0x2];
    s32 mStreamInfoOffset; // 4
    u16 mTrackTableTypeId; // 8
    u8 unkA[0x2];
    s32 mTrackTableOffset; // C
    u16 mChannelTableTypeId; // 10
    u8 unk12[0x2];
    s32 mChannelTableOffset; // 14
};

// Reads a stream's header and sends what is in it to the player.
// 0x2c bytes, as far as is known
class nw::snd::internal::driver::StreamHeaderLoadTask : public nw::snd::internal::Task
{
public:
    virtual void execute(); // 002C55BC v08
    bool loadHeader(); // 002C5378

    nw::snd::internal::driver::StreamSoundPlayer* mPlayer; // 18
    S_C_003D8F88_1C* mStream; // 1C
    u8 mStartOffsetType; // 20
    u8 unk21[0x3];
    s32 mStartOffset; // 24
    u16 mRequestIndex; // 28
    u8 unk2A[0x2];
};

// 0x5 bytes, as far as is known
class nw::snd::internal::driver::StreamTrackInfo
{
public:
    u8 mVolume; // 0
    u8 mPan; // 1
    u8 mChannelCount; // 2
    u8 mChannelIndices[2]; // 3
};
