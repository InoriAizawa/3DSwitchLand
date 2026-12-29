#pragma once

#include "Library/Nw/SoundHandle.hpp"
#include "Types.hpp"

namespace sead { class SoundHandle; }

// Holds on to one sound that plays, to change or stop it; empty when the sound is over.
// 0xc bytes
class sead::SoundHandle
{
public:
    SoundHandle(); // 001C82DC
    virtual nw::snd::SoundHandle* detach(); // 0024C8B0 v00
    virtual void stop(s32 fadeFrames); // 0024C894 v04
    virtual bool isAttached(); // 003316FC v08
    virtual sead::SoundHandle* reset(); // 001C82FC v0C
    void setTempoRatio(f32 ratio); // 001E1780
    bool writeSequenceVariable(s32 varNo, s32 value); // 001E17C0
    bool writeSequenceTrackVariable(s32 trackNo, s32 varNo, s32 value); // 001E1808
    void setVolume(s32 fadeFrames, f32 volume); // 0024C878
    void setFxSend(s32 auxBus, f32 send); // 001E1890
    bool isPaused(); // 00335A18
    void pause(s32 fadeFrames); // 002DA320
    void resume(s32 fadeFrames); // 002DA344
    void setLpfFreq(f32 lpfFreq); // 001E176C

    nw::snd::SoundHandle mHandle; // 4
    s32 unk8; // 8
};
