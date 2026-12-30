#include "Library/Nw/WaveArchiveFileBlock.hpp"

#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void* nw::snd::internal::getWaveArchiveFileBlock(void* waveArchiveFile)
{
    return (u8*)waveArchiveFile + field<s32>(field<u16>(waveArchiveFile, 0x14) == 0x6801 ? (u8*)waveArchiveFile + 0x14 : (u8*)(field<u16>(waveArchiveFile, 0x20) == 0x6801 ? (u8*)waveArchiveFile + 0x20 : NULL), 0x4);
}

void* nw::snd::internal::getWaveArchiveInfoBlock(void* waveArchiveFile)
{
    return (u8*)waveArchiveFile + field<s32>(field<u16>(waveArchiveFile, 0x14) == 0x6800 ? (u8*)waveArchiveFile + 0x14 : (u8*)(field<u16>(waveArchiveFile, 0x20) == 0x6800 ? (u8*)waveArchiveFile + 0x20 : NULL), 0x4);
}

s32 nw::snd::internal::getWaveArchiveInfoBlockOffset(void* waveArchiveFile)
{
    return field<s32>(field<u16>(waveArchiveFile, 0x14) == 0x6800 ? (u8*)waveArchiveFile + 0x14 : (u8*)(field<u16>(waveArchiveFile, 0x20) == 0x6800 ? (u8*)waveArchiveFile + 0x20 : NULL), 0x4);
}

s32 nw::snd::internal::SoundArchiveFileReader::getFileBlockOffset()
{
    return field<s32>(field<u16>(this, 0x14) == 0x2002 ? (u8*)this + 0x14 : (u8*)(field<u16>(this, 0x20) == 0x2002 ? (u8*)this + 0x20 : field<u16>(this, 0x2C) == 0x2002 ? (u8*)this + 0x2C : NULL), 0x4);
}

s32 nw::snd::internal::SoundArchiveFileReader::getInfoBlockOffset()
{
    return field<s32>(field<u16>(this, 0x14) == 0x2001 ? (u8*)this + 0x14 : (u8*)(field<u16>(this, 0x20) == 0x2001 ? (u8*)this + 0x20 : field<u16>(this, 0x2C) == 0x2001 ? (u8*)this + 0x2C : NULL), 0x4);
}

s32 nw::snd::internal::SoundArchiveFileReader::getStringBlockOffset()
{
    return field<s32>(field<u16>(this, 0x14) == 0x2000 ? (u8*)this + 0x14 : (u8*)(field<u16>(this, 0x20) == 0x2000 ? (u8*)this + 0x20 : field<u16>(this, 0x2C) == 0x2000 ? (u8*)this + 0x2C : NULL), 0x4);
}
