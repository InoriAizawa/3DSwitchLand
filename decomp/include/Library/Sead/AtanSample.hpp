#pragma once

#include "Types.hpp"

namespace sead { class AtanSample; }

// 0x8 bytes, as far as is known
class sead::AtanSample
{
public:
    s32 mAngle; // 0
    f32 mDelta; // 4
};
