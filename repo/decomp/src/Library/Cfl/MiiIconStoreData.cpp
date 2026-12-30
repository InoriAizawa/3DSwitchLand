#include "Library/Cfl/MiiIconStoreData.hpp"

#include "Library/Cfl/MiiIconDrawerDefault.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

MiiIconStoreData::MiiIconStoreData(cfl::StoreData* storeData, MiiTexture* texture, s32 expression)
{
    mIsLoaded = false;
    memcpy(&mStoreData, storeData, 0x60);
    mIsLoaded = true;
}

bool MiiIconStoreData::isLoadable()
{
    return true;
}
