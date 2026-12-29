#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class SoundAmbientParam; } }

// What a sound's surroundings change about it.
// 0x28 bytes, as far as is known
class nw::snd::SoundAmbientParam
{
public:
    f32 mVolume; // 0
    f32 mPitch; // 4
    f32 mPan; // 8
    f32 mSurroundPan; // C
    f32 mFxSend; // 10
    f32 mLpfFreq; // 14
    f32 mBiquadFilterValue; // 18
    s32 mBiquadFilterType; // 1C
    s32 mPriority; // 20
    s32 mUserData; // 24
};
