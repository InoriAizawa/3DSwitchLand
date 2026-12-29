#pragma once

#include "Library/Nw/ResVectorCurveKey.hpp"
#include "Types.hpp"

namespace nw { namespace anim { class ResVectorCurve; } }

// One key for each frame; the first bit of the flags says that there is only one.
// 0x20 bytes, as far as is known
class nw::anim::ResVectorCurve
{
public:
    f32 mStartFrame; // 0
    f32 mEndFrame; // 4
    u8 mPreRepeatMethod; // 8
    u8 mPostRepeatMethod; // 9
    u8 unkA[0x2];
    u32 mFlags; // C
    nw::anim::ResVectorCurveKey mKeys[1]; // 10
};
