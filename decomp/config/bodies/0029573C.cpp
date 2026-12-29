s32 nn::nstd::TSNPrintf(const char* buffer, s32 size, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    s32 length = nn::nstd::TVSNPrintf(buffer, size, format, *(void**)&args);
    va_end(args);
    return length;
}
