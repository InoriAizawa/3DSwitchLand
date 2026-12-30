#pragma once

#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Library/Rail/RailRiderIsReachedStart.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class RomSoundArchive; } }
namespace nw { namespace snd { namespace internal { class RomFileStream; } } }

// A sound archive in a file of the ROM; reads what is asked for from the file.
// 0x16c bytes, as far as is known
class nw::snd::RomSoundArchive : public nw::snd::SoundArchive
{
public:
    RomSoundArchive(); // 002BB790
    ~RomSoundArchive(); // 002BB7EC
    virtual void* getFileAddress(u32 fileId); // 0033E208 v08
    virtual nw::snd::internal::RomFileStream* openStream(void* buffer, u32 bufferSize, s32 startOffset, u32 length); // 002BB488 v10
    virtual nw::snd::internal::RomFileStream* openExtStream(void* buffer, u32 bufferSize, const char* path, s32 startOffset, u32 length); // 0033E194 v14
    void close(); // 0022AD38
    bool loadHeader(void* buffer, u32 size); // 002BB3EC
    bool loadLabelStringData(void* buffer, u32 size); // 002BB568
    bool open(const char* path); // 002BB60C
    virtual s32 sf0C() { return 0; } // never called: not in the game, v0C

    nw::snd::internal::SoundArchiveFileReader mArchiveReader; // 10C
    u8 unk14C[0x4];
    nn::fs::FileInputStream mFile; // 150
    bool mIsOpened; // 168
    u8 unk169[0x3];
};
