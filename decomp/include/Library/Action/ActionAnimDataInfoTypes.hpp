#pragma once

#include "Types.hpp"

namespace al { class ActionAnimDataInfo; }

// 0xc bytes, as far as is known
class al::ActionAnimDataInfo
{
public:
    ActionAnimDataInfo(); // 001D7B7C

    const char* mName; // 0
    f32 mFrame; // 4
    bool mIsKeepAnim; // 8
    bool mIsActionAnim; // 9
    u8 unkA[0x2];
};
