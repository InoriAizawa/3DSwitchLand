u64 _ll_ufrom_f(s32 value, s32 unused)
{
    const u32 cInfinity = 0xFF000000, cOne = 0x7F000000;
    u32 size = value << 1;                                               // without the sign
    s32 shift = 0xBE - (s32)(size >> 24);                                // how far the mantissa is below the highest digit
    if (value < 0 ? size >= cOne : shift < 0) {
        if (size > cInfinity) return 0;                                  // not a number
        return _ll_ufrom_f_saturate(value);
    }
    if (value < 0) return 0;
    u64 mantissa = (u64)(0x80000000 | value << 8) << 32;
    return shift < 64 ? mantissa >> shift : 0;
}
