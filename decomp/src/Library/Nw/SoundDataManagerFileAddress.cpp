#include "Library/Nw/SoundDataManagerFileAddress.hpp"

#include "Library/Nw/SoundFileTable.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void* nw::snd::SoundDataManager::setFileAddress(u32 fileId, void* address)
{
    nw::snd::SoundFileTable* fileTable = mFileTable;
    if (!fileTable) return NULL;
    s32 v = (s32)(fileId << 2) + 4;
    s32 v2 = field<s32>(fileTable, v);
    field<s32>(fileTable, v) = (s32)address;
    return (void*)v2;
}
