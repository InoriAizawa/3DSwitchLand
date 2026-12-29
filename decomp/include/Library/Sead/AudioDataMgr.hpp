#pragma once

#include "Library/Nw/SoundFileTable.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace sead { class AudioDataMgr; }
namespace sead { class SoundArchive; }
namespace sead { class SoundHeap; }

// 0x230 bytes
class sead::AudioDataMgr : public nw::snd::SoundDataManager
{
public:
    AudioDataMgr(); // 002E0974
    nw::snd::SoundArchive* getSoundArchive(); // 00240210
    void setSoundHeap(sead::SoundHeap* heap); // 002E05F8
    void finalize(); // 002E062C
    void loadFromRom(const sead::SafeString& path, sead::Heap* heap, bool isStringBlockNeeded); // 002E0684
    void loadFromMemory(void* data, sead::Heap* heap); // 002E0800
    bool loadData(const char* label, u32 loadFlag, u32 loadBlockSize, sead::SoundHeap* heap); // 002E08BC

    sead::SoundArchive* mSoundArchive; // 220
    void* mBuffer; // 224
    sead::SoundHeap* mSoundHeap; // 228
    bool mIsInitialized; // 22C
    u8 unk22D[0x3];
};
