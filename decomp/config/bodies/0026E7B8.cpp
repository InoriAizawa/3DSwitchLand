s32 snprintf(const char* buffer, u32 size, const char* format, ...)
{
    const char* out[2] = { buffer, size != 0 ? buffer + size - 1 : buffer };   // where the next one goes, and the end
    va_list args;
    va_start(args, format);
    s32 length = _printf_char_common(format, out, args, (void*)&_snputc);
    va_end(args);
    if (size != 0) putCharToBuffer(0, out);
    return length;
}
