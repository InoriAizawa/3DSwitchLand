#pragma once

#include "Types.hpp"

struct S_002AAD9C;
namespace nw { namespace gfx { class ResTexture; } }
namespace nw { namespace gfx { class ResTextureMapper; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_002AAD9C
{
    nw::gfx::ResTextureMapper* unk0; // 0
};

// Only a mapper for a texture made of pixels has mCommands, which are sent as they are.
// 0x4c bytes, as far as is known
class nw::gfx::ResTextureMapper
{
public:
    u32 mTypeInfo; // 0
    nw::os::IAllocator* mAllocator; // 4
    s32 mTextureOffset; // 8
    s32 mSamplerOffset; // C
    u32 mCommands[14]; // 10
    s32 mCommandsSize; // 48
};

namespace nw { namespace gfx { void setTextureMapperTexture(nw::gfx::ResTextureMapper** mapper, nw::gfx::ResTexture* texture); } } // 002AAD9C
