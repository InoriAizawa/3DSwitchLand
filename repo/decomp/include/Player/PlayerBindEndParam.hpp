#pragma once

#include "Types.hpp"

// 0x1c bytes, as far as is known
class PlayerBindEndParam
{
public:
    const char* mAnimName; // 0
    const char* mFallAnimName; // 4
    const char* mSwimAnimName; // 8
    bool mIsUseInput; // C
    u8 unkD[0x3];
    s32 mIgnoreInputFrame; // 10
    bool mIsValidSideMove; // 14
    bool mIsValidTurn; // 15
    bool mIsValidBackMove; // 16
    u8 unk17[0x1];
    f32 mGravityAccel; // 18
};
