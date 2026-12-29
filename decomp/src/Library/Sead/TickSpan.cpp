#include "Library/Sead/TickSpan.hpp"

#include "Types.hpp"

void calcTickSpan(sead::TickSpan* out, s32 unused, u32 endLow, s32 endHigh, u32 startLow, s32 startHigh)
{
    out->mSpanHigh = endHigh - startHigh - ((endLow >= startLow) ^ 1);
    out->mSpanLow = endLow - startLow;
}
