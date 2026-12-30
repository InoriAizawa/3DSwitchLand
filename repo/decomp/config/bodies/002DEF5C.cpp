void sead::TextStreamFormat::writeU64(sead::StreamSrc* src, s32 endian, u64 value)
{
    sead::FixedSafeString<32> text;
    text.format("%llu", value);
    s32 length = text.calcLength();
    const char* writtenText = text.cstr();
    vcall<void>(src, 0x4, (s32)writtenText, length);
    const char* delimiter = mDelimiter.cstr();
    vcall<void>(src, 0x4, (s32)delimiter, 1);
}
