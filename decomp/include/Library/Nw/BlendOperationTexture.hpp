#pragma once

#include "Types.hpp"

struct S_00342174_;
namespace nw { namespace gfx { class AnimResultTexture; } }
namespace nw { namespace gfx { class BlendOperationTexture; } }

// 0x4 bytes, as far as is known
struct S_00342174_
{
    s32 unk0; // 0
};

// The offset counts from its own place.
// 0xc bytes, as far as is known
class nw::gfx::AnimResultTexture
{
public:
    u8 unk0[0x4];
    u32 mFlags; // 4
    s32 mTextureOffset; // 8
};

// 0x8 bytes, as far as is known
class nw::gfx::BlendOperationTexture
{
public:
    virtual void vf00(); // 002C9528 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool blend(nw::gfx::AnimResultTexture* result, void* work, nw::gfx::AnimResultTexture* source, f32* weight) { return true; } // v08
    virtual bool normalize(nw::gfx::AnimResultTexture* result, void* work) { return true; } // v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void copyResultToTarget(s32* target, nw::gfx::AnimResultTexture* result); // 003421A8 v14
    virtual void copyTargetToResult(nw::gfx::AnimResultTexture* result, s32* target); // 00342174 v18

    bool mCanBlend; // 4
    bool mNeedsNormalization; // 5
    u8 unk6[0x2];
};
