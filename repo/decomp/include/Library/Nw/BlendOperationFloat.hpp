#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class AnimResultFloat; } }
namespace nw { namespace gfx { class BlendOperationFloat; } }

// The flags have one bit for each component that holds a value.
// 0xc bytes, as far as is known
class nw::gfx::AnimResultFloat
{
public:
    u8 unk0[0x4];
    u32 mFlags; // 4
    f32 mValue; // 8
};

// Adds a weighted value to the result, or sets it when the result is still empty.
// 0x8 bytes, as far as is known
class nw::gfx::BlendOperationFloat
{
public:
    virtual void vf00(); // 002C9524 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool blend(nw::gfx::AnimResultFloat* result, void* work, nw::gfx::AnimResultFloat* source, f32* weight); // 0034212C v08
    virtual bool normalize(nw::gfx::AnimResultFloat* result, void* work) { return true; } // v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void copyResultToTarget(f32* target, nw::gfx::AnimResultFloat* result); // 00342120 v14
    virtual void copyTargetToResult(nw::gfx::AnimResultFloat* result, f32* target); // 0034210C v18

    bool mCanBlend; // 4
    bool mNeedsNormalization; // 5
    u8 unk6[0x2];
};
