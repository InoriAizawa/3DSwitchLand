#pragma once

#include "Types.hpp"

// The functions of a PlayerModelHideRequest, by which one of its owners has the player's model hidden.
// 0x10 bytes, as far as is known
class PlayerModelHideSwitch
{
public:
    virtual void show(); // 0019FB2C v00
    virtual void hide(); // 0019FB20 v04
    virtual bool isHide(); // 0032DD24 v08

    bool mIsHide; // 4
    u8 unk5[0xb];
};
