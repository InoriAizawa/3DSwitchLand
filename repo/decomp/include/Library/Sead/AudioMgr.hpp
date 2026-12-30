#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class AudioInitializer; }
namespace sead { class AudioMgr; }
namespace sead { class AudioPlayerBase; }
namespace sead { class AudioStopper; }
namespace sead { class AudioSystemArg; }
namespace sead { class AudioSystemCtr; }

// The virtual functions of sead::AudioMgr, which owns the sound system, its player and the modules that are updated with them.
// 0x3c bytes, as far as is known
class sead::AudioMgr
{
public:
    virtual ~AudioMgr(); // 002F2554 v00
    void finalize(); // 002F2294
    static sead::AudioMgr* createInstance(sead::Heap* heap); // 002F211C
    void calc(); // 002F2204
    void initialize(sead::AudioSystemArg* arg, sead::Heap* heap); // 002F2344

    u8 unk4[0x10];
    sead::AudioSystemCtr* mAudioSystem; // 14
    sead::AudioStopper* mAudioStopper; // 18
    sead::AudioPlayerBase* mAudioPlayer; // 1C
    sead::AudioInitializer* mInitializer; // 20
    sead::ListNode mModuleList; // 24
    s32 mModuleNum; // 2C
    s32 mModuleListOffset; // 30
    sead::Heap* mHeap; // 34
    bool mIsInitialized; // 38
    u8 unk39[0x3];
};
