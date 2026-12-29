#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ViewportRect; } }

// 0x18 bytes, as far as is known
class nw::gfx::ViewportRect
{
public:
    f32 mLeft; // 0
    f32 mTop; // 4
    f32 mRight; // 8
    f32 mBottom; // C
    f32 mNear; // 10
    f32 mFar; // 14
};

extern s32 sDepthScaleCommand;
extern s32 sDepthFormat;
extern f32 sViewportNear;
extern f32 sViewportFar;
