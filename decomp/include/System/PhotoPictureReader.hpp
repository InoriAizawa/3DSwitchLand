#pragma once

#include "System/PhotoError.hpp"
#include "System/PhotoFileReader.hpp"
#include "Types.hpp"

class PhotoAllocator;
class PhotoInfo;

// Reads the file of a photo.
// 0x40 bytes, as far as is known
class PhotoPictureReader : public PhotoFileReader
{
public:
    PhotoPictureReader(PhotoAllocator* allocator, s32 archiveType, PhotoInfo* photoInfo, bool isTwl); // 0021CD5C
    PhotoError readPicture(); // 0021CD18
    static void setMaxFileSize(u32 size); // 002FE548

    u32 mFileSizeLimit; // 30
    u8 mArchiveType; // 34
    u8 unk35[0x3];
    PhotoInfo* mPhotoInfo; // 38
    bool mIsTwl; // 3C
    u8 unk3D[0x3];
};
