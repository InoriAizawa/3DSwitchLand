#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class ResFrustumProjectionUpdater; } }

// 0x1c bytes, as far as is known
class nw::gfx::ResFrustumProjectionUpdater
{
public:
    u32 mTypeInfo; // 0
    f32 mNear; // 4
    f32 mFar; // 8
    f32 mAspectRatio; // C
    f32 mHeight; // 10
    f32 mCenterX; // 14
    f32 mCenterY; // 18
};
