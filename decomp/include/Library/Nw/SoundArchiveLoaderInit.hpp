#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundMemoryAllocatable; } }
namespace nw { namespace snd { namespace internal { class SoundArchiveLoader; } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// Loads sounds, banks, wave archives and groups from the sound archive, with all that they need.
// 0x20c bytes, as far as is known
class nw::snd::internal::SoundArchiveLoader
{
public:
    SoundArchiveLoader(); // 002C0DF4
    virtual s32 sf00() { return 0; } // never called: not in the game, v00
    virtual s32 sf04() { return 0; } // never called: not in the game, v04
    virtual void* setFileAddress(u32 fileId, void* address) { return NULL; } // v08
    virtual void* getFileAddressFromTable(u32 fileId) { return NULL; } // v0C
    virtual void* getFileAddress(u32 fileId) { return NULL; } // v10
    void* getFileAddressFromArchive(u32 fileId); // 0033FAD0
    void setupWaveArchiveTable(u32 waveArchiveId, nw::snd::SoundMemoryAllocatable* allocator); // 00229994
    bool loadSingleWave(u32 waveArchiveId, s32 waveIndex, nw::snd::SoundMemoryAllocatable* allocator, u32 loadBlockSize); // 00229B80
    void* loadWaveArchiveTable(u32 waveArchiveId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadBlockSize); // 002C0558
    s32 readFile(u32 fileId, void* buffer, u32 size, s32 offset, u32 loadBlockSize); // 00229CEC
    bool loadBank(u32 bankId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize); // 00229E98
    void* loadFile(u32 fileId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadBlockSize, bool isDeviceMemoryNeeded); // 0022A1B4
    void* getFileAddressOfItem(u32 itemId); // 0022A328
    bool loadItem(u32 itemId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize); // 0022A3FC
    bool loadWaveArchiveByBankFile(void* bankFile, nw::snd::SoundMemoryAllocatable* allocator); // 002C0C04
    bool loadWaveArchiveByWaveSoundFile(void* waveSoundFile, s32 index, nw::snd::SoundMemoryAllocatable* allocator); // 002C0D20
    bool loadWaveSound(u32 soundId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize, u32 waveSoundSetId); // 002BFFC4
    bool loadSoundGroup(u32 soundGroupId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize); // 002C0164
    bool loadSequenceSound(u32 soundId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize); // 002C038C
    bool loadWaveArchive(u32 waveArchiveId, s32 waveIndex, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize); // 002C0490
    bool postProcessGroupFile(nw::ut::BinaryFileHeader* groupFile, nw::snd::SoundMemoryAllocatable* allocator, u32 loadBlockSize); // 002C06EC
    bool loadItemByLabel(const char* label, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlag, u32 loadBlockSize); // 002C0DBC
    bool isAvailable(); // 0033FAA4
    void setSoundArchive(nw::snd::SoundArchive* soundArchive); // 002C0384

    nw::snd::SoundArchive* mSoundArchive; // 4
    u8 mStreamBuffer[512]; // 8
    u16 mLoadingCount; // 208
    bool mIsCanceled; // 20A
    u8 unk20B[0x1];
};
