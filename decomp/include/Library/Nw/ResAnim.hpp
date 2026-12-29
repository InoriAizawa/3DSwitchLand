#pragma once

#include "Types.hpp"

struct S_0022E694;
struct S_0022E734_0;
struct S_0022E864;
namespace nw { namespace anim { class ResAnim; } }
namespace nw { namespace gfx { class ResGraphicsFileData; } }
namespace nw { namespace gfx { class ResImageLookupTable; } }
namespace nw { namespace gfx { class ResPixelBasedTexture; } }
namespace nw { namespace gfx { class ResReferenceLookupTable; } }
namespace nw { namespace gfx { class ResReferenceTexture; } }
namespace nw { namespace gfx { class ResolveReferenceResult; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_0022E694
{
    nw::anim::ResAnim* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0022E864
{
    nw::gfx::ResReferenceLookupTable* unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_0022E734_0
{
    s32 unk0; // 0
    u8 unk4[0x18];
    s32 unk1C; // 1C
};

// What a texture, shader or lookup table in another file stands for, looked up by its name in the file that is being set up.
// 0x8 bytes, as far as is known
class nw::gfx::ResolveReferenceResult
{
public:
    void assign(nw::gfx::ResolveReferenceResult* other); // 0022E894

    void* mTarget; // 0
    bool mIsResolved; // 4
    u8 unk5[0x3];
};

// 0x38 bytes, as far as is known
class nw::gfx::ResPixelBasedTexture
{
public:
    u32 mTypeInfo; // 0
    u8 unk4[0x14];
    s32 mHeight; // 18
    s32 mWidth; // 1C
    u8 unk20[0x8];
    s32 mMipmapLevelNum; // 28
    void* mTextureObject; // 2C
    u32 mMemoryArea; // 30
    s32 mHwFormat; // 34
};

namespace nw { namespace gfx { s32 setupAnim(nw::anim::ResAnim** anim, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); } } // 0022E694
namespace nw { namespace gfx { void resolveTextureReference(nw::gfx::ResolveReferenceResult* result, nw::gfx::ResReferenceTexture* reference, nw::gfx::ResGraphicsFileData* file); } } // 0022E734
namespace nw { namespace gfx { nw::gfx::ResImageLookupTable* dereferenceLookupTable(nw::gfx::ResReferenceLookupTable** table); } } // 0022E864
