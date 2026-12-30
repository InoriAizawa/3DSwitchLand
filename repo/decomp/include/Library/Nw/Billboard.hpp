#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0022520C;
namespace al { class HitSensor; }
namespace nw { namespace gfx { class CalculatedTransform; } }

// 0xac bytes, as far as is known
struct S_0022520C
{
    u8 unk0[0x94];
    f32 unk94; // 94
    u8 unk98[0x4];
    f32 unk9C; // 9C
    f32 unkA0; // A0
    f32 unkA4; // A4
    f32 unkA8; // A8
};

namespace rp { bool isMsgItemGetByPlayer(u32 msg, al::HitSensor* other); } // 00224A84
namespace nn { namespace math { void MTX33Mult(sead::Matrix34f* out, sead::Matrix34f* a, sead::Matrix34f* b); } } // 00224AC8
namespace nw { namespace gfx { void calcScreenBillboardMatrix(sead::Matrix34f* out, nw::gfx::CalculatedTransform* world, sead::Matrix34f* inverseView, sead::Vector3f* direction, f32 upX, f32 upY, f32 upZ); } } // 00224C3C
namespace nw { namespace gfx { void calcWorldBillboardMatrix(sead::Matrix34f* out, nw::gfx::CalculatedTransform* world, bool isYAxisFree, f32 directionX, f32 directionY, f32 directionZ); } } // 00224E60
namespace nn { namespace math { void VEC3Cross(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b); } } // 00225078
namespace nw { namespace eft { void normalizeOr(sead::Vector3f* out, sead::Vector3f* vector, sead::Vector3f* fallback); } } // 002250AC
