#pragma once

#include "Types.hpp"

namespace al { class MicInput; }

// Samples the microphone and notices whether something was blown or said into it.
// 0x28 bytes, as far as is known
class al::MicInput
{
public:
    MicInput(u32 bufferSize); // 001CE708
    virtual void update(); // 001CE514 v00
    void init(); // 001CE388
    void start(); // 001CE2D4
    void stop(); // 001CE274
    void finalize(); // 001CE66C

    u8* mBuffer; // 4
    u32 mBufferSize; // 8
    s32 mSampleNum; // C
    s32 mPrevAddress; // 10
    s32 mCurrentAddress; // 14
    bool mIsSampling; // 18
    bool mIsStartFailed; // 19
    bool mIsStopFailed; // 1A
    u8 unk1B[0x1];
    s32 mNoiseMin; // 1C
    s32 mNoiseMax; // 20
    u8 mPrevAmpGain; // 24
    bool mIsActive; // 25
    u8 unk26[0x2];
};
