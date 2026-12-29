#pragma once

#include "Library/Model/AnimPlayerBase.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_001C34A0_;
namespace al { class AnimInterpTable; }
namespace al { class AnimPlayerSkl; }
namespace nw { namespace gfx { class AnimInterpolator; } }
namespace nw { namespace gfx { class Model; } }
namespace nw { namespace gfx { class SkeletalModel; } }
namespace nw { namespace gfx { class TransformAnimEvaluator; } }
namespace nw { namespace os { class IAllocator; } }

// Plays the animations of a model's skeleton: one at a time, or several blended into one another.
// 0x28 bytes
class al::AnimPlayerSkl : public al::AnimPlayerBase
{
public:
    AnimPlayerSkl(S_001C34A0_* resModel, nw::gfx::SkeletalModel* gfxModel, nw::os::IAllocator* allocator, s32 blendAnimMax); // 001C4404
    virtual bool updatePlaying(); // 001C4284 v00
    nw::gfx::TransformAnimEvaluator* getAnimObj(s32 index); // 0024E384
    void cancelInterp(); // 001D9434
    void startAnim(const char* animName, s32 index, const char* actionName); // 0024E774
    void clearBlendAnims(); // 0024E948
    void setBlendWeight(s32 index, f32 weight); // 00242B8C
    f32 getFrameMax(s32 index); // 00244018
    const char* getPlayingAnimName(s32 index); // 00262588
    f32 getAnimFrameMax(const char* animName); // 002624E4
    bool isAnimExist(const char* animName); // 002624FC
    void setAnimFrameRate(s32 index, f32 frameRate); // 00243944
    void setAnimFrame(s32 index, f32 frame); // 0024AC74
    f32 getAnimFrameRate(s32 index); // 00262444
    f32 getAnimFrame(s32 index); // 00262540
    bool isExistAnimObj(s32 index); // 00249544
    s32 getAnimObjNum(); // 002495B4
    f32 getBlendWeight(s32 index); // 0033084C
    void calcAnim(); // 001C4368
    static al::AnimPlayerSkl* tryCreate(S_001C34A0_* resModel, nw::gfx::Model* gfxModel, nw::os::IAllocator* allocator, s32 blendAnimMax); // 001C43B0

    nw::gfx::SkeletalModel* mGfxModel; // C
    nw::gfx::TransformAnimEvaluator* mAnimObj; // 10
    nw::gfx::AnimInterpolator* mBlender; // 14
    sead::PtrArrayImpl mBlendAnimObjs; // 18
    al::AnimInterpTable* mInterpTable; // 24
};
