#pragma once

#include "Types.hpp"

namespace cfl { class Primitive; }

// 0x8 bytes, as far as is known
class cfl::Primitive
{
public:
    u16 mMode; // 0
    u16 mIndexNum; // 2
    u16 mFirstIndex; // 4
    u8 unk6[0x2];
};
