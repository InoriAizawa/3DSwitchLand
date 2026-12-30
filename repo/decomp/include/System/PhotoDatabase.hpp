#pragma once

#include "System/PhotoTime.hpp"
#include "Types.hpp"

class DcfNumber;
class PhotoAllocator;
class PhotoCrc16;
class PhotoIndexEntry;
class PhotoKey;
class PhotoKeyArray;
class PhotoMakerNote;
struct S_0021D154_2C;
struct S_0021D154_40;
struct S_0021D2B8_0;
struct S_0021D2B8_4;
struct S_0021D2B8_4_2C;
struct S_0021D5DC;
struct S_0021D978;
struct S_0021D984_34;
struct S_0021D984_7C;
namespace al { class LiveActor; }
namespace nn { namespace fnd { class DateTime; } }

// 0x4 bytes, as far as is known
struct S_0021D5DC
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0x30 bytes, as far as is known
struct S_0021D2B8_4
{
    u8 unk0[0x2c];
    S_0021D2B8_4_2C* unk2C; // 2C
};

// 0x8 bytes, as far as is known
struct S_0021D978
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0021D984_7C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0021D984_34
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// A growing array of keys, sorted by day.
// 0x18 bytes, as far as is known
class PhotoKeyArray
{
public:
    void shrink(); // 0021DB00
    void reallocate(s32 num); // 0021DB9C

    u8 unk0[0x4];
    s32 mGrowNum; // 4
    s32 mCapacity; // 8
    s32 mMinCapacity; // C
    PhotoKey* mBegin; // 10
    PhotoKey* mEnd; // 14
};

// The checksum in the header of both caches (CRC-16 with the polynomial A001).
// 0x8 bytes, as far as is known
class PhotoCrc16
{
public:
    PhotoCrc16(void* data, u32 size); // 0021DCF0
    ~PhotoCrc16(); // 0021DCE4

    s32 unk0; // 0
    bool mIsValid; // 4
    u8 unk5[0x1];
    u16 mValue; // 6
};

// 0x10 bytes, as far as is known
struct S_0021D2B8_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
class PhotoIndexEntry
{
public:
    void setNumber(DcfNumber* number); // 0021BD8C
    s32 getNumber(); // 0021D11C
    void clear(); // 0021D290

    PhotoTime mTakenTime; // 0
    s32 unk8; // 8
    u32 mUsedAndNumber; // C
};

// The maker note "3DS1" that the console puts into the Exif data of its photos.
// 0x40 bytes, as far as is known
class PhotoMakerNote
{
public:
    void setCategory(s32 category); // 0021B210
    s32 getCategory(); // 0021B228
    void init(); // 0021DDF0

    u32 mMagic; // 0
    s32 mType; // 4
    PhotoTime mTime; // 8
    u32 mUniqueId; // 10
    u16 mFlags; // 14
    u16 mParamMask; // 16
    s32 mParams[4]; // 18
    u8 unk28[0x8];
    u32 mCategory; // 30
    u8 unk34[0xc];
};

// 0x18 bytes, as far as is known
struct S_0021D2B8_4_2C
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x14 bytes, as far as is known
struct S_0021D154_2C
{
    u8 unk0[0x10];
    u16 unk10; // 10
    u16 unk12; // 12
};

// 0x10 bytes, as far as is known
struct S_0021D154_40
{
    u8 unk0[0xc];
    u16 unkC; // C
    u16 unkE; // E
};

namespace rp { PhotoAllocator* getPhotoFileAllocator(); } // 0021CDDC
namespace rp { s64 getPhotoFileSize(s32 archiveType, const char16* path, bool* outIsSuccess); } // 0021CDE8
namespace rp { s32 makePhotoPathByNumber(const char16* outPath, s32 maxLength, s32 archiveType, s32 fileType, DcfNumber* number, bool isTwl); } // 0021CEF0
namespace rp { void clearPhotoState(u8* state); } // 0021D318
namespace rp { bool isPhotoInfoCacheReadOnly(s32 archiveType); } // 0021D384
namespace rp { s32 calcPhotoDay(nn::fnd::DateTime* date); } // 0021D588
namespace rp { const char16* getPhotoIndexCachePath(s32 archiveType); } // 0021D798
namespace rp { const char16* getPhotoInfoCachePath(s32 archiveType); } // 0021D84C
namespace rp { PhotoAllocator* getPhotoAllocator(); } // 0021DFB0
namespace rp { s32 deletePhotoFile(s32 archiveType, const char16* path); } // 0021DFBC
namespace rp { s32 handlePhotoResult(s32 result); } // 0021E074
namespace rp { bool isCurrentCourseCleared(); } // 0021E0F8
namespace rp { void appearCountUpCoinAbove(al::LiveActor* actor, f32 height); } // 0021E118

extern PhotoAllocator* sPhotoFileAllocator;
extern const char16* sPhotoExtensions[4];
