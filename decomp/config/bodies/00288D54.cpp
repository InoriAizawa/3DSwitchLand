// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern ExtendedFloat _btod_d2e(u32 high, u32 low) __asm__("func_0010B790");
VALUE_IN_REGS extern ExtendedFloat _btod_ediv(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding) __asm__("func_0010B7C8");
VALUE_IN_REGS extern ExtendedFloat _btod_emul(const ExtendedFloat& a, const ExtendedFloat& b, s32 rounding) __asm__("func_00289388");
extern FpDigits _fp_digits(char* digits, const DoubleBits* value, s32 wanted, bool isFixed) __asm__("func_00288D54");

// The decimal digits of a number, without its sign. wanted says how many, or with isFixed how many behind the point.
FpDigits _fp_digits(char* digits, const DoubleBits* value, s32 wanted, bool isFixed)
{
    const s32 mostDigits = 17;
    const s32 rounding = 0;                                              // to the nearest: this library knows no other way
    // The same in two halves makes 1 of the lowest digit in a number of 64 bits: emul and ediv round it to an integer then.
    const s32 halfOfInteger = (0x3FFF + 63) / 2;

    u32 low = value->mLow;
    u32 high = value->mHigh;
    s32 binaryExponent = high << 1 >> 21;
    if (binaryExponent == 0) binaryExponent = -1;

    FpDigits result;
    if ((high << 1 | low) == 0) {
        s32 count = 0;
        s32 exponent = -wanted - 1;
        if (!isFixed) {
            for (; count < wanted; ++count) digits[count] = '0';
            count = wanted;
            exponent = 0;
        }
        digits[count] = '\0';
        result.mIsFixed = isFixed;
        result.mExponent = exponent;
        result.mDigitNum = count;
        return result;
    }

    s32 exponent = (binaryExponent - 1023) * 0x4D10 >> 16;               // times log10(2), which may be one too few
    for (;;) {
        s32 shift = isFixed ? -wanted : exponent - wanted + 1;           // the power of 10 of the last digit
        ExtendedFloat power = _btod_etento(shift > 0 ? shift : -shift, rounding);
        ExtendedFloat number = _btod_d2e(high, low);
        number.mExponent -= halfOfInteger;
        if (shift > 0) {
            power.mExponent += halfOfInteger;
            number = _btod_ediv(number, power, rounding);
        } else {
            power.mExponent -= halfOfInteger;
            number = _btod_emul(number, power, rounding);
        }
        u64 rest = (u64)number.mHigh << 32 | number.mLow;
        if ((number.mExponent & 0xFFFF) != 0) rest = 0x7FFFFFFFFFFFFFFF;  // too large for 64 bits

        if (!isFixed) {
            for (s32 i = wanted - 1; i >= 0; --i, rest /= 10) digits[i] = '0' + rest % 10;
            if (rest != 0) {
                ++exponent;
            } else if (digits[0] == '0') {
                --exponent;
            } else {
                result.mDigitNum = wanted;
                result.mExponent = exponent;
                break;
            }
        } else {
            s32 count = 0;
            for (; rest != 0 && count < mostDigits; rest /= 10) digits[count++] = '0' + rest % 10;
            if (rest == 0) {
                for (s32 i = 0, j = count - 1; i < j; ++i, --j) {
                    char digit = digits[j];
                    digits[j] = digits[i];
                    digits[i] = digit;
                }
                result.mDigitNum = count;
                result.mExponent = count - wanted - 1;
                break;
            }
            wanted = mostDigits;                                         // more than there can be: only the first ones
            isFixed = false;
        }
    }
    digits[result.mDigitNum] = '\0';
    result.mIsFixed = isFixed;
    return result;
}
