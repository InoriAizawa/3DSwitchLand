#pragma once

#include "Types.hpp"

struct S_002AA13C_0;
struct S_002AC67C;
struct S_002AC99C;
struct S_002AD134_0;
struct S_002AD244;
struct S_002AD244__0;
struct S_002AD3C4_0;
namespace nw { namespace gfx { class ResCubeTexture; } }
namespace nw { namespace gfx { class ResGraphicsFileData; } }
namespace nw { namespace gfx { class ResImageTexture; } }
namespace nw { namespace gfx { class ResReferenceTexture; } }
namespace nw { namespace gfx { class ResShadowTexture; } }
namespace nw { namespace gfx { class ResTexture; } }
namespace nw { namespace gfx { class ResTextureMapper; } }
namespace nw { namespace gfx { class TextureMapperSetupTable; } }
namespace nw { namespace os { class IAllocator; } }

// 0xc bytes, as far as is known
struct S_002AA13C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x20 bytes, as far as is known
struct S_002AC67C
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x1c bytes, as far as is known
struct S_002AC99C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x8];
    S_002AC99C* unk18; // 18
};

// 0x10 bytes, as far as is known
struct S_002AD244__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_002AD244
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_002AD134_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_002AD3C4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// No class: a table of the functions that set up, clean up, copy and free the texture mappers of a graphics file.
// 0x4 bytes, as far as is known
class nw::gfx::TextureMapperSetupTable
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C

};

// 0x20 bytes, as far as is known
class nw::gfx::ResReferenceTexture
{
public:
    u32 mTypeInfo; // 0
    u8 unk4[0x14];
    s32 mNameOffset; // 18
    s32 mTargetOffset; // 1C
};

namespace nw { namespace gfx { s32 setupProceduralTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); } } // 002AA054
namespace nw { namespace gfx { s32 resolveAndSetupTexture(nw::os::IAllocator* allocator, nw::gfx::ResTexture* texture, nw::gfx::ResGraphicsFileData* file); } } // 002AA06C
namespace nw { namespace gfx { nw::gfx::ResReferenceTexture* createTextureReference(nw::os::IAllocator* allocator, nw::gfx::ResTexture* texture); } } // 002AA13C
namespace nw { namespace gfx { void writeCubeTextureCommands(nw::gfx::ResTextureMapper* mapper, nw::gfx::ResCubeTexture* texture); } } // 002AC67C
namespace nw { namespace gfx { void writeImageTextureCommands(nw::gfx::ResTextureMapper* mapper, nw::gfx::ResImageTexture* texture); } } // 002AC850
namespace nw { namespace gfx { void writeShadowTextureCommands(nw::gfx::ResTextureMapper* mapper, nw::gfx::ResShadowTexture* texture); } } // 002AC99C
namespace nw { namespace gfx { s32 setupPixelBasedTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator, nw::gfx::ResGraphicsFileData* file); } } // 002AD02C
namespace nw { namespace gfx { void cleanupPixelBasedTextureMapper(nw::gfx::ResTextureMapper* mapper, s32 unused1, s32 unused2, s32 unused3); } } // 002AD0E0
namespace nw { namespace gfx { void cleanupProceduralTextureMapper(nw::gfx::ResTextureMapper* mapper); } } // 002AD10C
namespace nw { namespace gfx { nw::gfx::ResTextureMapper* clonePixelBasedTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator); } } // 002AD134
namespace nw { namespace gfx { nw::gfx::ResTextureMapper* cloneProceduralTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator); } } // 002AD244
namespace nw { namespace gfx { void destroyClonedPixelBasedTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator); } } // 002AD324
namespace nw { namespace gfx { void destroyClonedProceduralTextureMapper(nw::gfx::ResTextureMapper* mapper, nw::os::IAllocator* allocator); } } // 002AD3C4
