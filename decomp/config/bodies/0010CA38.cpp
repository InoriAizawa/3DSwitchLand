s32 vwprintfToBuffer(const char16* format, WidePrintBuffer* output, va_list args, void* putLetter)
{
    PrintfState printfState;
    printfState.mPutLetterArg = output;
    printfState.mIsWide = 1;
    printfState.mGetLetter = (void*)&readWideFormatLetter;
    printfState.mFormat = (void*)format;
    printfState.mPutLetter = putLetter;
    return __printf(&printfState, args);
}
