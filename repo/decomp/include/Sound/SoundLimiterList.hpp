#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

namespace al { class SoundLimiter; }
namespace al { class SoundLimiterList; }

// 0xc bytes, as far as is known
class al::SoundLimiterList
{
public:
    SoundLimiterList(s32 maxNum); // 001D2498
    void add(al::SoundLimiter* limiter); // 001D23EC

    sead::PtrArray<al::SoundLimiter> mLimiters; // 0
};
