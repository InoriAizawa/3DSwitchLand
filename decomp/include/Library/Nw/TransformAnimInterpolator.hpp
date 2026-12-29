#pragma once

#include "Library/Nw/AnimInterpolator.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002A52E4;
struct S_C_003D8500_14;
struct S_C_003D8500_14_0;
struct S_C_003D8500_24;
struct S_C_003D8500_34;
struct S_C_003D8500_8;
struct S_C_003D8500_8_10;
struct S_C_003D8500_8_10_0;
struct S_C_003D8500_8_10_0_0;
struct S_C_003D8500_8_54;
struct S_C_003D8500_8_54_0;
struct S_C_003D8500_8_8;
namespace nw { namespace gfx { class CalculatedTransform; } }
namespace nw { namespace gfx { class TransformAnimInterpolator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// 0x2c bytes, as far as is known
struct S_002A52E4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    u8 unk1C[0x4];
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_C_003D8500_8_10
{
    S_C_003D8500_8_10_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D8500_34
{
    f32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D8500_24
{
    f32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D8500_14
{
    S_C_003D8500_14_0* unk0; // 0
};

// 0x58 bytes, as far as is known
struct S_C_003D8500_8
{
    u8 unk0[0x8];
    S_C_003D8500_8_8* unk8; // 8
    u8 unkC[0x4];
    S_C_003D8500_8_10* unk10; // 10
    u8 unk14[0x40];
    S_C_003D8500_8_54* unk54; // 54
};

// 0x4 bytes, as far as is known
struct S_C_003D8500_8_54
{
    S_C_003D8500_8_54_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003D8500_8_10_0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_C_003D8500_8_8
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x8 bytes, as far as is known
struct S_C_003D8500_8_10_0
{
    S_C_003D8500_8_10_0_0* unk0; // 0
    u8 unk4[0x1];
    u8 unk5; // 5
    u8 unk6[0x2];
};

// 0x60 bytes, as far as is known
struct S_C_003D8500_14_0
{
    S_C_003D8500_14_0* unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    u8 unkC[0xc];
    s32 unk18; // 18
    u8 unk1C[0x3f];
    u8 unk5B; // 5B
    u8 unk5C; // 5C
    u8 unk5D; // 5D
    u8 unk5E[0x2];
};

// 0x24 bytes, as far as is known
struct S_C_003D8500_8_54_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
};

// 0x48 bytes, as far as is known
class nw::gfx::TransformAnimInterpolator : public nw::gfx::AnimInterpolator
{
public:
    ~TransformAnimInterpolator(); // 002A7B90
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033BA28 v08
    virtual void* getResult(void* out, s32 memberIndex); // 0033BA34 v18

    u8 unk44[0x4];
};

namespace nw { namespace gfx { bool isWeightZero(f32 weight); } } // 00215E18
namespace nw { namespace gfx { void restoreDegenerateRotation(nw::gfx::CalculatedTransform* transform, bool hasFallback, sead::Matrix34f* fallback); } } // 002A52E4
namespace nw { namespace gfx { bool convertQuaternionToRotation(nw::gfx::CalculatedTransform* transform); } } // 002A5440

extern f32 sMinAxisLengthSquared;
