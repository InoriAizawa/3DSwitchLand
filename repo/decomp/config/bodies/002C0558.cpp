void* nw::snd::internal::SoundArchiveLoader::loadWaveArchiveTable(u32 waveArchiveId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadBlockSize)
{
    u8 headerBuffer[0x2C + 0x1F];
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    s32 waveArchiveReader[3];
    void* header = (void*)(((s32)headerBuffer + 0x1F) & ~0x1F);
    s32 fileId = mSoundArchive->getItemFileId(waveArchiveId);
    void* fileAddressFromTable = getFileAddressFromTable(fileId);
    if (!fileAddressFromTable) {
        waveArchiveInfo.mFileId = -1;
        waveArchiveInfo.mIsLoadIndividual = false;
        if (mSoundArchive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo)) {
            s32 waveCount = waveArchiveInfo.mWaveCount;
            if (waveCount != 0 && readFile(fileId, header, 0x2C, 0, loadBlockSize) == 0x2C) {
                s32 tableOffset = nw::snd::internal::getWaveArchiveFileBlockOffset(header);
                if ((u32)nw::snd::internal::getWaveArchiveInfoBlockOffset(header) <= (u32)tableOffset) {
                    s32 bufferSize = tableOffset + (waveCount << 2) + 4;
                    void* buffer = (void*)vcall<s32>(allocator, 0x8, bufferSize);
                    void* deviceMemory = nn::os::getDeviceMemoryAddress();
                    s32 deviceMemoryEnd = (s32)((u8*)deviceMemory + nn::os::getDeviceMemorySize());
                    if (deviceMemory <= buffer && (u32)(s32)((u8*)buffer + bufferSize) <= (u32)deviceMemoryEnd && readFile(fileId, buffer, tableOffset, 0, loadBlockSize) == tableOffset) {
                        new (waveArchiveReader) nw::snd::internal::WaveArchiveFileReader(buffer, true);
                        field<u8>(buffer, tableOffset) = sWaveAddressTableSignature[0];
                        field<u8>(buffer, tableOffset + 0x1) = sWaveAddressTableSignature[1];
                        field<u8>(buffer, tableOffset + 0x2) = sWaveAddressTableSignature[2];
                        field<u8>(buffer, tableOffset + 0x3) = sWaveAddressTableSignature[3];
                        ((nw::snd::internal::WaveArchiveFileReader*)waveArchiveReader)->clearWaveAddressTable();
                        setFileAddress(fileId, buffer);
                        return buffer;
                    }
                }
            }
        }
        fileAddressFromTable = NULL;
    }
    return fileAddressFromTable;
}
