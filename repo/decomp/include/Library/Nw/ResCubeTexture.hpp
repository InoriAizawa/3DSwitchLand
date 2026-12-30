#pragma once

#include "Library/Nw/ResAnim.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResCubeTexture; } }

// 0x50 bytes, as far as is known
class nw::gfx::ResCubeTexture : public nw::gfx::ResPixelBasedTexture
{
public:
    s32 mImageOffsets[6]; // 38
};
