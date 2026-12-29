#pragma once

#include "Types.hpp"

// 0xa bytes, as far as is known
class ErrEulaReserved
{
public:
    void clear(); // 00377D14

    u16 unk0; // 0
    u16 unk2; // 2
    u16 unk4; // 4
    u16 unk6; // 6
    u16 unk8; // 8
};
