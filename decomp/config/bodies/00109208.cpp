s32 vsnprintf(const char* buffer, u32 size, const char* format, va_list args)
{
    const char* out[2] = { buffer, size != 0 ? buffer + size - 1 : buffer };   // where the next one goes, and the end
    s32 length = _printf_char_common(format, out, args, (void*)&_snputc);
    if (size != 0) putCharToBuffer(0, out);
    return length;
}
