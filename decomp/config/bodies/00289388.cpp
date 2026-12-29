// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern ExtendedFloat _btod_emul(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding) __asm__("func_00289388");

// Brings a result to 64 digits. Of the digits behind them, lost holds the first 32 (the lowest is also set if any digit
// after those is). rounding: 0 to the nearest, -1 down, all others up.
static ExtendedFloat round(u32 sign, s32 exponent, u64 mantissa, u32 lost, s32 rounding)
{
    if (exponent < 0) {                                                  // too small: the digits move down until the exponent is 0
        s32 shift = -exponent;
        bool isInexact = lost != 0;
        if (shift > 64) {
            isInexact = isInexact || mantissa != 0;
            lost = 0;
        } else if (shift == 64) {
            isInexact = isInexact || (u32)mantissa != 0;
            lost = mantissa >> 32;
        } else {
            isInexact = isInexact || (shift > 32 && (u32)mantissa << (64 - shift) != 0);
            lost = shift > 32 ? mantissa >> (shift - 32) : (u32)mantissa << (32 - shift);
        }
        mantissa = shift < 64 ? mantissa >> shift : 0;
        lost |= isInexact;
        exponent = 0;
    }

    bool isRoundedUp = rounding != -1;
    if (rounding == 0) isRoundedUp = lost > 0x80000000 || (lost == 0x80000000 && (mantissa & 1) != 0);
    if (lost != 0 && isRoundedUp) {
        ++mantissa;
        if (mantissa == 0) {
            mantissa = 0x8000000000000000;
            ++exponent;
        }
    }
    ExtendedFloat result = { exponent | sign, (u32)(mantissa >> 32), (u32)mantissa };
    return result;
}

VALUE_IN_REGS ExtendedFloat _btod_emul(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding)
{
    if (((a.mExponent | b.mExponent) & 0x40000000) != 0) return a;

    // The product has 128 digits.
    u64 lowLow = (u64)a.mLow * b.mLow;
    u64 lowHigh = (u64)a.mLow * b.mHigh;
    u64 highLow = (u64)a.mHigh * b.mLow;
    u64 highHigh = (u64)a.mHigh * b.mHigh;
    u64 middle = (lowLow >> 32) + (u32)lowHigh + (u32)highLow;
    u64 mantissa = highHigh + (lowHigh >> 32) + (highLow >> 32) + (middle >> 32);
    u32 lost = (u32)middle | ((u32)lowLow != 0);

    s32 exponent = (a.mExponent & 0xFFFFFF) + (b.mExponent & 0xFFFFFF) - 0x3FFE;
    if ((mantissa >> 63) == 0) {
        mantissa = mantissa << 1 | lost >> 31;
        lost <<= 1;
        --exponent;
    }
    return round((a.mExponent ^ b.mExponent) & 0x80000000, exponent, mantissa, lost, rounding);
}
