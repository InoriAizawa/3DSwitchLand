void memmove(void* dst, void* src, u32 size)
{
    if (dst < src || size <= (u32)dst - (u32)src) {
        __aeabi_memcpy(dst, src, size);
        return;
    }

    // The two overlap: from the end to the start.
    u8* to = (u8*)dst + size;
    const u8* from = (u8*)src + size;
    if (size > 3) {
        for (; ((u32)to & 3) != 0; --size) *--to = *--from;
        if (((u32)from & 3) == 0) {
            copyWordsBackward(to, from, size);
            return;
        }
        for (; size >= 4; size -= 4) {
            to -= 4;
            from -= 4;
            copy<1>(to, from);
        }
    }
    for (; size != 0; --size) *--to = *--from;
}
