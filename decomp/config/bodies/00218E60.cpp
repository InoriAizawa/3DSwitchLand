s32 rp::formatPhotoString(const char* outString, const char* format, ...)
{
    const char* out = outString;
    va_list args;
    va_start(args, format);
    s32 length = _printf_char_common(format, &out, args, (void*)&putCharToBuffer);
    va_end(args);
    putCharToBuffer(0, &out);
    return length;
}
