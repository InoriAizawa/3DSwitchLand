PhotoPictureWriter::PhotoPictureWriter(PhotoAllocator* allocator, s32 archiveType, PhotoInfo* photoInfo, bool isTwl, void* data, u32 size)
    : PhotoFileWriter(allocator)
{
    mArchiveType = archiveType;
    mPhotoInfo = photoInfo;
    mIsTwl = isTwl;
    mData = data;
    mSize = size;
}
