#pragma once

#include "Library/Nw/ResTextureCombiner.hpp"
#include "Types.hpp"

struct S_002AAEE8;
struct S_002AAF34;
struct S_002AAF64;
struct S_002AB228;
namespace nw { namespace gfx { class ResFragmentShader; } }
namespace nw { namespace gfx { class ResGraphicsFileData; } }
namespace nw { namespace gfx { class ResTextureMapper; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_002AAEE8
{
    nw::gfx::ResTextureMapper* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AAF34
{
    nw::gfx::ResTextureMapper* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AAF64
{
    nw::gfx::ResFragmentShader* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AB228
{
    nw::gfx::ResFragmentShader* unk0; // 0
};

// 0xf4 bytes, as far as is known
class nw::gfx::ResFragmentShader
{
public:
    u8 unk0[0x10];
    u32 mFlags; // 10
    s32 mLayerConfig; // 14
    s32 mFresnelConfig; // 18
    s32 mBumpTexture; // 1C
    s32 mBumpMode; // 20
    s32 mIsBumpRenormalize; // 24
    s32 mLightingTableOffset; // 28
    nw::gfx::ResTextureCombiner mTextureCombiners[6]; // 2C
    u32 mAlphaTestCommands[2]; // D4
    u32 mCombinerBufferCommands[6]; // DC
};

namespace nw { namespace gfx { s32 setupTextureMapper(nw::gfx::ResTextureMapper** textureMapper, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); } } // 002AAEE8
namespace nw { namespace gfx { void cleanupTextureMapper(nw::gfx::ResTextureMapper** textureMapper); } } // 002AAF34
namespace nw { namespace gfx { bool disableLayersWithoutTables(nw::gfx::ResFragmentShader** fragmentShader); } } // 002AAF64
namespace nw { namespace gfx { s32 setupFragmentShader(nw::gfx::ResFragmentShader** fragmentShader, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); } } // 002AB1E0
namespace nw { namespace gfx { void cleanupFragmentShader(nw::gfx::ResFragmentShader** fragmentShader); } } // 002AB228
