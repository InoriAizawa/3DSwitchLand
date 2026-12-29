#pragma once

#include "Library/Sead/ResourceMgr.hpp"
#include "Library/Sead/sead__ArchiveRes.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_002DBF6C;
struct S_002DC2F8_4;
namespace sead { class ArchiveFileInfo; }
namespace sead { class DirectoryEntry; }
namespace sead { class NarcArchiveRes; }
namespace sead { class NarcDirectoryEntry; }
namespace sead { class NarcDirectoryHandle; }
namespace sead { class NarcFileEntry; }

// Where a directory's names start in the name table, and the number of its first file.
// 0x8 bytes, as far as is known
class sead::NarcDirectoryEntry
{
public:
    u32 mNameOffset; // 0
    u16 mFirstFileId; // 4
    u16 mParentId; // 6
};

// Where a file starts and ends, counted from the start of the archive's file data.
// 0x8 bytes, as far as is known
class sead::NarcFileEntry
{
public:
    u32 mStart; // 0
    u32 mEnd; // 4
};

// 0x24 bytes, as far as is known
struct S_002DBF6C
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
    u8 unk4[0x2];
    u16 unk6; // 6
    u8 unk8[0xc];
    s32 unk14; // 14
    u16 unk18; // 18
    u8 unk1A[0x2];
    sead::NarcFileEntry unk1C; // 1C
};

// 0x8 bytes, as far as is known
class sead::ArchiveFileInfo
{
public:
    u32 mStartOffset; // 0
    u32 mLength; // 4
};

// 0x8 bytes, as far as is known
class sead::NarcDirectoryHandle
{
public:
    s32 mDirectoryId; // 0
    u8* mPosition; // 4
};

// 0x4 bytes, as far as is known
struct S_002DC2F8_4
{
    u8 unk0; // 0
    u8 unk1[0x3];
};

// An archive in the "NARC" format: a table of where each file lies, a table of the names by directory, and the files.
// 0x64 bytes
class sead::NarcArchiveRes : public sead::ArchiveRes
{
public:
    SEAD_RTTI_OVERRIDE(sead::NarcArchiveRes, sead::ArchiveRes);
    NarcArchiveRes(); // 002DC504
    ~NarcArchiveRes(); // 00222F44
    virtual s32 getLoadDataAlignment(); // 0036DA44 v10
    virtual void doCreate_(u8* buffer, u32 bufferSize, sead::Heap* heap); // 002D9620 v14
    virtual void* getFileImpl_(const sead::SafeString& path, sead::ArchiveFileInfo* info); // 002DBF28 v18
    virtual void* getFileFastImpl_(s32 entryId, sead::ArchiveFileInfo* info); // 002DC144 v1C
    virtual s32 convertPathToEntryIdImpl_(const sead::SafeString& path); // 002DC4E4 v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual bool openDirectoryImpl_(sead::NarcDirectoryHandle* handle, const sead::SafeString& path); // 002DC268 v28
    virtual bool closeDirectoryImpl_(sead::NarcDirectoryHandle* handle); // 002DC4DC v2C
    virtual u32 readDirectoryImpl_(sead::NarcDirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num); // 002DC2F8 v30
    virtual bool prepareArchive_(void* data); // 002DBF6C v34
    s32 findEntry_(const sead::SafeString& path); // 00223004

    bool mIsValid; // 30
    u8 unk31[0x1];
    u16 mCurrentDirectoryId; // 32
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    u16 mFileNum; // 44
    u8 unk46[0x2];
    u32 mFileEntryNum; // 48
    sead::NarcFileEntry* mFileEntries; // 4C
    u8* mNameTable; // 50
    u32 mDirectoryEntryNum; // 54
    sead::NarcDirectoryEntry* mDirectoryEntries; // 58
    s32 mFileDataStart; // 5C
    u8 mEndian; // 60
    u8 unk61[0x3];
};

extern void* cEndianConvertU32[2];
