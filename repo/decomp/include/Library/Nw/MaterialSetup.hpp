#pragma once

#include "Types.hpp"

struct S_002A92D0;
namespace nw { namespace gfx { class ResGraphicsFileData; } }
namespace nw { namespace gfx { class ResMaterial; } }
namespace nw { namespace gfx { class ResMaterialData; } }
namespace nw { namespace gfx { class ResReferenceShader; } }
namespace nw { namespace gfx { class ResShader; } }
namespace nw { namespace gfx { class ResTexture; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
class nw::gfx::ResMaterial
{
public:
    nw::gfx::ResMaterialData* mData; // 0
};

// 0x4 bytes, as far as is known
struct S_002A92D0
{
    nw::gfx::ResTexture* unk0; // 0
};

// A shader by its name; mTargetOffset leads to it once it was found.
// 0x20 bytes, as far as is known
class nw::gfx::ResReferenceShader
{
public:
    u32 mTypeInfo; // 0
    u8 unk4[0x14];
    s32 mNameOffset; // 18
    s32 mTargetOffset; // 1C
};

// 0x4 bytes, as far as is known
class nw::gfx::ResTexture
{
public:
    u32 mTypeInfo; // 0
};

namespace nw { namespace gfx { s32 setupTexture(nw::gfx::ResTexture** texture); } } // 002A92D0
namespace nw { namespace gfx { s32 setupMaterialShader(nw::gfx::ResMaterial* material, nw::os::IAllocator* allocator, nw::gfx::ResShader* shader, nw::gfx::ResGraphicsFileData* file); } } // 002A9348
namespace nw { namespace gfx { s32 setupMaterialTextureMappers(nw::gfx::ResMaterial* material, nw::os::IAllocator* allocator, nw::gfx::ResMaterialData* data, nw::gfx::ResGraphicsFileData* file); } } // 002A94A4
namespace nw { namespace gfx { void bindMaterialShaderParameters(nw::gfx::ResMaterial* material, s32* symbolsBegin, s32* symbolsEnd); } } // 002A9810
namespace nw { namespace gfx { void updateFragmentLightingTableHash(nw::gfx::ResMaterial* material); } } // 002A98FC
