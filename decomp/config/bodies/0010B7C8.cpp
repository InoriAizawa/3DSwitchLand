// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern ExtendedFloat _btod_ediv(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding) __asm__("func_0010B7C8");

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

static bool isNormal(const ExtendedFloat& number)
{
    return (number.mHigh & 0x80000000) != 0 && (number.mExponent & 0x40000000) == 0;
}

VALUE_IN_REGS ExtendedFloat _btod_ediv(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding)
{
    if (!isNormal(a) || !isNormal(b)) return a;

    u64 divisor = (u64)b.mHigh << 32 | b.mLow;
    u64 rest = (u64)a.mHigh << 32 | a.mLow;
    s32 exponent = (a.mExponent & 0xFFFFFF) - (b.mExponent & 0xFFFFFF) + 0x3FFE;
    bool isDigit = rest >= divisor;                                      // the digit in front of the others
    if (isDigit) {
        rest -= divisor;
        ++exponent;
    }

    // Digit by digit: the 64 of the result and one more, which decides about the rounding.
    u64 mantissa = isDigit;
    for (s32 i = isDigit ? 1 : 0; i < 64; ++i) {
        bool carry = (rest >> 63) != 0;
        rest <<= 1;
        isDigit = carry || rest >= divisor;
        if (isDigit) rest -= divisor;
        mantissa = mantissa << 1 | isDigit;
    }
    bool isHalf = (rest >> 63) != 0 || rest << 1 >= divisor;
    bool isExact = rest == 0 || (isHalf && rest << 1 == divisor);
    u32 lost = (isHalf ? 0x80000000 : 0) | !isExact;
    return round((a.mExponent ^ b.mExponent) & 0x80000000, exponent, mantissa, lost, rounding);
}
