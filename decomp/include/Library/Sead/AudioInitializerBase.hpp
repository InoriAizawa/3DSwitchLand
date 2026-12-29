#pragma once

#include "Library/Sead/AudioInitializer/SoundArchiveSource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class AudioInitializer; }
namespace sead { class AudioMgr; }

// Loads the sound archive, from the ROM or from memory, and sets up the player with its buffers and its heap.
// 0x24 bytes
class sead::AudioInitializer
{
public:
    AudioInitializer(); // 002E2480
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void loadSoundArchive(sead::AudioMgr* audioMgr); // 002E22B8 v0C
    virtual void setupPlayer(); // 002E23B0 v10
    virtual void vf14(); // 002E247C v14
    void setRomFileArchive(const sead::SafeString& path); // 002E22A0
    void loadSoundArchiveImpl(sead::Heap* heap); // 002E22C4

    SoundArchiveSource mSource; // 4
    u8 unk5[0x3];
    sead::Heap* mHeap; // 8
    u32 mSoundHeapSize; // C
    u32 mExtraStreamBufferSize; // 10
    sead::SafeString mArchivePath; // 14
    void* mArchiveData; // 1C
    sead::AudioMgr* mAudioMgr; // 20
};
