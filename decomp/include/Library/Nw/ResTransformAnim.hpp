#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002C9704;
struct S_002C99D4;
struct S_00392AF8_0;
struct S_00392AF8_0_0;
struct S_00392AF8_4;
namespace nw { namespace anim { class ResBakedTransformAnim; } }
namespace nw { namespace anim { class ResMatrixCurve; } }
namespace nw { namespace anim { class ResQuatCurve; } }
namespace nw { namespace anim { class ResTransformAnim; } }
namespace nw { namespace anim { class ResVectorCurve; } }
namespace nw { namespace gfx { class CalculatedTransform; } }
namespace nw { namespace gfx { class CalculatedTransformArray; } }
namespace nw { namespace math { class Transform3; } }
namespace nw { namespace os { class IAllocator; } }

// 0x34 bytes, as far as is known
class nw::anim::ResTransformAnim
{
public:
    u32 mFlags; // 0
    u8 unk4[0x4];
    s32 mPrimitiveType; // 8
    f32 mScaleX; // C
    f32 mScaleY; // 10
    f32 mScaleZ; // 14
    f32 mRotateX; // 18
    f32 mRotateY; // 1C
    f32 mRotateZ; // 20
    u8 unk24[0x4];
    f32 mTranslateX; // 28
    f32 mTranslateY; // 2C
    f32 mTranslateZ; // 30
};

// 0x4 bytes, as far as is known
struct S_002C9704
{
    s32 unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_002C99D4
{
    f32 unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x4];
};

// 0x18 bytes, as far as is known
class nw::anim::ResBakedTransformAnim
{
public:
    u32 mFlags; // 0
    u8 unk4[0x4];
    s32 mPrimitiveType; // 8
    s32 mRotateOffset; // C
    s32 mTranslateOffset; // 10
    s32 mScaleOffset; // 14
};

// The upper two bits of the capacity say where the memory comes from: only at 1 can the array grow.
// 0x10 bytes, as far as is known
class nw::gfx::CalculatedTransformArray
{
public:
    bool resize(s32 num); // 00392AF8

    nw::os::IAllocator* mAllocator; // 0
    nw::gfx::CalculatedTransform* mBegin; // 4
    nw::gfx::CalculatedTransform* mEnd; // 8
    u32 mCapacity; // C
};

// 0xc bytes, as far as is known
struct S_00392AF8_0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1f8 bytes, as far as is known
struct S_00392AF8_4
{
    s32 unk0; // 0
    u8 unk4[0x2c];
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    u8 unk40[0x1b8];
};

// 0x24 bytes, as far as is known
class nw::math::Transform3
{
public:
    sead::Vector3f mScale; // 0
    sead::Vector3f mRotate; // C
    sead::Vector3f mTranslate; // 18
};

// 0x4 bytes, as far as is known
struct S_00392AF8_0
{
    S_00392AF8_0_0* unk0; // 0
};

namespace nw { namespace gfx { nw::gfx::CalculatedTransform* evaluateMatrixCurve(nw::gfx::CalculatedTransform* out, nw::anim::ResMatrixCurve* curve, f32 frame); } } // 00291424
namespace nn { namespace math { void MTX34Copy(sead::Matrix34f* out, sead::Matrix34f* in); } } // 00291468
namespace nw { namespace gfx { void evaluateScaleCurve(sead::Vector3f* out, u32* flags, nw::anim::ResVectorCurve* curve, f32 frame); } } // 002C9704
namespace nw { namespace gfx { void evaluateTranslateCurve(nw::gfx::CalculatedTransform* out, u32* flags, nw::anim::ResVectorCurve* curve, f32 frame); } } // 002C9854
namespace nw { namespace gfx { void evaluateRotateCurve(nw::gfx::CalculatedTransform* out, u32* flags, nw::anim::ResQuatCurve* curve, f32 frame); } } // 002C99D4

extern s32 sNotFoundIndex;
