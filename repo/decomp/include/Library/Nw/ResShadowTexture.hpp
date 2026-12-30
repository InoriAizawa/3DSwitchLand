#pragma once

#include "Library/Nw/ResAnim.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResShadowTexture; } }

// 0x44 bytes, as far as is known
class nw::gfx::ResShadowTexture : public nw::gfx::ResPixelBasedTexture
{
public:
    s32 mImageOffset; // 38
    bool mIsPerspective; // 3C
    u8 unk3D[0x3];
    f32 mBias; // 40
};
