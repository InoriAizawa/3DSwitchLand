#pragma once

#include "Raw.hpp"
#include "System/PhotoError.hpp"
#include "Types.hpp"

class PhotoDirectoryFlags;
class PhotoDirectoryNumberArray;
class PhotoFileNumberArray;
class PhotoInfo;
class PhotoTime;
struct S_00219070;
struct S_00219170;
struct S_00219170_;
struct S_00219C1C__0;
struct S_00219C1C__0_0;
struct S_00219C1C__0_0_0;
struct S_00219C1C__20;
struct S_00219DF0;
struct S_00219DF0_;
struct S_0021A0A0;

// 0x10 bytes, as far as is known
struct S_00219070
{
    u8 unk0[0x10];
};

// 0x10 bytes, as far as is known
struct S_00219170
{
    u16 unk0; // 0
    u16 unk2; // 2
    u16 unk4; // 4
    u16 unk6; // 6
    u16 unk8; // 8
    u16 unkA; // A
    u16 unkC; // C
    u16 unkE; // E
};

// 0x4 bytes, as far as is known
struct S_00219170_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00219DF0
{
    const char* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00219DF0_
{
    s32 unk0; // 0
};

// 0xf bytes, as far as is known
struct S_0021A0A0
{
    u8 unk0[0xc];
    u8 unkC; // C
    u8 unkD; // D
    u8 unkE; // E
};

// 0x8 bytes, as far as is known
struct S_00219C1C__0_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00219C1C__20
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
class PhotoFileNumberArray
{
public:
    void reallocate(s32 num); // 00219CC8
    void collectByTypes(s32 archiveType, const char16* path, s32 fileTypeBits); // 00300624
    void collectByType(s32 archiveType, const char16* path, s32 fileType, bool isTwl); // 00300B08
    void shrink(); // 0039B1BC

    u8 unk0[0x4];
    s32 mGrowNum; // 4
    s32 mCapacity; // 8
    s32 mMinCapacity; // C
    u32* mBegin; // 10
    u32* mEnd; // 14
};

// 0x18 bytes, as far as is known
class PhotoDirectoryNumberArray
{
public:
    void reallocate(s32 num); // 00219600
    void collect(s32 archiveType, const char16* path); // 00300C90
    void shrink(); // 0039B258

    u8 unk0[0x4];
    s32 mGrowNum; // 4
    s32 mCapacity; // 8
    s32 mMinCapacity; // C
    s32* mBegin; // 10
    s32* mEnd; // 14
};

// 0x4 bytes, as far as is known
struct S_00219C1C__0
{
    S_00219C1C__0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00219C1C__0_0
{
    S_00219C1C__0_0_0* unk0; // 0
};

namespace rp { s32 copyPhotoPathSdmc(const char16* outPath, s32 maxLength, const char16* path); } // 00219070
namespace rp { s32 getPhotoTwlRootLength(); } // 00219104
namespace rp { bool parsePhotoFileNumber(const char16* name, s32* outNumber); } // 00219170
namespace rp { void collectPhotoDirectories(PhotoDirectoryFlags* outFlags, s32 archiveType, bool isTwl); } // 00219288
namespace rp { s32 getPhotoSdmcRootLength(); } // 00219528
namespace rp { s32 getPhotoInternalRootLength(); } // 00219594
namespace rp { const char16* getPhotoPrivateDirectoryPath(s32 archiveType); } // 00219738
namespace rp { PhotoError deletePhotoDirectory(s32 archiveType, const char16* path); } // 00219854
namespace nn { namespace fs { s32 deleteDirectory(const char16* path); } } // 00219ADC
namespace rp { bool isExistPhotoDirectory(s32 archiveType, const char16* path); } // 00219B4C
const char16* wcscat(const char16* dst, const char16* src); // 00219BAC
s32 wcsncmp(const char16* a, const char16* b, u32 num); // 00219BD8
namespace rp { bool createPhotoTwl(void** outData, u32* outSize, void* data, u32 dataSize, PhotoTime* takenTime); } // 00219DF0
namespace rp { PhotoError deletePhoto(s32 archiveType, PhotoInfo* photoInfo, bool isDeleteEmptyDirectory); } // 0021A0DC
namespace rp { PhotoError deletePhoto(s32 archiveType, PhotoInfo* photoInfo, bool isTwl, bool isDeleteEmptyDirectory); } // 0021A0E8

extern const char16* sPhotoSdmcArchiveName16;
extern const char16* sPhotoInternalArchiveName;
extern bool sIsPhotoInternalRootPathMade;
extern bool sIsPhotoSdmcRootPathMade;
extern bool sIsPhotoTransferableIdKnown;
extern u32 sPhotoTransferableId;
extern const char16* sPhotoPrivateDirectoryInternal;
extern const char16* sPhotoPrivateDirectorySdmc;
extern char16 sPhotoInternalRootPath[11];
extern char16 sPhotoSdmcRootPath[11];
