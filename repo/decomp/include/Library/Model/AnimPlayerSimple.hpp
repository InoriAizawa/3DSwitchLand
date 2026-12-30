#pragma once

#include "Library/Model/AnimPlayerBase.hpp"
#include "Types.hpp"

struct S_001C34A0_;
namespace al { class AnimPlayerSimple; }
namespace al { class AnimResource; }
namespace nw { namespace anim { class ResAnim; } }
namespace nw { namespace gfx { class AnimEvaluator; } }
namespace nw { namespace gfx { class Model; } }
namespace nw { namespace os { class IAllocator; } }

// This is al::AnimPlayerSimple: one animation object that plays one animation at a time.
// 0x1c bytes
class al::AnimPlayerSimple : public al::AnimPlayerBase
{
public:
    AnimPlayerSimple(nw::gfx::Model* gfxModel); // 0024E3EC
    virtual void init(S_001C34A0_* resModel, nw::os::IAllocator* allocator) {} // v04
    virtual void bindAnim(nw::gfx::AnimEvaluator* animObj) {} // v08
    void calcAnim(); // 00271D98
    bool startAnim(const char* animName); // 0024E9A0
    const char* getPlayingAnimName(); // 00262560
    bool isAnimOneTime(const char* animName); // 00249474
    bool isAnimEnd(); // 0024EB84
    f32 getAnimFrameMax(const char* animName); // 002624A4
    bool isAnimExist(const char* animName); // 002624BC
    f32 getFrameRate(); // 00262428
    f32 getFrame(); // 00262524
    void setFrameRate(f32 frameRate); // 002439F8
    void setFrame(f32 frame); // 0024AD34
    virtual bool updatePlaying(); // 001CE180

    nw::gfx::Model* mGfxModel; // C
    nw::gfx::AnimEvaluator* mAnimObj; // 10
    nw::anim::ResAnim* mEmptyAnim; // 14
    al::AnimResource* mCurrentResource; // 18
};
