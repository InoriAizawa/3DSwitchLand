void _printf_wstr(PrintfState* state, const char16* text, s32 length)
{
    // The first time only counts how many characters fit, and how many bytes they are.
    char bytes[8];
    MbState shift = { 0, 0 };
    s32 size = 0;
    s32 used = 0;
    bool hasPrecision = (state->mFlags & cPrintfFlag_Precision) != 0;
    for (; (!hasPrecision || size < state->mPrecision) && (used < length || text[used] != 0); ++used) {
        u32 written = wcrtomb(bytes, text[used], &shift);
        if (written == -1) continue;
        if (hasPrecision && size + written > state->mPrecision) break;
        size += written;
    }
    state->mWidth -= size;
    _printf_pre_padding(state);
    shift.mState = shift.mState2 = 0;
    for (s32 i = 0; i < used; ++i) {
        u32 written = wcrtomb(bytes, text[i], &shift);
        if (written == -1) continue;
        for (u32 j = 0; j < written; ++j) state->put(bytes[j]);
    }
    state->mLetterNum += size;
    _printf_post_padding(state);
}
