#pragma once

#include "System/PhotoNumberArray.hpp"
#include "Types.hpp"

class PhotoIndexCacheHeader;
class PhotoInfoCacheHeader;
struct S_00374688_0;

// 0x18 bytes, as far as is known
class PhotoInfoCacheHeader
{
public:
    void setArchiveType(s32 archiveType); // 002FF918
    s32 getArchiveType(); // 00374674

    u32 mMagic[2]; // 0
    s32 mSaveCount; // 8
    u16 mEntryNum; // C
    u8 mArchiveType; // E
    u8 unkF[0x1];
    DcfNumber mNextNumber; // 10
    u16 mCrc; // 14
    u16 mEntryOffset; // 16
};

// 0x18 bytes, as far as is known
class PhotoIndexCacheHeader
{
public:
    s32 getArchiveType(); // 00374640
    void setArchiveType(s32 archiveType); // 002FF8C8

    u32 mMagic[2]; // 0
    u16 mEntryNum; // 8
    u8 mArchiveType; // A
    u8 unkB[0x1];
    DcfNumber mNextNumber; // C
    s32 unk10; // 10
    u16 mCrc; // 14
    u16 mEntryOffset; // 16
};

// 0xc bytes, as far as is known
struct S_00374688_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};
