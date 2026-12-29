#pragma once

#include "Types.hpp"

namespace sead { class Vector3u; }

// 0xc bytes, as far as is known
class sead::Vector3u
{
public:
    u32 x; // 0
    u32 y; // 4
    u32 z; // 8
};
