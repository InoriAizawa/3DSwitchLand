#pragma once

#include "Types.hpp"

namespace al { class EffectActionInfo; }

// 0x14 bytes, as far as is known
class al::EffectActionInfo
{
public:
    EffectActionInfo(); // 001CDC94

    const char* mActionName; // 0
    s32 mStartFrame; // 4
    s32 mEndFrame; // 8
    bool mIsKeepEmitter; // C
    u8 unkD[0x7];
};
