#pragma once

#include "Types.hpp"

namespace al { class SeadAudioPlayer; }
namespace sead { class Audio3DMgr; }
namespace sead { class AudioInitializer; }
namespace sead { class AudioPlayer; }
namespace sead { class AudioSystemArg; }
namespace sead { class SoundHeapCtrl; }

// 0x24 bytes
class al::SeadAudioPlayer
{
public:
    SeadAudioPlayer(); // 001CC6C0
    virtual s32 saveHeapState(); // v00
    virtual void loadHeapState(s32 level); // v04
    virtual bool loadItem(s32 itemId, s32 loadFlag); // 001CC4D8 v08
    virtual s32 getHeapLevel(); // v0C
    virtual void initialize(s32 a1); // 001CC5C8 v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    void stopAll(s32 fadeFrames); // 002DC85C
    void finalize(); // 002BA678
    void createSystem(s32 a1); // 002E1628
    void stopPlayer(s32 playerId, s32 fadeFrames); // 001CC4E0
    bool loadSound(s32 itemId, s32 loadFlag); // 0021E774

    s32 unk4; // 4
    sead::AudioInitializer* mAudioInitializer; // 8
    sead::AudioSystemArg* mAudioSystemArg; // C
    sead::Audio3DMgr* mAudio3DMgr; // 10
    sead::AudioPlayer* mAudioPlayer; // 14
    sead::SoundHeapCtrl* mHeapCtrl; // 18
    bool mIsInitialized; // 1C
    u8 unk1D[0x3];
    void* mLoadSoundFunc; // 20
};
