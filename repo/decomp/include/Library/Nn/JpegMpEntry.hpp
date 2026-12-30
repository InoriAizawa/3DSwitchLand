#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_00218F78;
namespace nn { namespace jpeg { class MpEntry; } }
namespace nn { namespace jpeg { class MpIndex; } }
namespace nn { namespace jpeg { class MpfSegmentPlace; } }

// 0x8 bytes, as far as is known
struct S_00218F78
{
    u8 unk0; // 0
    s8 unk1; // 1
    s8 unk2; // 2
    s8 unk3; // 3
    s8 unk4; // 4
    s8 unk5; // 5
    s8 unk6; // 6
    s8 unk7; // 7
};

// The index of a file with several pictures (MPO), which its first picture has.
// 0x30 bytes, as far as is known
class nn::jpeg::MpIndex
{
public:
    u8* mFile; // 0
    u32 mFileSize; // 4
    u32 mMpEntriesSize; // 8
    u32 mImageUidsSize; // C
    s32 mMpEntriesOffset; // 10
    s32 mImageUidsOffset; // 14
    s32 mIfdOffset; // 18
    s32 mTiffHeaderOffset; // 1C
    bool mIsLittleEndian; // 20
    bool mHasVersion; // 21
    bool mHasImageNum; // 22
    bool mHasTotalFrameNum; // 23
    char mVersion[4]; // 24
    s32 mImageNum; // 28
    s32 mTotalFrameNum; // 2C
};

// Where a file's MPF segment lies, and how much follows it.
// 0x10 bytes, as far as is known
class nn::jpeg::MpfSegmentPlace
{
public:
    u8* mFile; // 0
    s32 mOffset; // 4
    u8* mEnd; // 8
    u32 mRestSize; // C
};

// One picture of a file with several (MPO): what it is, where it lies and how large it is.
// 0x14 bytes, as far as is known
class nn::jpeg::MpEntry
{
public:
    u32 mAttribute; // 0
    u32 mSize; // 4
    s32 mOffset; // 8
    u16 mDependentImage1; // C
    u16 mDependentImage2; // E
    u8* mFile; // 10
};

namespace nn { namespace jpeg { bool readMpEntry(nn::jpeg::MpEntry* outEntry, nn::jpeg::MpIndex* mpIndex, s32 index); } } // 00218CA0
namespace rp { s32 formatPhotoString(const char* outString, const char* format, ...); } // 00218E60
namespace rp { void copyPhotoNameUpper(const char* outName, s32 maxLength, const char16* name); } // 00218EB0
namespace rp { void copyPhotoNameUpper(const char* outName, s32 maxLength, const char* name); } // 00218F78
