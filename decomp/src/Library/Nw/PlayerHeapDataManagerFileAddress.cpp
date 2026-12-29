#include "Library/Nw/PlayerHeapDataManagerFileAddress.hpp"

#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Types.hpp"

void* nw::snd::internal::PlayerHeapDataManager::getFileAddress(u32 fileId)
{
    return getFileAddressFromTable(fileId);
}
