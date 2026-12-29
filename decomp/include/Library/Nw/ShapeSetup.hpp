#pragma once

#include "Types.hpp"

struct S_002A9E6C;
struct S_002AAC64;
struct S_002AB3B8;
struct S_002AB448;
struct S_002ACC84;
struct S_002ACE54;
struct S_C_003EF6C8_0;
namespace nw { namespace gfx { class ResCubeTexture; } }
namespace nw { namespace gfx { class ResPrimitive; } }
namespace nw { namespace gfx { class ResPrimitiveSet; } }
namespace nw { namespace gfx { class ResReferenceTexture; } }
namespace nw { namespace gfx { class ResSeparateDataShape; } }
namespace nw { namespace gfx { class ResVertexStream; } }
namespace nw { namespace gfx { class ShapeSetupTable; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_002A9E6C
{
    nw::gfx::ResPrimitive* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003EF6C8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002AAC64
{
    nw::gfx::ResPrimitiveSet* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AB3B8
{
    nw::gfx::ResVertexStream* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AB448
{
    nw::gfx::ResVertexStream* unk0; // 0
};

// 0x20 bytes, as far as is known
struct S_002ACC84
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x7c bytes, as far as is known
struct S_002ACE54
{
    s32 unk0; // 0
    u8 unk4[0x30];
    s32 unk34; // 34
    u8 unk38[0x1c];
    s32 unk54; // 54
    s32 unk58; // 58
    u8 unk5C[0x10];
    s32 unk6C; // 6C
    s32 unk70; // 70
    s32 unk74; // 74
    s32 unk78; // 78
};

// 0x14 bytes, as far as is known
class nw::gfx::ResPrimitiveSet
{
public:
    u8 unk0[0xc];
    s32 mPrimitiveNum; // C
    s32 mPrimitivesOffset; // 10
};

// The buffer object is only a mark that the stream has been placed: its own address.
// 0x24 bytes, as far as is known
class nw::gfx::ResVertexStream
{
public:
    u32 mTypeInfo; // 0
    s32 mUsage; // 4
    u32 mFlags; // 8
    s32 mBufferObject; // C
    s32 mRequestedMemoryArea; // 10
    s32 mStreamSize; // 14
    s32 mStreamOffset; // 18
    s32 mAddress; // 1C
    s32 mMemoryArea; // 20
};

// No class: a table of the functions that set up and clean up the shapes of a graphics file.
// 0x4 bytes, as far as is known
class nw::gfx::ShapeSetupTable
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04

};

// 0x40 bytes, as far as is known
class nw::gfx::ResSeparateDataShape
{
public:
    u32 mTypeInfo; // 0
    u8 unk4[0x28];
    s32 mPrimitiveSetNum; // 2C
    s32 mPrimitiveSetsOffset; // 30
    s32 mBaseAddress; // 34
    s32 mVertexAttributeNum; // 38
    s32 mVertexAttributesOffset; // 3C
};

namespace nw { namespace gfx { void setupPrimitive(nw::gfx::ResPrimitive** primitive, nw::os::IAllocator* allocator); } } // 002A9E6C
namespace nw { namespace gfx { void cleanupPrimitiveSet(nw::gfx::ResPrimitiveSet** primitiveSet); } } // 002AAC64
namespace nw { namespace gfx { void setupVertexStream(nw::gfx::ResVertexStream** stream); } } // 002AB3B8
namespace nw { namespace gfx { void cleanupVertexStream(nw::gfx::ResVertexStream** stream); } } // 002AB448
namespace nw { namespace gfx { void setupCubeTexture(nw::gfx::ResCubeTexture* texture); } } // 002AB4C4
namespace nw { namespace gfx { void setupParticleShape(); } } // 002ABBE8
namespace nw { namespace gfx { void cleanupParticleShape(); } } // 002AC398
namespace nw { namespace gfx { void setupSeparateDataShape(nw::os::IAllocator* allocator, nw::gfx::ResSeparateDataShape* shape); } } // 002ACB7C
namespace nw { namespace gfx { void cleanupReferenceTexture(nw::gfx::ResReferenceTexture* texture); } } // 002ACC84
namespace nw { namespace gfx { void cleanupProceduralTexture(void* texture); } } // 002ACE54
namespace nw { namespace gfx { void cleanupSeparateDataShape(nw::gfx::ResSeparateDataShape* shape); } } // 002ACF80
