#pragma once

#include "Library/Nw/AnimResultTransform.hpp"
#include "Types.hpp"

struct S_0033C838;
namespace nw { namespace gfx { class AnimResultTransform; } }
namespace nw { namespace gfx { class CalculatedTransform; } }
namespace nw { namespace gfx { class TransformBlendOperationStandard; } }

// 0xc bytes, as far as is known
struct S_0033C838
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// The weights are those of the scale, the rotation and the translation. AccurateScale blends the scale's logarithms, Slerp blends the rotations as quaternions.
// 0x8 bytes, as far as is known
class nw::gfx::TransformBlendOperationStandard
{
public:
    virtual ~TransformBlendOperationStandard(); // 002A801C v00
    virtual bool blend(nw::gfx::CalculatedTransform* out, void* work, nw::gfx::CalculatedTransform* source, f32* weights); // 0033C838 v08
    virtual bool normalize(nw::gfx::CalculatedTransform* transform, void* work); // 0033C888 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void copyResultToTarget(nw::gfx::CalculatedTransform* target, nw::gfx::AnimResultTransform* result) { *target = result->mTransform; } // v14
    virtual void copyTargetToResult(nw::gfx::AnimResultTransform* result, nw::gfx::CalculatedTransform* target) { result->mTransform = *target; } // v18

    bool mCanBlend; // 4
    bool mNeedsNormalization; // 5
    u8 unk6[0x2];
};
