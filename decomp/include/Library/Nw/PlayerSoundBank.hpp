#pragma once

#include "Types.hpp"

// 0xc bytes, as far as is known
class PlayerSoundBank
{
public:
    bool mIsLoadBank; // 0
    u8 unk1[0x3];
    s32 mMarioBankId; // 4
    s32 mLuigiBankId; // 8
};
