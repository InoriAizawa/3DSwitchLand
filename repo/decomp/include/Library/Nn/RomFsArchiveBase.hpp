#pragma once

#include "Library/Nn/UnitHeap.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_001ECC48;
struct S_001ECC48_0;
struct S_001ECE08;
struct S_001ECE08_0;
struct S_001F2B64;
struct S_001F2B64__0;
struct S_002051AC;
struct S_002051AC_;
struct S_002051AC__;
struct S_0023D9B8_;
struct S_0023D9B8_8;
struct S_0023DA34;
struct S_0023DA34_;
struct S_0023DA34___;
struct S_0023DB0C;
struct S_0023DCEC__;
struct S_C_003D7D50_4;
struct S_C_003D7D50_4_0;
namespace nn { namespace fs { class DirectoryEntry; } }
namespace nn { namespace fs { class Path; } }
namespace nn { namespace fs { class RomFsArchiveBase; } }
namespace nn { namespace fs { class RomFsDirectory; } }
namespace nn { namespace fs { class RomFsDirectoryInfo; } }
namespace nn { namespace fs { class RomFsEntryKey; } }
namespace nn { namespace fs { class RomFsEntryName; } }
namespace nn { namespace fs { class RomFsFile; } }
namespace nn { namespace fs { class RomFsFileInfo; } }
namespace nn { namespace fs { class RomFsPathParser; } }
namespace nn { namespace fs { class RomFsSubStorage; } }
namespace nn { namespace fs { class RomFsTable; } }
namespace nn { namespace fs { class RomFsTables; } }
namespace nn { namespace fs { class ServerFile; } }

// 0x10 bytes, as far as is known
struct S_001ECC48_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001ECC48
{
    S_001ECC48_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0023DB0C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0023DCEC__
{
    s32 unk0; // 0
};

// Where the next file beside this one is, and where this one's bytes are.
// 0x14 bytes, as far as is known
class nn::fs::RomFsFileInfo
{
public:
    s32 mNext; // 0
    s32 mOffset[2]; // 4
    s32 mSize[2]; // C
};

// One name out of a path; it isn't ended by a zero.
// 0x8 bytes, as far as is known
class nn::fs::RomFsEntryName
{
public:
    s32 mLength; // 0
    const char16* mName; // 4
};

// What an entry is looked up by: the directory it is in and its name.
// 0xc bytes, as far as is known
class nn::fs::RomFsEntryKey
{
public:
    s32 mParent; // 0
    nn::fs::RomFsEntryName mName; // 4
};

// 0x5c bytes, as far as is known
struct S_002051AC__
{
    s32 unk0; // 0
    S_001F2B64* unk4; // 4
    s32 unk8; // 8
    S_0023DB0C unkC; // C
    S_0023DCEC__ unk10; // 10
    nn::fs::RomFsFileInfo unk14; // 14
    nn::fs::RomFsEntryKey unk28; // 28
    u8 unk34[0xc];
    nn::fs::RomFsEntryKey unk40; // 40
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
    s32 unk58; // 58
};

// 0x10 bytes, as far as is known
struct S_001ECE08_0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001ECE08
{
    S_001ECE08_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_C_003D7D50_4_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// Takes a path apart, one directory after the other.
// 0x10 bytes, as far as is known
class nn::fs::RomFsPathParser
{
public:
    s32 initialize(const char16* path); // 001F2B64
    void clear(); // 001F2BB8
    s32 getNextDirectoryName(nn::fs::RomFsEntryName* out); // 00205230
    s32 getAsFileName(nn::fs::RomFsEntryName* out); // 003385B8
    bool isDirectoryPath(); // 003385F0
    s32 getAsDirectoryName(nn::fs::RomFsEntryName* out); // 00338640

    const char16* mNameStart; // 0
    const char16* mNameEnd; // 4
    const char16* mNext; // 8
    bool mIsFinished; // C
    u8 unkD[0x3];
};

// 0x14 bytes, as far as is known
struct S_0023D9B8_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_0023DA34___
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0023DA34_
{
    s32 unk0; // 0
};

// Entries that are found by the hash of their name and their parent directory.
// 0x28 bytes, as far as is known
class nn::fs::RomFsTable
{
public:
    s32 getDirectoryEntry(s32* outParent, nn::fs::RomFsDirectoryInfo* outInfo, void* nameBuffer, s32* outNameSize, s32 position); // 0023DA34
    s32 findDirectoryEntry(s32* outPosition, nn::fs::RomFsDirectoryInfo* outInfo, nn::fs::RomFsEntryKey* key); // 0023DB0C
    s32 findFileEntry(s32* outPosition, nn::fs::RomFsFileInfo* outInfo, nn::fs::RomFsEntryKey* key); // 0023DCEC

