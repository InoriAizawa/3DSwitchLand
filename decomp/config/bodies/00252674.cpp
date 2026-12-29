s32 sead::appendWithFormat(sead::WBufferedSafeString* string, const char16* format, ...)
{
    const char16* stringTop = string->mStringTop;
    s32 length = string->calcLength();
    const char16* writeTop = &stringTop[length];
    s32 remainSize = string->mBufferSize - length;
    va_list args;
    va_start(args, format);
    s32 writtenLength = vswprintf(writeTop, remainSize, format, args);
    va_end(args);
    if (writtenLength < 0 || writtenLength >= remainSize) {
        writtenLength = remainSize - 1;
        ((char16*)writeTop)[remainSize - 1] = 0;
    }
    return writtenLength + length;
}
