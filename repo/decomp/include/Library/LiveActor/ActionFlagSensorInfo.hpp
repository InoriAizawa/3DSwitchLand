#pragma once

#include "Library/Action/ActionFlagState.hpp"
#include "Types.hpp"

namespace al { class ActionFlagSensorInfo; }

// 0xc bytes, as far as is known
class al::ActionFlagSensorInfo
{
public:
    ActionFlagSensorInfo(); // 001DD5CC

    const char* mSensorName; // 0
    ActionFlagState mState; // 4
    s16 mStartFrame; // 6
    s16 mEndFrame; // 8
    u8 unkA[0x2];
};
