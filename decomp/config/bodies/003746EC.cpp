s64 PhotoArchiveTwl::getFreeSize()
{
    s64 freeSize = 0;
    if (isMounted()) {
        s64 totalSize = 0;
        if ((nn::fs::getTwlPhotoSize(&totalSize, &freeSize) & (s32)0x80000000) < 0) freeSize = 0;
    }
    return freeSize;
}
