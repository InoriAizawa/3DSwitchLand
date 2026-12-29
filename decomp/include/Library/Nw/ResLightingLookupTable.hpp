#pragma once

#include "Library/Nw/AnimObjectType.hpp"
#include "Library/Nw/MaterialBufferOption.hpp"
#include "Types.hpp"

struct S_0022E1FC_;
struct S_0022E1FC_10;
struct S_0022E1FC_4;
struct S_0022E1FC_4_0;
struct S_002A3BB0;
struct S_002A77E8;
struct S_002AAE4C_;
struct S_002AAEAC;
struct S_002AF1B0;
struct S_002AF1B0_;
struct S_002AF1B0_0;
struct S_002AF454;
struct S_002AF454_;
struct S_002AF590;
struct S_002B25C8;
struct S_002B25C8_0;
struct S_0033C914_;
namespace nw { namespace anim { class ResMaterialAnimMember; } }
namespace nw { namespace anim { class ResVisibilityAnimMember; } }
namespace nw { namespace gfx { class CloneFragmentLightingTableResult; } }
namespace nw { namespace gfx { class CloneLightingLookupTableResult; } }
namespace nw { namespace gfx { class CloneMaterialResult; } }
namespace nw { namespace gfx { class Material; } }
namespace nw { namespace gfx { class ResFragmentLightingTable; } }
namespace nw { namespace gfx { class ResFragmentShader; } }
namespace nw { namespace gfx { class ResLightingLookupTable; } }
namespace nw { namespace gfx { class ResMaterialData; } }
namespace nw { namespace gfx { class ResTextureMapper; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace os { class MemorySizeCalculator; } }
namespace sead { class Matrix44f; }

// 0xc bytes, as far as is known
class nw::gfx::ResLightingLookupTable
{
public:
    s32 mInput; // 0
    s32 mScale; // 4
    s32 mTableOffset; // 8
};

// 0x4 bytes, as far as is known
struct S_0022E1FC_
{
    nw::anim::ResMaterialAnimMember* unk0; // 0
};

// 0x24 bytes, as far as is known
class nw::anim::ResMaterialAnimMember
{
public:
    u32 mTypeInfo; // 0
    u8 unk4[0x4];
    s32 mTargetOffset; // 8
    u8 unkC[0x4];
    AnimObjectType mObjectType; // 10
    u8 unk14[0x4];
    nw::gfx::ResMaterialData* mMaterial; // 18
    s32 mMaterialNameOffset; // 1C
    s32 mObjectIndex; // 20
};

// 0x8 bytes, as far as is known
struct S_002A3BB0
{
    s32 unk0; // 0
    nw::os::IAllocator* unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002A77E8
{
    s32 unk0; // 0
    nw::os::IAllocator* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002AAE4C_
{
    nw::gfx::ResTextureMapper* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AAEAC
{
    nw::gfx::ResTextureMapper* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0022E1FC_10
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AF1B0_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AF1B0
{
    S_002AF1B0_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_002AF1B0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002AF454_
{
    nw::anim::ResVisibilityAnimMember* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0022E1FC_4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
class nw::gfx::CloneMaterialResult
{
public:
    nw::gfx::ResMaterialData* mMaterial; // 0
    s32 mResult; // 4
};

// 0x8 bytes, as far as is known
class nw::gfx::CloneFragmentLightingTableResult
{
public:
    nw::gfx::ResFragmentLightingTable* mTable; // 0
    s32 mResult; // 4
};

// 0x4 bytes, as far as is known
struct S_002B25C8
{
    S_002B25C8_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_002B25C8_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
class nw::gfx::CloneLightingLookupTableResult
{
public:
    nw::gfx::ResLightingLookupTable* mTable; // 0
    s32 mResult; // 4
};

// 0x4 bytes, as far as is known
struct S_0033C914_
{
    nw::gfx::ResTextureMapper* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_002AF454
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// mMeshIndex holds the offset of the node's name instead if the object is a mesh node's visibility.
// 0x20 bytes, as far as is known
class nw::anim::ResVisibilityAnimMember
{
public:
    u32 mTypeInfo; // 0
    u8 unk4[0x4];
    s32 mTargetOffset; // 8
    u8 unkC[0x4];
    AnimObjectType mObjectType; // 10
    s32 mMemberType; // 14
    u8 unk18[0x4];
    s32 mMeshIndex; // 1C
};

// 0x4 bytes, as far as is known
struct S_0022E1FC_4
{
    S_0022E1FC_4_0* unk0; // 0
};

// 0x16c bytes, as far as is known
struct S_002AF590
{
    u8 unk0[0x164];
    s32 unk164; // 164
    s32 unk168; // 168
};

namespace nw { namespace gfx { nw::gfx::CloneLightingLookupTableResult cloneLightingLookupTable(nw::gfx::Material* material, nw::os::IAllocator* allocator, nw::gfx::ResLightingLookupTable* table); } } // 0022DFD4
namespace nn { namespace math { sead::Matrix44f* MTX44Identity(); } } // 0022E128
namespace nw { namespace gfx { nw::gfx::ResTextureMapper* cloneTextureMapper(nw::gfx::ResTextureMapper** textureMapper, nw::os::IAllocator* allocator); } } // 002AAE4C
namespace nw { namespace gfx { void destroyClonedTextureMapper(nw::gfx::ResTextureMapper** textureMapper); } } // 002AAEAC
namespace nw { namespace gfx { nw::gfx::CloneMaterialResult cloneMaterial(nw::gfx::Material* material, nw::os::IAllocator* allocator, MaterialBufferOption bufferOption); } } // 002B2058
namespace nw { namespace gfx { void destroyClonedMaterial(nw::os::IAllocator* allocator, nw::gfx::ResMaterialData* material); } } // 002B25C8
namespace nw { namespace gfx { void addMaterialMemorySize(nw::os::MemorySizeCalculator* calculator, nw::gfx::ResMaterialData* material, s32 bufferNum, MaterialBufferOption bufferOption); } } // 002B2764
namespace nw { namespace gfx { void destroyClonedFragmentShader(nw::os::IAllocator* allocator, nw::gfx::ResFragmentShader* fragmentShader); } } // 002B2BF0
namespace nw { namespace gfx { nw::gfx::CloneFragmentLightingTableResult cloneFragmentLightingTable(nw::gfx::Material* material, nw::os::IAllocator* allocator, nw::gfx::ResFragmentLightingTable* table); } } // 002B2EF4
namespace nw { namespace gfx { void addTextureMapperMemorySize(nw::gfx::ResTextureMapper** textureMapper, nw::os::MemorySizeCalculator* calculator); } } // 0033C914
void* __aeabi_vec_cctor_nocookie_nodtor(void* dst, void* src, s32 size, s32 num, void* copyConstructor); // 00377D48
