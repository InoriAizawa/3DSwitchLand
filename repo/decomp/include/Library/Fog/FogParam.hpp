#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Types.hpp"

namespace al { class FogParam; }

// 0x20 bytes, as far as is known
class al::FogParam
{
public:
    sead::Color4f mColor; // 0
    f32 mDensity; // 10
    f32 mMinDepth; // 14
    f32 mMaxDepth; // 18
    s32 mInterpoleFrame; // 1C
};
