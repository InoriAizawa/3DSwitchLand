#pragma once

#include "Types.hpp"

namespace sead { class AudioMgr; }
namespace sead { class AudioStopper; }

// 0x8 bytes, as far as is known
class sead::AudioStopper
{
public:
    AudioStopper(); // 002DAB04
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual void vf04(); // 002DAB18 v04

    sead::AudioMgr* mAudioMgr; // 4
};
