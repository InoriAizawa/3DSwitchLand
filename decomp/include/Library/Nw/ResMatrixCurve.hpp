#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace anim { class ResMatrixCurve; } }

// One matrix for each frame.
// 0x3c bytes, as far as is known
class nw::anim::ResMatrixCurve
{
public:
    f32 mStartFrame; // 0
    f32 mEndFrame; // 4
    u8 mPreRepeatMethod; // 8
    u8 mPostRepeatMethod; // 9
    u8 unkA[0x2];
    sead::Matrix34f mMatrices[1]; // C
};
