#pragma once

#include "Types.hpp"

namespace sead { class TickSpan; }

// 0x8 bytes, as far as is known
class sead::TickSpan
{
public:
    u32 mSpanLow; // 0
    s32 mSpanHigh; // 4
};

void calcTickSpan(sead::TickSpan* out, s32 unused, u32 endLow, s32 endHigh, u32 startLow, s32 startHigh); // 002F3694
