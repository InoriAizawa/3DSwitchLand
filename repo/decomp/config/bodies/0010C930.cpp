void _printf_mbs_to_wide(PrintfState* state, const char* text, s32 length)
{
    // The first time only counts how many bytes are needed, and how many characters they are.
    char16 character;
    MbState shift = { 0, 0 };
    s32 size = 0;
    s32 used = 0;
    bool hasPrecision = (state->mFlags & cPrintfFlag_Precision) != 0;
    for (; (!hasPrecision || size < state->mPrecision) && (used < length || text[used] != '\0'); ++used) {
        if (_mbrtowc((u16*)&character, text[used], &shift) == 1) ++size;
    }
    state->mWidth -= size;
    _printf_pre_padding(state);
    shift.mState = shift.mState2 = 0;
    for (s32 i = 0; i < used; ++i) {
        if (_mbrtowc((u16*)&character, text[i], &shift) != 1) continue;
        state->put(character);
        ++state->mLetterNum;
    }
    _printf_post_padding(state);
}
