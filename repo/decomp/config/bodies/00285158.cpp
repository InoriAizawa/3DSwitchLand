s32 strlcpy(const char* dst, const char* src, s32 size)
{
    s32 word;
    const char* last = &dst[size - 1];
    const char* srcStart = src;
    if ((((s32)dst | (s32)src) & 3) == 0) {
        for (;;) {
            word = field<s32>(src, 0x0);
            if (&dst[4] > last || (word + (s32)(s32)0xFEFEFEFF & ~word & (s32)0x80808080) != 0) break;
            src = &src[4];
            *(s32*)dst = word;
            dst = &dst[4];
        }
        for (;;) {
            s32 srcWord = field<s32>(src, 0x0);
            if ((srcWord + (s32)(s32)0xFEFEFEFF & ~srcWord & (s32)0x80808080) != 0) break;
            src = &src[4];
        }
        while (*src != 0) {
            src = &src[1];
        }
        for (;;) {
            const char* p3 = dst;
            if (p3 == last) *((char*)dst) = 0;
            if (p3 >= last) break;
            *((char*)dst) = word;
            dst = &dst[1];
            if ((u8)word == 0) break;
            word = (u32)word >> 8;
        }
    } else {
        while (last > dst) {
            char letter = *src;
            if (letter == 0) break;
            src = &src[1];
            *((char*)dst) = letter;
            dst = &dst[1];
        }
        if (dst <= last) *((char*)dst) = 0;
        while (*src != 0) {
            src = &src[1];
        }
    }
    return (s32)&src[(s32)srcStart * -1];
}