    s32 mBucketOffset[2]; // 0
    u32 mBucketNum; // 8
    nn::fs::RomFsSubStorage* mBucketStorage; // C
    s32 mEntryOffset[2]; // 10
    s32 mEntrySize; // 18
    nn::fs::RomFsSubStorage* mEntryStorage; // 1C
    u8 unk20[0x8];
};

// 0x88 bytes, as far as is known
struct S_0023DA34
{
    S_002051AC_* unk0; // 0
    S_001F2B64* unk4; // 4
    s32 unk8; // 8
    S_0023DA34_ unkC; // C
    nn::fs::RomFsEntryName unk10; // 10
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    S_002051AC_* unk24; // 24
    S_002051AC__ unk28; // 28
    u8 unk84[0x4];
};

// 0x4 bytes, as far as is known
struct S_002051AC
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_002051AC_
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_C_003D7D50_4
{
    S_C_003D7D50_4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001F2B64__0
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_001F2B64
{
    u16 unk0; // 0
    u16 unk2; // 2
};

// 0x4 bytes, as far as is known
struct S_0023D9B8_8
{
    s32* unk0; // 0
};

// The tables at the start of a RomFS image: one of all directories and one of all files, each with its hash buckets.
// 0x50 bytes, as far as is known
class nn::fs::RomFsTables
{
public:
    s32 getDirectory(s32* outPosition, nn::fs::RomFsDirectoryInfo* outInfo, nn::fs::RomFsEntryKey* key); // 0023DFB0
    s32 findPath(nn::fs::RomFsEntryKey* outParentKey, nn::fs::RomFsDirectoryInfo* outParentInfo, nn::fs::RomFsEntryKey* outKey, bool isDirectory, const char16* path); // 0023E03C
    s32 getParentDirectory(s32* outPosition, nn::fs::RomFsEntryKey* outKey, nn::fs::RomFsDirectoryInfo* outInfo, s32 parent, s32 nameLength, const char16* name, const char16* path); // 002051AC

    nn::fs::RomFsTable mDirectories; // 0
    nn::fs::RomFsTable mFiles; // 28
};

// 0x228 bytes, as far as is known
class nn::fs::DirectoryEntry
{
public:
    char16 mName[262]; // 0
    u8 unk20C[0xe];
    bool mHasShortName; // 21A
    u8 unk21B[0x1];
    bool mIsDirectory; // 21C
    u8 unk21D[0x3];
    s32 mSize[2]; // 220
};

// One part of the image: in memory if it was cached, otherwise read from the archive.
// 0x10 bytes, as far as is known
class nn::fs::RomFsSubStorage
{
public:
    s32 read(s32 unused, s32 positionLow, s32 positionHigh, void* buffer, s32 size); // 0023D9B8

    u8* mMemory; // 0
    s32 mSize; // 4
    nn::fs::ServerFile* mStorage; // 8
    s32 mOffset; // C
};

// What a RomFS image can do as an archive; its files can only be read.
// 0x118 bytes, as far as is known
class nn::fs::RomFsArchiveBase
{
public:
    ~RomFsArchiveBase(); // 001EDCC8
    virtual s32 openFile(nn::fs::RomFsFile** outFile, nn::fs::Path* path, s32 openMode); // 001ECE08 v00
    virtual s32 openDirectory(nn::fs::RomFsDirectory** outDirectory, nn::fs::Path* path); // 001ECC48 v04
    virtual s32 deleteFile(nn::fs::Path* path); // 001ECC3C v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 deleteDirectory(nn::fs::Path* path); // 001ECD20 v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 createFile(nn::fs::Path* path, s32 sizeLow, s32 sizeHigh); // 001ECC30 v18
    virtual s32 createDirectory(nn::fs::Path* path); // 001ECD14 v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual void destroy() = 0; // v28

    nn::fs::ServerFile* mStorage; // 4
    nn::fs::RomFsTables mTables; // 8
    nn::fs::RomFsSubStorage mDirectoryBuckets; // 58
    nn::fs::RomFsSubStorage mDirectoryEntries; // 68
    nn::fs::RomFsSubStorage mFileBuckets; // 78
    nn::fs::RomFsSubStorage mFileEntries; // 88
    s32 mBodyOffset; // 98
    u8 unk9C[0x4];
    nn::fnd::UnitHeap mFileHeap; // A0
    nn::fnd::UnitHeap mDirectoryHeap; // DC
};

namespace nn { namespace fs { s32 getParentDirectoryName(nn::fs::RomFsEntryName* out, nn::fs::RomFsEntryName* name, const char16* path); } } // 002052F0

extern u8 data_003D7EBC[];
