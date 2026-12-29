s32 nw::ut::RomFileStream::read(void* buffer, u32 size)
{
    vcall<void>(mFile, 0xC, (s64)mFilePosition.mPosition, 0);
    s32 readSize = vcall<s32>(mFile, 0x2C, (s32)buffer, size);
    if (readSize > 0) mFilePosition.skip(readSize);
    return readSize;
}
