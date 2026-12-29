#pragma once

#include "Types.hpp"

namespace nw { namespace ut { class Color8; } }

// 0x4 bytes, as far as is known
class nw::ut::Color8
{
public:
    Color8(); // 00298234
    u32 toU32(); // 0022CBE4

    u8 mR; // 0
    u8 mG; // 1
    u8 mB; // 2
    u8 mA; // 3
};
