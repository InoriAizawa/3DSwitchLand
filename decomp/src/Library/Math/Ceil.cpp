#include "Library/Math/Ceil.hpp"

#include "Raw.hpp"
#include "Types.hpp"

f32 ceilF(f32 x)
{
    s32 valueBits = bits(x);
    s32 exponent = (s32)((u32)(valueBits << 1) >> 0x18) - 0x7F;
    if (exponent >= 0x17) return x;
    f32 x2 = x + 1e30f;
    if (exponent >= 0) {
        if ((valueBits & lsr(0x7FFFFF, exponent)) == 0) return x;
        if (x2 > 0.0f) {
            if (valueBits > 0) valueBits += lsr(0x800000, exponent);
            valueBits &= ~lsr(0x7FFFFF, exponent);
        }
    } else if (0.0f < x2) {
        s32 signBits = valueBits;
        if (signBits > 0) {
            valueBits = 0x3F800000;
        } else if (signBits < 0) {
            valueBits = (s32)(s32)0x80000000;
        }
    }
    return flt(valueBits);
}
