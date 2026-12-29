#pragma once

#include "System/PhotoTime.hpp"
#include "Types.hpp"

// The low three bits of mFlags: 0 empty, 1 listed, 2 new, 3 removed, 4 only the JPG is left, 5 an MPO has come to the JPG, 6 its size has changed; bit 3 is set in the console's own directories.
// 0x24 bytes, as far as is known
class PhotoFileListEntry
{
public:
    s32 makePath(const char16* outPath, s32 maxLength, s32 archiveType, bool isTwl); // 00374740
    s32 makePathForType(const char16* outPath, s32 maxLength, s32 archiveType, s32 fileType, bool isTwl); // 00374888

    PhotoTime mTakenTime; // 0
    char mExtension[4]; // 8
    char mFileName[8]; // C
    char mDirectoryName[8]; // 14
    u32 mFlags; // 1C
    u32 mFileSize; // 20
};

extern s32 cPhotoExtensionLengths[4];
