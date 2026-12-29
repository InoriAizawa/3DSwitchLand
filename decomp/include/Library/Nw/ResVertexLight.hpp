#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00299CD8__0;
struct S_00299DEC;
namespace nw { namespace gfx { class ResVertexLight; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0xc bytes, as far as is known
struct S_00299CD8__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x16c bytes, as far as is known
struct S_00299DEC
{
    u8 unk0[0x164];
    s32 unk164; // 164
    s32 unk168; // 168
};

// 0x100 bytes, as far as is known
class nw::gfx::ResVertexLight : public nw::gfx::ResTransformNode
{
public:
    bool mIsLightEnabled; // B4
    u8 unkB5[0x3];
    s32 mLightKind; // B8
    f32 mAmbientColor[4]; // BC
    f32 mDiffuseColor[4]; // CC
    sead::Vector3f mDirection; // DC
    f32 mAttenuationConstant; // E8
    f32 mAttenuationLinear; // EC
    f32 mAttenuationQuadratic; // F0
    u8 unkF4[0x4];
    f32 mSpotExponent; // F8
    f32 mSpotCutoffAngle; // FC
};

extern nw::ut::internal::RuntimeTypeInfo sVertexLightTypeInfo;
