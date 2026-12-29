#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00341ED4;
namespace nw { namespace gfx { class AnimResultVector2; } }
namespace nw { namespace gfx { class BlendOperationVector2; } }

// 0xc bytes, as far as is known
struct S_00341ED4
{
    u8 unk0[0x4];
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x10 bytes, as far as is known
class nw::gfx::AnimResultVector2
{
public:
    u8 unk0[0x4];
    u32 mFlags; // 4
    sead::Vector2f mValue; // 8
};

// 0x8 bytes, as far as is known
class nw::gfx::BlendOperationVector2
{
public:
    virtual void vf00(); // 002C952C v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool blend(nw::gfx::AnimResultVector2* result, void* work, nw::gfx::AnimResultVector2* source, f32* weight); // 00341F68 v08
    virtual bool normalize(nw::gfx::AnimResultVector2* result, void* work) { return true; } // v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void copyResultToTarget(sead::Vector2f* target, nw::gfx::AnimResultVector2* result); // 00341ED4 v14
    virtual void copyTargetToResult(nw::gfx::AnimResultVector2* result, sead::Vector2f* target); // 00342010 v18

    bool mCanBlend; // 4
    bool mNeedsNormalization; // 5
    u8 unk6[0x2];
};

namespace nw { namespace gfx { bool blendVector(void* operation, void* result, void* source, s32 componentNum, f32 weight); } } // 00341F7C
namespace nw { namespace gfx { void copyVectorToResult(void* operation, void* result, f32* target, s32 componentNum); } } // 00342018
namespace nw { namespace gfx { void copyResultToVector(void* operation, f32* target, void* result, s32 componentNum); } } // 00341EDC
