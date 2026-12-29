#pragma once

#include "Library/Nw/BaseAnimEvaluator.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Types.hpp"

namespace nw { namespace anim { class ResAnim; } }
namespace nw { namespace gfx { class AnimGroup; } }
namespace nw { namespace gfx { class CalculatedTransform; } }
namespace nw { namespace gfx { class TransformAnimEvaluator; } }
namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// Plays an animation of joints. If it has a cache, each joint is worked out only once per frame.
// 0x70 bytes, as far as is known
class nw::gfx::TransformAnimEvaluator : public nw::gfx::BaseAnimEvaluator
{
public:
    ~TransformAnimEvaluator(); // 002A6A18
    virtual nw::ut::internal::RuntimeTypeInfo* getRuntimeTypeInfo(); // 0033B6CC v08
    virtual s32 tryBind(nw::gfx::AnimGroup* animGroup); // 002A69E0 v0C
    virtual void* getResult(void* out, s32 memberIndex); // 0033B994 v18
    virtual bool hasMemberAnim(s32 memberIndex); // 0033B444 v1C
    virtual void updateCache(); // 002A6158 v20
    virtual void changeAnim(nw::anim::ResAnim* resAnim); // 002A609C v24
    nw::gfx::CalculatedTransform* evaluateTransformAnim(nw::gfx::CalculatedTransform* out, nw::anim::ResTransformAnim* anim, nw::math::Transform3* original, f32 frame, bool isUseOriginal); // 0022EC48
    void updateIgnoreFlags(nw::gfx::CalculatedTransform* transform); // 0022F300
    void resetMissingCurves(nw::gfx::AnimGroup* animGroup, nw::anim::ResAnim* resAnim); // 002A61F8
    nw::gfx::CalculatedTransform* evaluateMember(nw::gfx::CalculatedTransform* out, s32 memberIndex, bool isUseOriginal); // 0033B4A4
    nw::gfx::CalculatedTransform* evaluateBakedTransformAnim(nw::gfx::CalculatedTransform* out, nw::anim::ResBakedTransformAnim* anim, nw::math::Transform3* original, f32 frame, bool isUseOriginal); // 0033B6D8
    void evaluateToTarget(nw::gfx::CalculatedTransform* target, s32 memberIndex); // 0033B49C

    bool mIsCacheDirty; // 58
    bool mIsCacheSizeFixed; // 59
    u8 unk5A[0x1];
    bool mIsIgnoreScale; // 5B
    bool mIsIgnoreRotate; // 5C
    bool mIsIgnoreTranslate; // 5D
    u8 unk5E[0x2];
    nw::gfx::CalculatedTransformArray mCache; // 60
};
