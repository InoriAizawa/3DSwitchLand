#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class AnimFrameController; } }

// Advances the frame of an animation; the play policy is the function that says what comes after the last frame.
// 0x20 bytes, as far as is known
class nw::gfx::AnimFrameController
{
public:
    u8 unk0[0x4];
    f32 mFrame; // 4
    f32 mLastFrame; // 8
    f32 mStepFrame; // C
    f32 mStartFrame; // 10
    f32 mEndFrame; // 14
    void* mPlayPolicy; // 18
    void* mUserData; // 1C
};
