#pragma once

#include "System/PhotoError.hpp"
#include "System/PhotoTime.hpp"
#include "Types.hpp"

class PhotoFileProperty;
class PhotoInfo;

// What the header of a photo's file says; it is valid only for pictures as the console makes them.
// 0x20 bytes, as far as is known
class PhotoFileProperty
{
public:
    PhotoFileProperty(); // 003000E0
    bool readFile(s32 archiveType, PhotoInfo* photoInfo, bool isTwl); // 002FFFDC
    bool readMpo(void* data, u32 dataSize, s64 fileSize); // 002FFC1C
    bool readJpg(void* data, u32 dataSize, s64 fileSize); // 002FFDFC

    bool mIsValid; // 0
    u8 unk1[0x7];
    PhotoTime mTakenTime; // 8
    s64 mFileSize; // 10
    bool mHasThumbnail; // 18
    u8 unk19[0x7];
};

namespace rp { PhotoError deletePhotoWithTwl(s32 archiveType, PhotoInfo* photoInfo, bool isDeleteEmptyDirectory); } // 0030010C
namespace rp { PhotoError writePhotoMpo(s32 archiveType, PhotoInfo* photoInfo, void* data, u32 dataSize, void* jpegData, u32 jpegSize); } // 003002A0
