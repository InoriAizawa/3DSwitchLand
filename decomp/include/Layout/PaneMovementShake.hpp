#pragma once

#include "Layout/PaneMovement.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class PaneMovementShake;
class PaneMovementShakeNrvShake;
class PaneMovementSound;
class PaneMovementSpeedHistory;
class PhotoLayout;
struct S_0011F5B8;
struct S_C_003C4D08_18;
namespace al { class ByamlIter; }

// 0x10 bytes, as far as is known
struct S_C_003C4D08_18
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_0011F5B8
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// Shakes a pane in the photo around its place, on a spring.
// 0x5c bytes
class PaneMovementShake : public PaneMovement
{
public:
    PaneMovementShake(PhotoLayout* layout); // 0011F888
    virtual void init(const al::ByamlIter& iter); // 0011F2F0 v0C
    virtual void reset(); // 0011F54C v10
    virtual void applyAccel(const sead::Vector3f& accel); // 0011F5B8 v14
    virtual void shake(); // 0011F228 v18
    void exeShake(); // 0011F5F4

    const char* mPaneName; // C
    PaneMovementSound* mSoundTrigger; // 10
    PaneMovementSound* mSoundShake; // 14
    PaneMovementSpeedHistory* mSpeedHistory; // 18
    sead::Vector3f mPaneTrans; // 1C
    sead::Vector3f mOffset; // 28
    sead::Vector3f mVelocity; // 34
    sead::Vector2f mShakeAxis; // 40
    f32 mAccel; // 48
    f32 mMaxRadius; // 4C
    f32 mReboundRate; // 50
    f32 mFriction; // 54
    bool mIsRandom; // 58
    bool mIsUseAccel; // 59
    bool mIsSoundHeld; // 5A
    u8 unk5B[0x1];
};

extern PaneMovementShakeNrvShake sPaneMovementShakeNrvShake;
