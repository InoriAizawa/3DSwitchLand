#pragma once

#include "Types.hpp"

namespace al { class EffectResourceInfo; }

// 0x10 bytes, as far as is known
class al::EffectResourceInfo
{
public:
    EffectResourceInfo(); // 001D8D48

    const char* mResourceName; // 0
    const char* mMaterialType; // 4
    s32 mResourceId; // 8
    bool mIsInfiniteEmission; // C
    bool mIsInfiniteLife; // D
    u8 unkE[0x2];
};

void func_001D8D6C(s32* a0); // 001D8D6C
