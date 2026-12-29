#include "System/PhotoHeaderReader.hpp"

#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoError.hpp"
#include "Types.hpp"

PhotoHeaderReader::PhotoHeaderReader(PhotoAllocator* allocator, s32 archiveType, PhotoInfo* photoInfo, bool isTwl)
{
    mAllocator = allocator;
    mGivenBuffer = NULL;
    mMaxSize = 0x10400;
    mIsTruncateEnabled = true;
    mData = NULL;
    mSize = 0;
    field<s32>(this, 0x20) = 0;
    field<s32>(this, 0x24) = 0;
    mError = cPhotoError_NotDone;
    mResult = 0;
    mFileSizeLimit = sPhotoHeaderFileMaxSize;
    mArchiveType = archiveType;
    mPhotoInfo = photoInfo;
    mIsTwl = isTwl;
}
