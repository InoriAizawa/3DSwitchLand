#pragma once

#include "Layout/PaneMovement.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class PaneMovementBound;
class PaneMovementSound;
class PhotoLayout;
struct S_C_003D51C4_40;
namespace al { class ByamlIter; }

// 0x4 bytes, as far as is known
struct S_C_003D51C4_40
{
    u8 unk0[0x4];
};

// Makes a pane in the photo jump and bounce.
// 0x4c bytes
class PaneMovementBound : public PaneMovement
{
public:
    PaneMovementBound(PhotoLayout* layout); // 00320E8C
    virtual void init(const al::ByamlIter& iter); // 00320B60 v0C
    virtual void reset(); // 00320D4C v10
    virtual void applyAccel(const sead::Vector3f& accel); // 00320D94 v14
    virtual void shake(); // 00320AF8 v18

    const char* mPaneName; // C
    PaneMovementSound* mSoundJump; // 10
    PaneMovementSound* mSoundLand; // 14
    sead::Vector3f mPaneTrans; // 18
    f32 mVelocity; // 24
    f32 mHeight; // 28
    f32 mAccel; // 2C
    f32 mGravity; // 30
    f32 mMaxHeight; // 34
    f32 mReboundRate; // 38
    f32 mFriction; // 3C
    s32 mShakeCount; // 40
    s32 mTriggerTiming; // 44
    s32 mTriggerCycle; // 48
};
