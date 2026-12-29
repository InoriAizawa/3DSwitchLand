#pragma once

#include "Layout/PaneMovement.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PaneMovementSound;
class PaneMovementSwing;
class PhotoLayout;
namespace al { class ByamlIter; }
namespace al { class LayoutActor; }

// Swings a pane in the photo to and fro, like something that hangs.
// 0x40 bytes
class PaneMovementSwing : public PaneMovement
{
public:
    PaneMovementSwing(PhotoLayout* layout); // 0032127C
    virtual void init(const al::ByamlIter& iter); // 00320F7C v0C
    virtual void reset(); // 0032111C v10
    virtual void applyAccel(const sead::Vector3f& accel); // 00321164 v14
    virtual void shake(); // 00320F38 v18

    const char* mPaneName; // C
    PaneMovementSound* mSoundTrigger; // 10
    PaneMovementSound* mSoundSwing; // 14
    sead::Vector3f mPaneRotate; // 18
    f32 mRotateOffset; // 24
    f32 mVelocity; // 28
    f32 mAccel; // 2C
    f32 mMaxRotate; // 30
    f32 mReboundRate; // 34
    f32 mFriction; // 38
    bool mIsUseAccel; // 3C
    u8 unk3D[0x3];
};

namespace al { F3 getPaneLocalRotate(al::LayoutActor* layout, const sead::SafeString& paneName); } // 001C7FA0
