#pragma once

#include "Library/Sound/MicInput.hpp"
#include "Types.hpp"

// How loud the microphone is, from 0 to 1; what is under 0.06 counts as silence.
// 0x2c bytes
class MicLevelInput : public al::MicInput
{
public:
    MicLevelInput(); // 00138B28
    virtual void update(); // 00138A88 v00
    s32 sumAmplitude(s16* samples, s32 sampleNum); // 00216BA8
    f32 calcLevel(); // 00332C88

    f32 mLevel; // 28
};
