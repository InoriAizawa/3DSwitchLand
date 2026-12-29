#pragma once

#include "Types.hpp"

// What a throw needs to know: whether there is something to throw, and how to throw it.
// 0x4 bytes, as far as is known
class IPlayerThrower
{
public:
    u8 unk0[0x4];
};
