#pragma once

#include "Types.hpp"

namespace al { class LinearInterpolator; }

// 0x10 bytes
class al::LinearInterpolator
{
public:
    LinearInterpolator(); // 001E67F4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool update(); // 001E67A4 v08
    virtual f32 getValue(); // 0033686C v0C
    void reset(); // 001E6778
    void start(s32 frameNum, f32 start, f32 target); // 001E6794

    f32 mValue; // 4
    f32 mTarget; // 8
    s32 mRestFrame; // C
};
