s32 replaceMessageTags(MessageTagReplacer* replacer, const char16* buffer, s32 bufferSize, const char16* message, ...)
{
    char16 replacedText[0x20C];
    va_list args;
    va_start(args, message);
    s32 replacedLength = replacer->replaceArgs(replacedText, message, *(s32**)&args);
    va_end(args);
    if (replacedLength >= bufferSize) replacedText[bufferSize - 1] = 0;
    memcpy((void*)buffer, replacedText, (replacedLength << 1) + 2);
    return replacedLength;
}
