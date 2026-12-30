#pragma once

#include "System/PhotoError.hpp"
#include "System/PhotoFileWriter.hpp"
#include "Types.hpp"

class PhotoAllocator;
class PhotoInfo;

// Writes the file of a photo and creates its directory.
// 0x24 bytes, as far as is known
class PhotoPictureWriter : public PhotoFileWriter
{
public:
    PhotoPictureWriter(PhotoAllocator* allocator, s32 archiveType, PhotoInfo* photoInfo, bool isTwl, void* data, u32 size); // 0021CCCC
    PhotoError writePicture(); // 0021CC48

    u8 mArchiveType; // 10
    u8 unk11[0x3];
    PhotoInfo* mPhotoInfo; // 14
    bool mIsTwl; // 18
    u8 unk19[0x3];
    void* mData; // 1C
    u32 mSize; // 20
};
