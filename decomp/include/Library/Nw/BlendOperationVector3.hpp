#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AnimResultVector3; } }
namespace nw { namespace gfx { class BlendOperationVector3; } }

// 0x8 bytes, as far as is known
class nw::gfx::BlendOperationVector3
{
public:
    virtual void vf00(); // 002C9530 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool blend(nw::gfx::AnimResultVector3* result, void* work, nw::gfx::AnimResultVector3* source, f32* weight); // 003421E4 v08
    virtual bool normalize(nw::gfx::AnimResultVector3* result, void* work) { return true; } // v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void copyResultToTarget(sead::Vector3f* target, nw::gfx::AnimResultVector3* result); // 003421DC v14
    virtual void copyTargetToResult(nw::gfx::AnimResultVector3* result, sead::Vector3f* target); // 003421D4 v18

    bool mCanBlend; // 4
    bool mNeedsNormalization; // 5
    u8 unk6[0x2];
};
