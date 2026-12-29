void sead::Stream::writeU64(u64 value)
{
    mFormat->writeU64(mSrc, (u8)mEndian, value);
}
