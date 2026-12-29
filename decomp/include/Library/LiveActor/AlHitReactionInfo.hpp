#pragma once

#include "Types.hpp"

namespace al { class HitReactionInfo; }

// 0x1c bytes, as far as is known
class al::HitReactionInfo
{
public:
    HitReactionInfo(); // 001DD884

    const char* mReactionName; // 0
    const char* mEffectName; // 4
    f32 mEffectPosOffsetBetweenSensors; // 8
    const char* mSoundName; // C
    const char* mCameraShakeName; // 10
    s32 mStopSceneFrame; // 14
    bool mIsStopSceneForHitEffect; // 18
    u8 unk19[0x3];
};
