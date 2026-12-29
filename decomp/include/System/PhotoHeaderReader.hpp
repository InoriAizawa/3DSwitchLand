#pragma once

#include "System/C_003DAE14.hpp"
#include "System/PhotoError.hpp"
#include "Types.hpp"

class PhotoAllocator;
class PhotoInfo;

// Reads only the beginning of a photo's file, where its header is.
// 0x40 bytes, as far as is known
class PhotoHeaderReader : public C_003DAE14
{
public:
    PhotoHeaderReader(PhotoAllocator* allocator, s32 archiveType, PhotoInfo* photoInfo, bool isTwl); // 002FFAD8
    static void setMaxFileSize(u32 size); // 002FFB58
    PhotoError readHeader(); // 002FFA6C

    PhotoAllocator* mAllocator; // 4
    void* mGivenBuffer; // 8
    u32 mMaxSize; // C
    bool mIsTruncateEnabled; // 10
    u8 unk11[0x3];
    void* mData; // 14
    u32 mSize; // 18
    u8 unk1C[0x4];
    s64 mFileSize; // 20
    PhotoError mError; // 28
    u8 unk29[0x3];
    s32 mResult; // 2C
    u32 mFileSizeLimit; // 30
    u8 mArchiveType; // 34
    u8 unk35[0x3];
    PhotoInfo* mPhotoInfo; // 38
    bool mIsTwl; // 3C
    u8 unk3D[0x3];
};

extern u32 sPhotoHeaderFileMaxSize;
