#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u32 nw::snd::internal::SoundArchiveFileReader::getStringBlockSize()
{
    return field<s32>(field<u16>(this, 0x14) == 0x2000 ? (u8*)this + 0x14 : (u8*)(field<u16>(this, 0x20) == 0x2000 ? (u8*)this + 0x20 : field<u16>(this, 0x2C) == 0x2000 ? (u8*)this + 0x2C : NULL), 0x8);
}

u32 nw::snd::internal::SoundArchiveFileReader::getInfoBlockSize()
{
    return field<s32>(field<u16>(this, 0x14) == 0x2001 ? (u8*)this + 0x14 : (u8*)(field<u16>(this, 0x20) == 0x2001 ? (u8*)this + 0x20 : field<u16>(this, 0x2C) == 0x2001 ? (u8*)this + 0x2C : NULL), 0x8);
}
