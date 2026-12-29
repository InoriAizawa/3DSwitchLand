void al::copyString(const char* dst, const char* src, u32 size)
{
    if (((s32)dst & 3) == 0 && ((s32)src & 3) == 0) {
        for (;;) {
            size = (s32)size - 4;
            if ((s32)((s32)size + 4) >= 4) {
                s32 v = field<s32>(src, 0x0);
                src = &src[4];
                if ((v + (s32)(s32)0xFEFEFEFF & ~v & (s32)0x80808080) != 0) break;
                *(s32*)dst = v;
                dst = &dst[4];
                continue;
            }
        LF:;
            size = (s32)size + 4;
            goto L10;
        }
        src = &src[-4];
        goto LF;
    }
L10:;
    for (;;) {
        size = (s32)size - 1;
        if ((s32)((s32)size + 1) >= 1) {
            char src2 = *src;
            src = &src[1];
            *((char*)dst) = src2;
            dst = &dst[1];
            if (src2 != 0) continue;
            break;
        }
        return;
    }
    __aeabi_memclr((void*)dst, size);
}
