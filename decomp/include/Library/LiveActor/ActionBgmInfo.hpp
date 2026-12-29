#pragma once

#include "Types.hpp"

namespace al { class ActionBgmInfo; }

// 0x18 bytes, as far as is known
class al::ActionBgmInfo
{
public:
    ActionBgmInfo(); // 001D2F60

    const char* mActionName; // 0
    s32 mStartFrame; // 4
    const char* mBgmName; // 8
    bool mIsBgmStop; // C
    u8 unkD[0x3];
    s32 mBgmFadeStep; // 10
    bool mIsPlayLineStar; // 14
    bool mIsActive; // 15
    bool mIsDone; // 16
    u8 unk17[0x1];
};
