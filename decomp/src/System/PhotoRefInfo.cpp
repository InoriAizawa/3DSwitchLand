#include "System/PhotoRefInfo.hpp"

#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoJpegReaderMakerNote.hpp"
#include "System/PhotoRef.hpp"
#include "Types.hpp"

PhotoInfo* PhotoRef::getInfo()
{
    return getConstInfo();
}

u8* PhotoRef::getState()
{
    return getConstState();
}

PhotoInfo* PhotoRef::getConstInfo()
{
    s32 index = mIndex;
    PhotoInfoCacheHeader* header = mCache->mInfoCache.mHeader;
    return (PhotoInfo*)((u8*)header + header->mEntryOffset + index * 152);
}

u8* PhotoRef::getConstState()
{
    return &mCache->mStates.mTable->mStates[mIndex];
}
