#pragma once

#include "Types.hpp"

namespace nw { namespace gfx { class AnimResultBool; } }
namespace nw { namespace gfx { class BlendOperationBool; } }

// 0xc bytes, as far as is known
class nw::gfx::AnimResultBool
{
public:
    u8 unk0[0x4];
    u32 mFlags; // 4
    bool mValue; // 8
    u8 unk9[0x3];
};

// 0x8 bytes, as far as is known
class nw::gfx::BlendOperationBool
{
public:
    virtual void vf00(); // 002C94AC v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool blend(nw::gfx::AnimResultBool* result, void* work, nw::gfx::AnimResultBool* source, f32* weight); // 003420C0 v08
    virtual bool normalize(nw::gfx::AnimResultBool* result, void* work) { return true; } // v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void copyResultToTarget(bool* target, nw::gfx::AnimResultBool* result); // 003420B4 v14
    virtual void copyTargetToResult(nw::gfx::AnimResultBool* result, bool* target); // 003420A0 v18

    bool mCanBlend; // 4
    bool mNeedsNormalization; // 5
    u8 unk6[0x2];
};
