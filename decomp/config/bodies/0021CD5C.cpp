PhotoPictureReader::PhotoPictureReader(PhotoAllocator* allocator, s32 archiveType, PhotoInfo* photoInfo, bool isTwl)
    : PhotoFileReader(allocator, sPhotoFileMaxSize, false)
{
    mFileSizeLimit = sPhotoFileMaxSize;
    mArchiveType = archiveType;
    mPhotoInfo = photoInfo;
    mIsTwl = isTwl;
}
