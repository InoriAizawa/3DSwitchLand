extern void copyMemory(void* dst, const void* src, u32 size) __asm__("func_0029234C");

void moveMemory(void* dst, void* src, u32 size)
{
    if (dst < src || size <= (u32)dst - (u32)src) {
        copyMemory(dst, src, size);
        return;
    }

    // The two overlap: from the end to the start.
    u8* to = (u8*)dst + size;
    const u8* from = (u8*)src + size;
    if (size > 8) {
        if (((u32)from & 2) != 0) {
            *--to = *--from;
            *--to = *--from;
            size -= 2;
        }
        if (((u32)from & 1) != 0) {
            *--to = *--from;
            --size;
        }
        s32 offset = (u32)to & 3;
        if (offset == 0) {
            struct Block {
                u32 mWords[8];
            };
            for (; size >= sizeof(Block); size -= sizeof(Block)) {
                to -= sizeof(Block);
                from -= sizeof(Block);
                Block block = *(const Block*)from;                       // all of it, before any of it is overwritten
                *(Block*)to = block;
            }
        } else {
            // Each word that is written consists of the ends of two that were read.
            s32 shift = offset * 8;
            u32* toWord = (u32*)((u32)to & ~3);
            const u32* fromWord = (const u32*)from;
            u32 last = *toWord >> shift << shift;
            for (; size >= 4; size -= 4) {
                u32 word = *--fromWord;
                *toWord-- = last | word >> (32 - shift);
                last = word << shift;
            }
            to = (u8*)(toWord + 1);
            from = (const u8*)fromWord + (4 - offset);
            size += 4 - offset;
        }
    }
    for (; size != 0; --size) *--to = *--from;
}
