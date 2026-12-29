#pragma once

#include "Library/Model/AnimPlayerSimple.hpp"
#include "Types.hpp"

struct S_001C34A0_;
struct S_001C3EF8;
struct S_001C3F48;
struct S_001C3F48_;
struct S_001C3F48_98;
struct S_001C3F48_98_0;
struct S_001C3F48__0;
struct S_C_003D628C_C;
namespace al { class AnimPlayerMts; }
namespace nw { namespace gfx { class AnimEvaluator; } }
namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace os { class IAllocator; } }

// 0x9c bytes, as far as is known
struct S_001C3F48
{
    u8 unk0[0x98];
    S_001C3F48_98* unk98; // 98
};

// 0x4 bytes, as far as is known
struct S_001C3F48_98
{
    S_001C3F48_98_0* unk0; // 0
};

// 0x150 bytes, as far as is known
struct S_C_003D628C_C
{
    u8 unk0[0x28];
    S_001C3EF8* unk28; // 28
    u8 unk2C[0x11c];
    nw::gfx::AnimGroup* unk148; // 148
    s32 unk14C; // 14C
};

// 0x4 bytes, as far as is known
struct S_001C3F48_
{
    S_001C3F48__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001C3F48__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_001C3EF8
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x8];
    S_001C3EF8* unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
};

// 0x74 bytes, as far as is known
struct S_001C3F48_98_0
{
    u8 unk0[0x6c];
    s32 unk6C; // 6C
    s32 unk70; // 70
};

// Plays the animations that move a material's textures.
// 0x1c bytes, as far as is known
class al::AnimPlayerMts : public al::AnimPlayerSimple
{
public:
    AnimPlayerMts();
    virtual void init(S_001C34A0_* resModel, nw::os::IAllocator* allocator); // 001C3F48 v04
    virtual void bindAnim(nw::gfx::AnimEvaluator* animObj); // 001C3EF8 v08

};
