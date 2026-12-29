s32 _mbrtowc(u16* out, s32 character, MbState* state)
{
    const u8* table = *__rt_ctype_table();
    if (table[0x101] == 1) {                                             // a character set with more than one byte for some
        const s32* entry = (const s32*)(table + 0x103);                  // how far its function is from the entry itself
        return ((s32 (*)(u16*, s32, MbState*))((s32)entry + *entry))(out, character, state);
    }
    if (table[character] == 0) return -1;
    *out = character;
    return 1;
}
