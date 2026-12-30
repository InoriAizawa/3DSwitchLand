bool nw::snd::internal::driver::StreamSoundFileLoader::loadFileHeader(void* buffer, u32 size)
{
    u8 headerBuffer[64 + 0x1F];
    nw::snd::internal::StreamFileHeader* header = (nw::snd::internal::StreamFileHeader*)(((s32)headerBuffer + 0x1F) & ~0x1F);
    S_C_003D8F88_1C* stream = mStream;
    vcall<void>(stream, 0x40, 0, 0);
    S_C_003D8F88_1C* stream2 = mStream;
    if (vcall<s32>(stream2, 0x24, (s32)header, 64) == 64) {
        nw::snd::internal::StreamSoundFileReader streamSoundFileReader;
        if (streamSoundFileReader.isValidFile(header)) {
            s32 infoBlockOffset_ = header->getInfoBlockOffset();
            s32 headerSize = infoBlockOffset_ + header->getInfoBlockSize();
            if ((u32)headerSize <= size) {
                S_C_003D8F88_1C* stream3 = mStream;
                vcall<void>(stream3, 0x40, 0, 0);
                S_C_003D8F88_1C* stream4 = mStream;
                if (vcall<s32>(stream4, 0x24, (s32)buffer, headerSize) == headerSize) {
                    mReader.initialize((nw::snd::internal::StreamFileHeader*)buffer);
                    return true;
                }
            }
        }
    }
    return false;
}
