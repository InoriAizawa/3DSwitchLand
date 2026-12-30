#pragma once

#include "Types.hpp"

// Nothing hurts the player while the timer runs or one of three things forbids it: a binding, the statue, the white raccoon dog.
// 0xc bytes
class PlayerDamageInvalidTimer
{
public:
    PlayerDamageInvalidTimer(); // 001A8284
    virtual void invalidate(); // 001A8264 v00
    virtual void validate(); // 001A8258 v04
    virtual void invalidateStatue(); // 001A824C v08
    virtual void validateStatue(); // 001A8240 v0C
    virtual void invalidateRaccoonDogWhite(); // 001A8234 v10
    virtual void validateRaccoonDogWhite(); // 001A8218 v14
    virtual void start(u32 frame); // 001A8224 v18
    virtual bool isInvalid(); // 0032E3A8 v1C
    void update(); // 001A8270

    bool mIsInvalid; // 4
    bool mIsInvalidStatue; // 5
    bool mIsInvalidRaccoonDogWhite; // 6
    u8 unk7[0x1];
    u32 mFrame; // 8
};
