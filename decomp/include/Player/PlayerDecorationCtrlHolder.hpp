#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

// The controllers of a decoration, such as those of a hand's shape and color.
// 0x8 bytes
class PlayerDecorationCtrlHolder
{
public:
    PlayerDecorationCtrlHolder(s32 maxCtrlNum); // 001A4D14
    virtual void init(); // 001A4C94 v00
    virtual void update(); // 001A4CD4 v04
    void append(void* ctrl); // 0025DE9C

    sead::PtrArrayImpl* mCtrls; // 4
};
