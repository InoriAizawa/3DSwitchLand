s64 PhotoArchiveSdmc::getFreeSize()
{
    s64 freeSize = 0;
    if (isMounted()) {
        s64 totalSize = 0;
        if ((nn::fs::GetSdmcSize(&totalSize, &freeSize) & (s32)0x80000000) < 0) freeSize = 0;
    }
    return freeSize;
}
