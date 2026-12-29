#pragma once

#include "Library/Model/AnimPlayerSimple.hpp"
#include "Types.hpp"

struct S_001C34A0_;
struct S_001C4C78;
struct S_001C4CC8;
struct S_001C4CC8_;
struct S_001C4CC8_98;
struct S_001C4CC8_98_0;
struct S_001C4CC8__0;
struct S_C_003D62AC_C;
namespace al { class AnimPlayerVis; }
namespace nw { namespace gfx { class AnimEvaluator; } }
namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace os { class IAllocator; } }

// 0x9c bytes, as far as is known
struct S_001C4CC8
{
    u8 unk0[0x98];
    S_001C4CC8_98* unk98; // 98
};

// 0x4 bytes, as far as is known
struct S_001C4CC8_98
{
    S_001C4CC8_98_0* unk0; // 0
};

// 0x7c bytes, as far as is known
struct S_001C4CC8_98_0
{
    u8 unk0[0x74];
    s32 unk74; // 74
    s32 unk78; // 78
};

// 0x158 bytes, as far as is known
struct S_C_003D62AC_C
{
    u8 unk0[0x28];
    S_001C4C78* unk28; // 28
    u8 unk2C[0x124];
    nw::gfx::AnimGroup* unk150; // 150
    s32 unk154; // 154
};

// 0x4 bytes, as far as is known
struct S_001C4CC8_
{
    S_001C4CC8__0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001C4CC8__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_001C4C78
{
    s32 unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x8];
    S_001C4C78* unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
};

// Plays the animations that show and hide the parts of a model.
// 0x1c bytes, as far as is known
class al::AnimPlayerVis : public al::AnimPlayerSimple
{
public:
    AnimPlayerVis();
    virtual void init(S_001C34A0_* resModel, nw::os::IAllocator* allocator); // 001C4CC8 v04
    virtual void bindAnim(nw::gfx::AnimEvaluator* animObj); // 001C4C78 v08

};
