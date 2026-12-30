#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class AnimResultRgbaColor; } }
namespace nw { namespace gfx { class BlendOperationRgbaColor; } }
namespace sead { class Color4f; }

// 0x10 bytes, as far as is known
class sead::Color4f
{
public:
    void clamp(); // 00292D18

    f32 r; // 0
    f32 g; // 4
    f32 b; // 8
    f32 a; // C
};

// 0x18 bytes, as far as is known
class nw::gfx::AnimResultRgbaColor
{
public:
    u8 unk0[0x4];
    u32 mFlags; // 4
    sead::Color4f mValue; // 8
};

// 0x8 bytes, as far as is known
class nw::gfx::BlendOperationRgbaColor
{
public:
    virtual void vf00(); // 002C9560 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool blend(nw::gfx::AnimResultRgbaColor* result, void* work, nw::gfx::AnimResultRgbaColor* source, f32* weight); // 003422D0 v08
    virtual bool normalize(nw::gfx::AnimResultRgbaColor* result, void* work) { return true; } // v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void copyResultToTarget(sead::Color4f* target, nw::gfx::AnimResultRgbaColor* result); // 00342248 v14
    virtual void copyTargetToResult(nw::gfx::AnimResultRgbaColor* result, sead::Color4f* target); // 003421F8 v18

    bool mCanBlend; // 4
    bool mNeedsNormalization; // 5
    u8 unk6[0x2];
};
