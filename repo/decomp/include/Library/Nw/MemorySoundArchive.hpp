#pragma once

#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Types.hpp"

struct S_002BC364;
namespace nw { namespace snd { class MemorySoundArchive; } }
namespace nw { namespace snd { class SoundArchiveFileInfo; } }
namespace nw { namespace snd { namespace internal { class RomFileStream; } } }

// 0xc bytes, as far as is known
class nw::snd::SoundArchiveFileInfo
{
public:
    s32 mFileSize; // 0
    s32 mOffsetFromFileBlock; // 4
    const char* mExternalFilePath; // 8
};

// 0x20 bytes, as far as is known
struct S_002BC364
{
    s32 unk0; // 0
    u8 unk4; // 4
    u8 unk5[0x7];
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x150 bytes, as far as is known
class nw::snd::MemorySoundArchive : public nw::snd::SoundArchive
{
public:
    MemorySoundArchive(); // 002BC464
    ~MemorySoundArchive(); // 002BC490
    virtual void* getFileAddress(u32 fileId); // 0033E2D8 v08
    virtual nw::snd::internal::RomFileStream* openStream(void* buffer, u32 bufferSize, s32 startOffset, u32 length); // 002BC364 v10
    virtual nw::snd::internal::RomFileStream* openExtStream(void* buffer, u32 bufferSize, const char* path, s32 startOffset, u32 length); // 0033E2C0 v14
    bool initialize(void* data); // 002BC2EC
    void finalize(); // 002BC440
    virtual s32 sf0C() { return 0; } // never called: not in the game, v0C

    void* mData; // 10C
    nw::snd::internal::SoundArchiveFileReader mArchiveReader; // 110
};
