#include "Library/Nw/SoundArchiveFileReaderInit.hpp"

#include "Library/Nw/SoundArchiveInfoBlockFileTable.hpp"
#include "Library/Nw/SoundArchiveLoader.hpp"
#include "Library/Sound/SoundArchiveAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::WaveArchiveFileReader::clearWaveAddressTable()
{
    for (s32 index = 0; (u32)*mInfoBlockBody > (u32)index; index++) {
        mWaveAddressTable[index] = NULL;
    }
}

void nw::snd::internal::SoundArchiveFileReader::initialize(void* file)
{
    if (field<s32>(file, 0x0) != 0x52415343) return;
    s32 isVersionSupported = field<s32>(file, 0x8) == 0x2000000 ? 1 : 0;
    if (isVersionSupported == 0) return;
    copy<4>(this, file);
    copy<4>((u8*)this + 0x10, (u8*)file + 0x10);
    copy<4>((u8*)this + 0x20, (u8*)file + 0x20);
    copy<2>((u8*)this + 0x30, (u8*)file + 0x30);
}

void nw::snd::internal::SoundArchiveFileReader::setInfoBlock(void* infoBlock)
{
    mInfoBlock = (nw::snd::internal::SoundArchiveInfoBlock*)((u8*)infoBlock + 0x8);
}

void nw::snd::internal::SoundArchiveFileReader::setStringBlock(void* stringBlock)
{
    mStringBlock = (S_0033F514_38*)((u8*)stringBlock + 0x8);
}

nw::snd::internal::SoundArchiveFileReader::SoundArchiveFileReader()
{
    mStringBlock = NULL;
    mInfoBlock = NULL;
    field<s32>(this, 0x40) = 0;
}
