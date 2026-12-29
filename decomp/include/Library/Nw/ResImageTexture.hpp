#pragma once

#include "Library/Nw/ResAnim.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResImageTexture; } }

// 0x3c bytes, as far as is known
class nw::gfx::ResImageTexture : public nw::gfx::ResPixelBasedTexture
{
public:
    s32 mImageOffset; // 38
};
