#pragma once

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class ResTextureSampler; } }

// Both offsets count from their own place in the file; mMapperOffset leads back to the ResTextureMapper.
// 0x1c bytes, as far as is known
class nw::gfx::ResTextureSampler
{
public:
    u8 unk0[0x4];
    s32 mMapperOffset; // 4
    u8 unk8[0x4];
    sead::Color4f mBorderColor; // C
};
