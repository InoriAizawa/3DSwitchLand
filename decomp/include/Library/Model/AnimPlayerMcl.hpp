#pragma once

#include "Library/Model/AnimPlayerSimple.hpp"
#include "Types.hpp"

struct S_001C34A0_;
struct S_001C3830;
struct S_001C3830_;
struct S_001C3830_98;
struct S_001C3830_98_0;
struct S_001C3830__0;
struct S_C_003D6264_0;
struct S_C_003D6264_10;
struct S_C_003D6264_C;
struct S_C_003D6264_C_28;
namespace al { class AnimPlayerMcl; }
namespace nw { namespace gfx { class AnimEvaluator; } }
namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace os { class IAllocator; } }

// 0x9c bytes, as far as is known
struct S_001C3830
{
    u8 unk0[0x98];
    S_001C3830_98* unk98; // 98
};

// 0x4 bytes, as far as is known
struct S_001C3830_98
{
    S_001C3830_98_0* unk0; // 0
};

// 0x150 bytes, as far as is known
struct S_C_003D6264_C
{
    u8 unk0[0x28];
    S_C_003D6264_C_28* unk28; // 28
    u8 unk2C[0x11c];
    nw::gfx::AnimGroup* unk148; // 148
    s32 unk14C; // 14C
};

// 0x4 bytes, as far as is known
struct S_001C3830_
{
    S_001C3830__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001C3830__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_C_003D6264_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_C_003D6264_C_28
{
    s32 unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x8];
    S_C_003D6264_C_28* unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
};

// 0x74 bytes, as far as is known
struct S_001C3830_98_0
{
    u8 unk0[0x6c];
    s32 unk6C; // 6C
    s32 unk70; // 70
};

// 0x50 bytes, as far as is known
struct S_C_003D6264_10
{
    u8 unk0[0x38];
    f32 unk38; // 38
    u8 unk3C[0x4];
    f32 unk40; // 40
    u8 unk44[0x4];
    f32 unk48; // 48
    s32 unk4C; // 4C
};

// Plays the animations of a model's material colors.
// 0x1c bytes, as far as is known
class al::AnimPlayerMcl : public al::AnimPlayerSimple
{
public:
    AnimPlayerMcl();
    virtual void init(S_001C34A0_* resModel, nw::os::IAllocator* allocator); // 001C3830 v04
    virtual void bindAnim(nw::gfx::AnimEvaluator* animObj); // 001C37E0 v08

};
