s32 swprintf(const char16* buffer, s32 size, const char16* format, ...)
{
    WidePrintBuffer output;
    output.mPosition = buffer;
    output.mEnd = size != 0 ? buffer + size - 1 : buffer;
    va_list args;
    va_start(args, format);
    s32 length = vwprintfToBuffer(format, &output, args, (void*)&putWideLetter);
    va_end(args);
    if (size != 0) {
        ++output.mEnd;
        putWideLetter(0, &output);
    }
    return (u32)length < (u32)size ? length : -1;
}
