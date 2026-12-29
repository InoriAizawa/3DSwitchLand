void __aeabi_memcpy(void* dst, void* src, u32 size)
{
    u8* to = (u8*)dst;
    const u8* from = (u8*)src;
    if (size > 3) {
        for (; ((u32)to & 3) != 0; --size) *to++ = *from++;
        if (((u32)from & 3) == 0) {
            memcpy(to, from, size);
            return;
        }
        for (; size >= 4; size -= 4) {
            copy<1>(to, from);
            to += 4;
            from += 4;
        }
    }
    for (; size != 0; --size) *to++ = *from++;
}
