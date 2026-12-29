#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// 0x10 bytes, as far as is known
class FootPrintTiming
{
public:
    FootPrintTiming(); // 0015C0D4

    s32 mFrame; // 0
    sead::Vector3f mOffset; // 4
};
