#pragma once

#include "Library/Nw/AnimResultTransform.hpp"
#include "Library/Nw/TransformBlendOperationStandard.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class AnimResultTransform; } }
namespace nw { namespace gfx { class BlendOperationTransform; } }
namespace nw { namespace gfx { class CalculatedTransform; } }

// Blends transforms that come as animation results. The names of the blend operations describe what they do; the library's own names aren't known.
// 0x10 bytes, as far as is known
class nw::gfx::BlendOperationTransform
{
public:
    virtual ~BlendOperationTransform(); // 002A5D68 v00
    virtual bool blend(nw::gfx::AnimResultTransform* result, void* work, nw::gfx::AnimResultTransform* source, f32* weight); // 0033AD90 v08
    virtual bool normalize(nw::gfx::AnimResultTransform* result, void* work); // 0033AE1C v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void copyResultToTarget(nw::gfx::CalculatedTransform* target, nw::gfx::AnimResultTransform* result); // 0033B400 v14
    virtual void copyTargetToResult(nw::gfx::AnimResultTransform* result, nw::gfx::CalculatedTransform* target); // 0033AFA8 v18

    bool mCanBlend; // 4
    bool mNeedsNormalization; // 5
    u8 unk6[0x2];
    nw::gfx::TransformBlendOperationStandard mOperation; // 8
};

f32 logF(f32 x); // 00215E44
namespace nw { namespace gfx { bool orthonormalizeRotation(nw::gfx::CalculatedTransform* transform); } } // 00216004
namespace nw { namespace gfx { void blendTranslate(void* operation, nw::gfx::CalculatedTransform* out, nw::gfx::CalculatedTransform* source, f32 weight); } } // 00216148
namespace nw { namespace gfx { void blendRotateMatrix(void* operation, nw::gfx::CalculatedTransform* out, nw::gfx::CalculatedTransform* source, f32 weight); } } // 002161DC
namespace nw { namespace gfx { void blendScale(void* operation, nw::gfx::CalculatedTransform* out, nw::gfx::CalculatedTransform* source, f32 weight); } } // 002162C0
namespace nw { namespace gfx { void blendScaleLogarithm(void* operation, nw::gfx::CalculatedTransform* out, nw::gfx::CalculatedTransform* source, f32 weight); } } // 0033AEC0
namespace nw { namespace gfx { void blendRotateSlerp(void* operation, nw::gfx::CalculatedTransform* out, nw::gfx::CalculatedTransform* source, f32 weight); } } // 0033AFDC
namespace nw { namespace gfx { bool convertLogarithmToScale(void* operation, nw::gfx::CalculatedTransform* transform); } } // 0033B3BC
