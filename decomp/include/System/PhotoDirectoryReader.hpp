#pragma once

#include "Library/Nn/DirectoryBase.hpp"
#include "System/PhotoPath.hpp"
#include "Types.hpp"

class PhotoAllocator;
class PhotoDirectoryReader;
struct S_0030284C__0;
struct S_00302944;
struct S_00302A34;
namespace nn { namespace fs { class DirectoryEntry; } }

// Goes through the entries of a directory, 64 of them at a time.
// 0x24 bytes, as far as is known
class PhotoDirectoryReader
{
public:
    PhotoDirectoryReader(); // 003028D0
    PhotoDirectoryReader* open(PhotoAllocator* allocator, s32 archiveType, const char16* path, s32 maxReadNum); // 00219C1C
    PhotoDirectoryReader* close(); // 0021C774
    bool readNext(); // 0021C90C
    bool isDirectory(); // 0021C7FC
    bool isFile(); // 0021C8A8
    const char16* getEntryName(); // 0021C864
    void openDirectory(PhotoAllocator* allocator, s32 archiveType, const char16* path, s32 maxReadNum); // 0030284C

    PhotoAllocator* mAllocator; // 0
    bool mIsOpened; // 4
    u8 mArchiveType; // 5
    u8 unk6[0x2];
    S_0021C9C0 unk8; // 8
    nn::fs::DirectoryBase mDirectory; // C
    nn::fs::DirectoryEntry* mEntries; // 10
    s32 mEntryNum; // 14
    s32 mEntryIndex; // 18
    s32 mMaxReadNum; // 1C
    s32 mReadNum; // 20
};

// 0x4 bytes, as far as is known
struct S_00302944
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_00302A34
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0030284C__0
{
    s32* unk0; // 0
};

void func_00302840(s32* a0); // 00302840
namespace rp { s32 getPhotoFileType(const char16* extension); } // 00302944
namespace rp { bool isValidPhotoFileIndex(s32 index); } // 003029AC
namespace rp { bool isValidPhotoDirectoryIndex(s32 index); } // 003029C4
