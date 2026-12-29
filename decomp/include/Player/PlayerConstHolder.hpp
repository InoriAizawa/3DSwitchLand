#pragma once

#include "Types.hpp"

class PlayerConst;

// 0x14 bytes, as far as is known
class PlayerConstHolder
{
public:
    s32 unk0; // 0
    u8 unk4[0xc];
    PlayerConst* mPlayerConst; // 10
};
