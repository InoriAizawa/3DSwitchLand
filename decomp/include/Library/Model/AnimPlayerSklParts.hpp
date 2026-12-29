#pragma once

#include "Types.hpp"

struct S_001C4368_10;
struct S_001C4368_10_0;
struct S_001C4404_228;
struct S_001C4404_228_8;
struct S_001C4404_28;
struct S_001C4404_28_1C;
struct S_001C4404_8;
struct S_001D8D84_0;
struct S_001D9564_10;
struct S_001D9564_10_4;
struct S_001D9564_10_4_0;
struct S_001D9564_10_8;
struct S_001D9564_10_C;
struct S_001D9564__0;
struct S_001D9564__4;
struct S_001D9564__8;
struct S_001D9564__8_C;
struct S_0024E384_0;
struct S_002A63D0;
struct S_002A63D0__0;
struct S_002A63D0__54;
struct S_002A63D0__68;
namespace al { class AnimInterpTable; }
namespace nw { namespace gfx { class AnimInterpolator; } }
namespace nw { namespace gfx { class TransformAnimEvaluator; } }
namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
struct S_001C4404_28_1C
{
    nw::gfx::AnimInterpolator* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_001C4368_10_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_002A63D0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC; // C
    u8 unkD[0x3];
};

// 0x14 bytes, as far as is known
struct S_001C4404_228_8
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x10 bytes, as far as is known
struct S_002A63D0__0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x14 bytes, as far as is known
struct S_001D9564__4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x10 bytes, as far as is known
struct S_001D9564__8_C
{
    s32 unk0; // 0
    al::AnimInterpTable* unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_001D9564__8
{
    u8 unk0[0xc];
    S_001D9564__8_C* unkC; // C
};

// 0xc bytes, as far as is known
struct S_001D9564_10_4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001D9564_10_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D9564_10_C
{
    f32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0024E384_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_002A63D0__54
{
    u8 unk0[0x10];
    u8 unk10; // 10
    u8 unk11[0x3];
    s32 unk14; // 14
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_001C4368_10
{
    S_001C4368_10_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001C4404_228
{
    u8 unk0[0x8];
    S_001C4404_228_8* unk8; // 8
};

// 0xe4 bytes, as far as is known
struct S_001C4404_8
{
    s32 unk0; // 0
    u8 unk4[0xdc];
    s32 unkE0; // E0
};

// 0x2c bytes, as far as is known
struct S_001C4404_28
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x8];
    S_001C4404_28_1C* unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
};

// 0x8 bytes, as far as is known
struct S_001D8D84_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001D9564__0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_001D9564_10
{
    u8 unk0[0x4];
    S_001D9564_10_4* unk4; // 4
    S_001D9564_10_8* unk8; // 8
    S_001D9564_10_C* unkC; // C
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_001D9564_10_4
{
    S_001D9564_10_4_0* unk0; // 0
};

// 0x1f8 bytes, as far as is known
struct S_002A63D0__68
{
    s32 unk0; // 0
    u8 unk4[0x2c];
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    u8 unk40[0x1b8];
};

namespace nw { namespace gfx { nw::gfx::TransformAnimEvaluator* createTransformAnimEvaluator(S_002A63D0* description, nw::os::IAllocator* allocator); } } // 002A63D0
