#pragma once

#include "Layout/PaneMovement.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PaneMovementSound;
class PaneMovementSquash;
class PaneMovementSquashNrvSquash;
class PhotoLayout;
namespace al { class ByamlIter; }
namespace al { class LayoutActor; }

// Squashes a pane in the photo; the Kuribo of the world 5 photo counts its squashes with sounds.
// 0x4c bytes
class PaneMovementSquash : public PaneMovement
{
public:
    PaneMovementSquash(PhotoLayout* layout); // 0011FEC8
    virtual void init(const al::ByamlIter& iter); // 0011F97C v0C
    virtual void reset(); // 0011FB38 v10
    virtual void applyAccel(const sead::Vector3f& accel); // 0011FB90 v14
    virtual void shake(); // 0011F948 v18
    void exeSquash(); // 0011FB9C

    const char* mPaneName; // C
    PaneMovementSound* mSoundTrigger; // 10
    PaneMovementSound* mSoundSquash; // 14
    sead::Vector2f mPaneScale; // 18
    sead::Vector2f mScaleRate; // 20
    f32 mVelocity; // 28
    f32 mAccel; // 2C
    f32 mMinScale; // 30
    f32 mMaxScale; // 34
    f32 mReboundRate; // 38
    f32 mFriction; // 3C
    bool mIsSameScaleXY; // 40
    u8 unk41[0x3];
    s32 mSquashCount; // 44
    s8 mSquashCountTimer; // 48
    u8 unk49[0x3];
};

namespace al { F2 getPaneLocalScale(al::LayoutActor* actor, const sead::SafeString& paneName); } // 001C2D80

extern PaneMovementSquashNrvSquash sPaneMovementSquashNrvSquash;
