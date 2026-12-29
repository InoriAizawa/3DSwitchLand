#include "Library/Nw/SoundArchiveInfoBlockFileTable.hpp"

#include "Types.hpp"

s32* nw::snd::internal::SoundArchiveInfoBlock::getFileTable()
{
    return (s32*)((u8*)this + mFileTableOffset);
}
