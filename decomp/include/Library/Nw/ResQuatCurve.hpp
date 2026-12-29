#pragma once

#include "Library/Nw/ResQuatCurveKey.hpp"
#include "Types.hpp"

namespace nw { namespace anim { class ResQuatCurve; } }

// One key for each frame; the first bit of the flags says that there is only one.
// 0x24 bytes, as far as is known
class nw::anim::ResQuatCurve
{
public:
    f32 mStartFrame; // 0
    f32 mEndFrame; // 4
    u8 mPreRepeatMethod; // 8
    u8 mPostRepeatMethod; // 9
    u8 unkA[0x2];
    u32 mFlags; // C
    nw::anim::ResQuatCurveKey mKeys[1]; // 10
};
