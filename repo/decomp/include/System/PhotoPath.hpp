#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class DcfNumber;
class PhotoFileList;
class PhotoFileListEntry;
class PhotoInfo;
struct S_0021C4E4;
struct S_0021C5EC;
struct S_0021C70C;
struct S_0021C9C0;

// 0x4 bytes, as far as is known
struct S_0021C4E4
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_0021C5EC
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0xc bytes, as far as is known
class PhotoFileList
{
public:
    s32 findNext(s32 state, s32 index); // 0021C6A0

    u8 unk0[0x4];
    PhotoFileListEntry* mEntries; // 4
    s32 mEntryNum; // 8
};

// 0x4 bytes, as far as is known
struct S_0021C70C
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_0021C9C0
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

namespace rp { s32 makePhotoPath(const char16* outPath, s32 maxLength, s32 archiveType, PhotoInfo* photoInfo, bool isTwl); } // 0021C394
namespace rp { s32 makePhotoDirectoryPath(const char16* outPath, s32 maxLength, s32 archiveType, DcfNumber* number, bool isTwl); } // 0021C448
namespace rp { void copyPhotoListNameUpper(const char* out, s32 maxLength, const char16* name); } // 0021C530
const char16* wcscpy(const char16* dst, const char16* src); // 0021C758
namespace rp { s32 makePhotoRootPath(const char16* outPath, s32 maxLength, s32 archiveType, bool isTwl); } // 0021C9C0
void func_0021CBC4(PhotoInfo* a0, s32 a1); // 0021CBC4

extern const char16* sPhotoDirectoryPaths[4];
extern s32 sPhotoListEnterFuncs[8];
extern s32 sPhotoListExitFuncs[8];
