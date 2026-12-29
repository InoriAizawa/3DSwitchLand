#pragma once

#include "Library/Layout/WipeSimple.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class WipeRing;
namespace al { class LayoutActor; }
namespace al { class LayoutAnimator; }
namespace al { class LayoutInitInfo; }
namespace al { class LayoutKeeper; }
namespace nw { namespace lyt { class AnimTransform; } }

// Plays one animation of a layout.
// 0x1c bytes, as far as is known
class al::LayoutAnimator
{
public:
    LayoutAnimator(al::LayoutKeeper* layoutKeeper); // 001D0B20
    void startAnim(const sead::SafeString& animName, f32 frame); // 0024EB24
    void update(); // 001D0A30
    void applyFrame(); // 001D0A0C
    void clearStarted(); // 001D0A00
    void clearFrame(); // 001D0A20
    void setFrame(f32 frame); // 001D0B0C
    f32 getFrame(); // 00333C44
    f32 getAnimFrameMax(const sead::SafeString& animName); // 00333BB4
    f32 getAnimFrameMax(); // 00333BD0
    bool isAnimEnd(); // 00333BF8

    al::LayoutKeeper* mLayoutKeeper; // 0
    sead::SafeString mAnimName; // 4
    f32 mFrame; // C
    f32 mFrameRate; // 10
    bool mIsPaused; // 14
    bool mIsStarted; // 15
    u8 unk16[0x2];
    nw::lyt::AnimTransform* mAnimTransform; // 18
};

// The black that closes around Mario's place on the screen, with a layout of its own for the lower screen.
// 0x38 bytes, as far as is known
class WipeRing : public al::WipeSimple
{
public:
    WipeRing(const al::LayoutInitInfo& info); // 0031A2FC
    virtual void appear(); // 0031A1A8 v04
    virtual void kill(); // 0031A184 v08

    al::LayoutActor* mLowerRing; // 34
};

namespace al { f32 getLayoutAnimFrameMax(al::LayoutActor* layout); } // 00250F30
namespace al { void setLayoutAnimFrameRate(al::LayoutActor* layout, f32 frameRate); } // 00250F54
