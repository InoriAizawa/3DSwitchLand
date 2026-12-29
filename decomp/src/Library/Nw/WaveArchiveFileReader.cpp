#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Nw/WaveArchiveFileBlock.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void* nw::snd::internal::WaveArchiveFileReader::setWaveAddress(s32 index, void* address)
{
    void** waveAddressTable = mWaveAddressTable;
    if (!waveAddressTable || (u32)*mInfoBlockBody <= (u32)index) return NULL;
    void* waveAddressTable2 = waveAddressTable[index];
    waveAddressTable[index] = address;
    return waveAddressTable2;
}

nw::snd::internal::WaveArchiveFileReader::WaveArchiveFileReader(void* waveArchiveFile, bool isIndividual)
{
    mFile = NULL;
    mInfoBlockBody = NULL;
    mWaveAddressTable = NULL;
    if (field<s32>(waveArchiveFile, 0x0) == 0x52415743) {
        s32 isVersionValid = field<s32>(waveArchiveFile, 0x8) == 0x1000000 ? 1 : 0;
        if (isVersionValid != 0) {
            mFile = waveArchiveFile;
            mInfoBlockBody = (s32*)((u8*)nw::snd::internal::getWaveArchiveInfoBlock(waveArchiveFile) + 0x8);
            if (isIndividual) mWaveAddressTable = (void**)((u8*)waveArchiveFile + nw::snd::internal::getWaveArchiveFileBlockOffset(mFile) + 0x4);
        }
    }
}
