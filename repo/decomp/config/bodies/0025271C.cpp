s32 sead::WBufferedSafeString::formatV(const char16* format, va_list args)
{
    const char16* stringTop = mStringTop;
    s32 bufferSize = mBufferSize;
    s32 length = vswprintf(stringTop, bufferSize, format, args);
    if (length < 0 || length >= bufferSize) {
        length = bufferSize - 1;
        ((char16*)stringTop)[bufferSize - 1] = 0;
    }
    return length;
}
