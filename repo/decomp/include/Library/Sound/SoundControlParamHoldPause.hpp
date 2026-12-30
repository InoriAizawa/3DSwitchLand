#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace al { class SoundControlParam; }

// How something is to sound: what is above it is multiplied in, or the stronger of the two is taken.
// 0x24 bytes, as far as is known
class al::SoundControlParam
{
public:
    SoundControlParam(); // 001BCCFC
    void reset(); // 0025152C
    void combine(const al::SoundControlParam& param); // 001BCB24
    void copy(const al::SoundControlParam& param); // 001BCC50
    bool updatePause(); // 001BCBF0
    bool holdPause(); // 001BCC28

    f32 mVolume; // 0
    f32 mPitch; // 4
    f32 mLpfFreq; // 8
    f32* mFxSends[2]; // C
    bool mIsPause; // 14
    u8 unk15[0x3];
    s32 mPauseFadeFrames; // 18
    s32 mResumeFadeFrames; // 1C
    s32 mPauseHoldFrames; // 20
};
