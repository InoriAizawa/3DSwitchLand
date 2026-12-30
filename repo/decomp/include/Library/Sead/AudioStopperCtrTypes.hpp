#pragma once

#include "Library/Sead/AudioStopper.hpp"
#include "Types.hpp"

namespace sead { class AudioMgr; }
namespace sead { class AudioStopperCtr; }

// Both states are 0 (nothing), 1 (waiting for the master volume to reach 0) or 2 (done).
// 0x10 bytes
class sead::AudioStopperCtr : public sead::AudioStopper
{
public:
    AudioStopperCtr(); // 002DE3E0
    virtual void vf04(); // 002DE410 v04
    virtual void initialize(sead::AudioMgr* audioMgr); // 002DAAF8 v08
    virtual void calc(); // 002DE268 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual bool isStopping(); // 0036E5A8 v14
    bool isAnyModuleStopping(); // 0036E080

    u8 mStopState; // 8
    u8 mMuteState; // 9
    u8 unkA[0x2];
    f32 unkC; // C
};
