#pragma once

#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/FragmentLight.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002A1548__0;
namespace nw { namespace gfx { class ResHemiSphereLight; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0xc bytes, as far as is known
struct S_002A1548__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xe8 bytes, as far as is known
class nw::gfx::ResHemiSphereLight : public nw::gfx::ResTransformNode
{
public:
    bool mIsLightEnabled; // B4
    u8 unkB5[0x3];
    f32 mGroundColor[4]; // B8
    f32 mSkyColor[4]; // C8
    sead::Vector3f mDirection; // D8
    f32 mLerpFactor; // E4
};

extern nw::ut::internal::RuntimeTypeInfo sHemiSphereLightTypeInfo;
