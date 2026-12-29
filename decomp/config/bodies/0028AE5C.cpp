s32 sead::BufferedSafeString::formatV(const char* format, va_list args)
{
    const char* stringTop = mStringTop;
    s32 bufferSize = mBufferSize;
    s32 length = vsnprintf(stringTop, bufferSize, format, args);
    if (length < 0 || length >= bufferSize) {
        length = bufferSize - 1;
        ((char*)stringTop)[bufferSize - 1] = 0;
    }
    return length;
}
