#include "System/PhotoPictureReaderParts.hpp"

#include "System/PhotoAllocator.hpp"
#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoFileReader.hpp"
#include "System/PhotoPictureReader.hpp"
#include "Types.hpp"

PhotoPictureReader::PhotoPictureReader(PhotoAllocator* allocator, s32 archiveType, PhotoInfo* photoInfo, bool isTwl)
    : PhotoFileReader(allocator, sPhotoFileMaxSize, false)
{
    mFileSizeLimit = sPhotoFileMaxSize;
    mArchiveType = archiveType;
    mPhotoInfo = photoInfo;
    mIsTwl = isTwl;
}
