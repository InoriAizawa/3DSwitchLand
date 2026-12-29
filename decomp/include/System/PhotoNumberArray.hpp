#pragma once

#include "Raw.hpp"
#include "System/PhotoError.hpp"
#include "Types.hpp"

class DcfNumber;
class PhotoArchiveTwl;
class PhotoFileAttributes;
class PhotoInfo;

// 0x4 bytes, as far as is known
class PhotoFileAttributes
{
public:
    bool mIsDirectory; // 0
    bool mIsHidden; // 1
    bool mIsArchive; // 2
    bool mIsReadOnly; // 3
};

// Where a photo lies on the SD card, the way cameras name it: directories 100 to 999 and files 1 to 9999, both counted from 0 here.
// 0x4 bytes, as far as is known
class DcfNumber
{
public:
    bool isValidFileIndex(); // 002121D0
    bool isValidDirectoryIndex(); // 002121EC
    bool setFileIndex(s32 index); // 0021C42C
    bool setDirectoryIndex(s32 index); // 0021C4C0
    void clear(); // 0021C4D4
    bool isEqual(DcfNumber* number); // 0021D0F0
    void next(); // 003029D4
    void nextDirectory(); // 00302A10
    bool isNotEqual(DcfNumber* number); // 00374CB4

    u16 mDirectoryIndex; // 0
    u16 mFileIndex; // 2
};

namespace rp { PhotoError writePhotoJpg(s32 archiveType, PhotoInfo* photoInfo, void* data, u32 dataSize); } // 00300B2C
namespace rp { s64 getPhotoFreeSize(s32 archiveType, bool isTwl); } // 00301044
namespace rp { void formatPhotoFileName(const char16* outName, s32 maxLength, DcfNumber* number); } // 00301130
namespace rp { bool findPhotoFileAttributes(PhotoFileAttributes* outAttributes, s32 archiveType, const char16* path, bool isDirectory); } // 0030115C
namespace rp { bool isFreePhotoNumber(s32 archiveType, DcfNumber* number, bool isTwl); } // 00301378
namespace rp { bool createPhotoTwlNow(void** outData, u32* outSize, void* data, u32 dataSize); } // 003014FC
namespace rp { void formatPhotoDirectoryName(const char16* outName, s32 maxLength, DcfNumber* number, bool isTwl); } // 00301540
namespace rp { s32 makePhotoDirectoryPath(const char16* outPath, s32 maxLength, s32 archiveType, PhotoInfo* photoInfo, bool isTwl); } // 0030157C
namespace rp { s32 calcPhotoNumLeft(s32 archiveType, u32 photoSize, bool isTwl); } // 003015C4
namespace rp { s32 parsePhotoFileName(const char* name); } // 003015FC
namespace rp { s32 parsePhotoFileName(const char16* name); } // 00301694
namespace rp { bool isFreePhotoFile(s32 archiveType, DcfNumber* number, bool isTwl); } // 0030172C
namespace rp { bool isExistPhotoRootDirectory(s32 archiveType); } // 003018B4
namespace rp { const char16* getPhotoIndexDirectoryPath(s32 archiveType); } // 00301978
namespace rp { void copyPhotoParentPath(const char16* outPath, s32 maxLength, const char16* path); } // 00301C10

extern const char16* sPhotoTwlArchiveName16;
extern bool sIsPhotoTwlRootPathMade;
extern const char16* sPhotoDirectorySuffix;
extern const char16* sPhotoDirectorySuffixTwl;
extern const char16* sPhotoFileNamePrefix;
extern PhotoArchiveTwl* sPhotoArchiveTwl;
extern char16 sPhotoTwlRootPath[11];
