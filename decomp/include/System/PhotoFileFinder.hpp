#pragma once

#include "System/PhotoDirectoryName.hpp"
#include "System/PhotoFindResult.hpp"
#include "Types.hpp"

class PhotoAllocator;
class PhotoDirectoryReader;
class PhotoFileFinder;
struct S_002FC034__0;
struct S_002FC0D4_0_0;
struct S_002FC0D4_0_0_0;
struct S_002FC3FC_0_0;
struct S_002FC3FC_0_0_0;

// 0x8 bytes, as far as is known
struct S_002FC0D4_0_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002FC3FC_0_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// Goes through the photo directories of an archive and the photos in them, one step at a time.
// 0x60 bytes, as far as is known
class PhotoFileFinder
{
public:
    PhotoFileFinder(); // 002FC3CC
    ~PhotoFileFinder(); // 002FC3FC
    void open(PhotoAllocator* allocator, s32 archiveType); // 002FC034
    PhotoFindResult findNextFile(); // 002FC0D4
    PhotoFindResult findNextDirectory(); // 002FC24C
    bool isOwnDirectory(s32* outNumber); // 00374098

    PhotoAllocator* mAllocator; // 0
    u8 mArchiveType; // 4
    u8 unk5[0x3];
    PhotoDirectoryReader* mRootReader; // 8
    PhotoDirectoryReader* mDirectoryReader; // C
    PhotoInfo mPhotoInfo; // 10
};

// 0x4 bytes, as far as is known
struct S_002FC034__0
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002FC0D4_0_0
{
    S_002FC0D4_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002FC3FC_0_0
{
    S_002FC3FC_0_0_0* unk0; // 0
};
