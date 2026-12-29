void _printf_wide_string(PrintfState* state, const char16* text, u32 length)
{
    u32 size = 1;
    if (length != 1) {                                                   // one is a character of %lc, which may be 0
        if (state->mFlags & cPrintfFlag_Precision) length = state->mPrecision;
        for (size = 0; size < length && text[size] != 0;) ++size;
    }
    state->mWidth -= size;
    state->mLetterNum += size;
    _printf_pre_padding(state);
    for (const char16* end = text + size; text < end;) state->put(*text++);
    _printf_post_padding(state);
}
