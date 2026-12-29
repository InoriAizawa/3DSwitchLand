#pragma once

#include "Library/Nn/FsPathType.hpp"
#include "Types.hpp"

struct S_001ED2BC;
struct S_001ED2BC_;
struct S_001ED320;
struct S_001ED320_;
struct S_001ED320__0;
struct S_001ED390;
struct S_001ED3B0_;
namespace nn { namespace fs { class ContentInfo; } }
namespace nn { namespace fs { class Path; } }

// 0x10 bytes, as far as is known
class nn::fs::ContentInfo
{
public:
    u32 mProgramIdLow; // 0
    u32 mProgramIdHigh; // 4
    u8 mMediaType; // 8
    u8 unk9[0x3];
    s32 mContentIndex; // C
};

// 0x4 bytes, as far as is known
struct S_001ED2BC_
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001ED320_
{
    S_001ED320__0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001ED320__0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001ED390
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001ED3B0_
{
    s32 unk0; // 0
};

// A path inside an archive, as the system wants it: its kind, its bytes and how many there are.
// 0xc bytes, as far as is known
class nn::fs::Path
{
public:
    void clear(); // 001ED5B4

    FsPathType mType; // 0
    void* mData; // 4
    s32 mSize; // 8
};

// 0x4 bytes, as far as is known
struct S_001ED320
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001ED2BC
{
    s32 unk0; // 0
};

namespace nn { namespace fs { s32 readFile(s32* outSize, void* file, s32 positionLow, s32 positionHigh, void* buffer, s32 size); } } // 001ED2BC
namespace nn { namespace fs { s32 writeFile(s32* outSize, void* file, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed); } } // 001ED320
namespace nn { namespace fs { s32 openContentArchive(void** outArchive, nn::fs::ContentInfo* info, s32 maxFileNum, s32 maxDirectoryNum, void* buffer, u32 bufferSize, bool usesCache); } } // 001ED3B0
