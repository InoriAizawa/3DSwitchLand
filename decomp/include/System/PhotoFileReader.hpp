#pragma once

#include "Raw.hpp"
#include "System/PhotoError.hpp"
#include "Types.hpp"

class PhotoAllocator;
class PhotoFileReader;
struct S_C_003DAC8C_4;
struct S_C_003DAC8C_4_0;
struct S_C_003DAC8C_4_0_0;

// 0x4 bytes, as far as is known
struct S_C_003DAC8C_4
{
    S_C_003DAC8C_4_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_003DAC8C_4_0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_003DAC8C_4_0
{
    S_C_003DAC8C_4_0_0* unk0; // 0
};

// Reads a whole file into memory.
// 0x30 bytes, as far as is known
class PhotoFileReader
{
public:
    PhotoFileReader(PhotoAllocator* allocator, u32 maxSize, bool isTruncateEnabled) { mGivenBuffer = NULL; mMaxSize = maxSize; mAllocator = allocator; mIsTruncateEnabled = isTruncateEnabled; mData = NULL; mSize = 0; field<s32>(this, 0x20) = 0; field<s32>(this, 0x24) = 0; mError = cPhotoError_NotDone; mResult = 0; } // 002F9F90
    virtual ~PhotoFileReader(); // 002F9FD0 v00
    virtual bool read(s32 archiveType, const char16* path); // 0021B730 v08
    s64 getFileSize(); // 0037396C

    PhotoAllocator* mAllocator; // 4
    void* mGivenBuffer; // 8
    u32 mMaxSize; // C
    bool mIsTruncateEnabled; // 10
    u8 unk11[0x3];
    void* mData; // 14
    u32 mSize; // 18
    u8 unk1C[0x4];
    s64 mFileSize; // 20
    PhotoError mError; // 28
    u8 unk29[0x3];
    s32 mResult; // 2C
};
