#pragma once

#include "Types.hpp"

namespace al { class SoundBankList; }

// 0xc bytes, as far as is known
class al::SoundBankList
{
public:
    SoundBankList(); // 001CD448
    void allocItems(s32 num); // 001CD428

    const char* mName; // 0
    s32* mItemIds; // 4
    s32 mItemNum; // 8
};
