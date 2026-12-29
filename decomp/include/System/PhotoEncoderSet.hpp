#pragma once

#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/JpegSampling.hpp"
#include "System/PhotoDatabase.hpp"
#include "Types.hpp"

class PhotoEncoder;
class PhotoStateTable;
class PhotoStates;
class PhotoTime;
struct S_002FF6C0;
struct S_002FF6C0_;
struct S_002FF814;
struct S_002FF918_8;

// 0x4 bytes, as far as is known
struct S_002FF918_8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002FF6C0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002FF6C0_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class PhotoStates
{
public:
    PhotoStates(); // 002FF9AC
    bool init(PhotoStateTable* table, u32 size, s32 photoNum); // 002FF934
    static s32 calcSize(s32 photoNum); // 002FF928

    PhotoStateTable* mTable; // 0
    u32 mSize; // 4
};

// One byte for each photo of an archive, 0 after a photo has been removed.
// 0x8 bytes, as far as is known
class PhotoStateTable
{
public:
    u16 mPhotoNum; // 0
    u16 unk2; // 2
    u8 mStates[1]; // 4
    u8 unk5[0x3];
};

// 0x6 bytes, as far as is known
struct S_002FF814
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
    u8 unk4; // 4
    u8 unk5; // 5
};

// 0x7c bytes, as far as is known
class PhotoEncoder
{
public:
    virtual ~PhotoEncoder() {} // v00
    void setFirstUserData(void* data, u32 dataSize); // 002FF7E8
    void setParam(s32 index, s32 param); // 002FF7F4
    void setMakerNoteTime(PhotoTime* time); // 002FF8A8
    void setUniqueId(u32 uniqueId); // 002FF8B8

    JpegSampling mSampling; // 4
    u8 unk5[0x3];
    s32 mQuality; // 8
    bool mHasThumbnail; // C
    JpegSampling mThumbnailSampling; // D
    u8 unkE[0x2];
    s32 mThumbnailWidth; // 10
    s32 mThumbnailHeight; // 14
    bool mIsFitThumbnail; // 18
    u8 unk19[0x7];
    nn::fnd::DateTime mDateTime; // 20
    void* mFirstUserData; // 28
    u32 mFirstUserDataSize; // 2C
    const char* mSoftware; // 30
    u8 unk34[0x4];
    PhotoMakerNote mMakerNote; // 38
    bool mIsUniqueIdSet; // 78
    u8 unk79[0x3];
};

namespace rp { s32 calcPhotoShrinkShift(s32* width, s32* height, s32 maxWidth, s32 maxHeight); } // 002FF6C0
namespace rp { void formatPhotoUniqueId(const char* outString, s32 maxLength, u32 uniqueId); } // 002FF814
