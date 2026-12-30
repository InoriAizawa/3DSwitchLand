s32 _printf_char_common(const char* format, void* output, va_list args, void* putLetter)
{
    PrintfState printfState;
    printfState.mPutLetterArg = output;
    printfState.mIsWide = 0;
    printfState.mGetLetter = (void*)&readFormatLetter;
    printfState.mFormat = (void*)format;
    printfState.mPutLetter = putLetter;
    return __printf(&printfState, args);
}
