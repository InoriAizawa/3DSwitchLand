#pragma once

#include "Types.hpp"

struct S_00342080_;
struct S_00342094;
namespace nw { namespace gfx { class AnimResultInt; } }
namespace nw { namespace gfx { class BlendOperationInt; } }

// 0x4 bytes, as far as is known
struct S_00342080_
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
class nw::gfx::AnimResultInt
{
public:
    u8 unk0[0x4];
    u32 mFlags; // 4
    s32 mValue; // 8
};

// 0x4 bytes, as far as is known
struct S_00342094
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class nw::gfx::BlendOperationInt
{
public:
    virtual void vf00(); // 002C94A8 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool blend(nw::gfx::AnimResultInt* result, void* work, nw::gfx::AnimResultInt* source, f32* weight); // 00342070 v08
    virtual bool normalize(nw::gfx::AnimResultInt* result, void* work); // 00342078 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void copyResultToTarget(s32* target, nw::gfx::AnimResultInt* result); // 00342094 v14
    virtual void copyTargetToResult(nw::gfx::AnimResultInt* result, s32* target); // 00342080 v18

    bool mCanBlend; // 4
    bool mNeedsNormalization; // 5
    u8 unk6[0x2];
};
