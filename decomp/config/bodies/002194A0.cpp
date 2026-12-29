bool PhotoTime::isOutOfRange()
{
    s64 seconds = (s64)((u64)(u32)mSecondsHigh << 32 | mSecondsLow);
    PhotoTime min;
    PhotoTime::getMin(&min);
    if (seconds < (s64)((u64)(u32)min.mSecondsHigh << 32 | min.mSecondsLow)) return true;
    PhotoTime max;
    PhotoTime::getMax(&max);
    seconds = (s64)((u64)(u32)mSecondsHigh << 32 | mSecondsLow);
    return seconds > (s64)((u64)(u32)max.mSecondsHigh << 32 | max.mSecondsLow);
}
