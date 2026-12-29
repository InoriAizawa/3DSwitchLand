#pragma once

#include "Types.hpp"

// While it is on, the player's speed up and down has no limit: a hip drop and a statue fall faster than anything else.
// 0x8 bytes, as far as is known
class PlayerVerticalLimitSkipFlag
{
public:
    virtual void on(); // 001B99D8 v00
    virtual void off(); // 001B99E4 v04
    virtual bool isOn(); // 0032EF80 v08

    bool mIsOn; // 4
    u8 unk5[0x3];
};
