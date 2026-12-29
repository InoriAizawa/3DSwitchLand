void sead::BinaryStreamFormat::writeU64(sead::StreamSrc* src, s32 endian, u64 value)
{
    u64 converted = ((u64 (*)(u64))cEndianConvertU64[(endian ^ sHostEndian)])(value);
    vcall<void>(src, 0x4, (s32)&converted, 8);
}
