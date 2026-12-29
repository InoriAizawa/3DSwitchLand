#pragma once

#include "Types.hpp"

class FootPrintTiming;

// 0x10 bytes, as far as is known
class FootPrintAction
{
public:
    const char* mActionName; // 0
    s32 mTimingNumMax; // 4
    s32 mTimingNum; // 8
    FootPrintTiming* mTimings; // C
};
