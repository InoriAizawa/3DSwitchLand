#pragma once

#include "Types.hpp"

namespace al { class ActionEffectInfo; }
namespace al { class EffectActionInfo; }

// 0xc bytes, as far as is known
class al::ActionEffectInfo
{
public:
    ActionEffectInfo(); // 001DD5B8

    al::EffectActionInfo* mActionInfo; // 0
    const char* mEffectName; // 4
    bool mIsActive; // 8
    u8 unk9[0x3];
};
