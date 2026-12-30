#pragma once

#include "Types.hpp"

struct S_002ABE20;
struct S_002AC224;
struct S_002AC224_;
namespace nw { namespace gfx { class ResFragmentLightingTable; } }
namespace nw { namespace gfx { class ResGraphicsFileData; } }
namespace nw { namespace gfx { class ResReferenceShader; } }
namespace nw { namespace gfx { class ResolveReferenceResult; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_002ABE20
{
    nw::gfx::ResFragmentLightingTable* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AC224_
{
    nw::gfx::ResFragmentLightingTable* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_002AC224
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
class nw::gfx::ResFragmentLightingTable
{
public:
    s32 mReflectanceROffset; // 0
    s32 mReflectanceGOffset; // 4
    s32 mReflectanceBOffset; // 8
    s32 mDistribution0Offset; // C
    s32 mDistribution1Offset; // 10
    s32 mFresnelOffset; // 14
};

namespace nw { namespace gfx { void resolveShaderReferenceInFile(nw::gfx::ResolveReferenceResult* result, nw::gfx::ResReferenceShader* reference, nw::gfx::ResGraphicsFileData* file); } } // 002ABCF0
namespace nw { namespace gfx { s32 setupFragmentLightingTable(nw::gfx::ResFragmentLightingTable** table, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); } } // 002ABE20
namespace nw { namespace gfx { void cleanupFragmentLightingTable(nw::gfx::ResFragmentLightingTable** table); } } // 002AC224
