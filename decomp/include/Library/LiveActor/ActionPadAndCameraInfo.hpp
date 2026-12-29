#pragma once

#include "Types.hpp"

namespace al { class ActionPadAndCameraInfo; }

// 0x2c bytes, as far as is known
class al::ActionPadAndCameraInfo
{
public:
    ActionPadAndCameraInfo(); // 001E4C64

    const char* mActionName; // 0
    s32 mStartFrame; // 4
    s32 mEndFrame; // 8
    const char* mCameraShakeName; // C
    const char* mCameraShakeNameMiddle; // 10
    const char* mCameraShakeNameFar; // 14
    f32 mDistanceNear; // 18
    f32 mDistanceFar; // 1C
    f32 mDistanceInvalid; // 20
    bool mIsActive; // 24
    bool mIsInFrameRange; // 25
    u8 unk26[0x2];
    f32 mLastShakeFrame; // 28
};
