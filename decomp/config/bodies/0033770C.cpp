s64 nn::fs::FileInputStream::getSize()
{
    s64 size;
    s32 result = mFile.tryGetSize(&size);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    return size;
}
