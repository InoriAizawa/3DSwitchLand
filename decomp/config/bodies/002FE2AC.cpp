void PhotoTime::setSeconds(s32 unused, s64 seconds)
{
    PhotoTime limit;
    PhotoTime::getMin(&limit);
    if (seconds < (s64)((u64)(u32)limit.mSecondsHigh << 32 | limit.mSecondsLow)) {
        PhotoTime::getMin(&limit);
        *this = limit;
        return;
    }
    PhotoTime::getMax(&limit);
    if (seconds > (s64)((u64)(u32)limit.mSecondsHigh << 32 | limit.mSecondsLow)) {
        PhotoTime::getMax(&limit);
        *this = limit;
        return;
    }
    mSecondsLow = (u32)seconds;
    mSecondsHigh = (s32)(seconds >> 32);
}
