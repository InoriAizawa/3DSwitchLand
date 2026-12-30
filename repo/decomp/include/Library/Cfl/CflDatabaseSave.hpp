#pragma once

#include "Library/Cfl/CflResult.hpp"
#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_0011673C;
struct S_001167C4_;
struct S_001169D8_;
namespace cfl { class AuthorID; }
namespace cfl { class Database; }
namespace cfl { class DefaultMiiList; }
namespace cfl { class FileAccessor; }
namespace cfl { class FileFunctionTable; }
namespace cfl { class MemoryFileAccessor; }
namespace cfl { class MiiDataOfficial; }
namespace cfl { class UnwrapWork; }
namespace cfl { class WrappedPack; }

// Stands in for the file accessor when the database lies in memory instead of in the system's save.
// 0x138 bytes, as far as is known
class cfl::MemoryFileAccessor
{
public:
    cfl::FileFunctionTable* mFunctions; // 0
    CflResult mResult; // 4
    s32 mDetailResult; // 8
    u8 unkC[0x5];
    bool mIsOpen; // 11
    u8 unk12[0x11e];
    s32 mMemoryPosition; // 130
    s32 mMemorySize; // 134
};

// 0x4 bytes, as far as is known
struct S_0011673C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001167C4_
{
    s32 unk0; // 0
};

// 0x5c bytes, as far as is known
class cfl::DefaultMiiList
{
public:
    s32 mNum; // 0
    u8 unk4[0x58];
};

// 0x4 bytes, as far as is known
struct S_001169D8_
{
    s32 unk0; // 0
};

// A file that is read or written step by step in the background, and calls back when it is done.
// 0x14c bytes, as far as is known
class cfl::FileAccessor
{
public:
    cfl::FileFunctionTable* mFunctions; // 0
    CflResult mResult; // 4
    s32 mDetailResult; // 8
    s32 mStep; // C
    u8 unk10; // 10
    bool mIsOpen; // 11
    bool mIsWrite; // 12
    bool mIsFlush; // 13
    s32 mFileResult; // 14
    s32 mPosition; // 18
    s32 mBufferSize; // 1C
    void* mBuffer; // 20
    s32 mState; // 24
    s32 mCallback; // 28
    char mPath[268]; // 2C
    nn::fs::FileBase mFile; // 138
};

namespace cfl { bool isNumberLetter(s32 letter); } // 001162DC
namespace cfl { s32 findLetter(const char* string, s32 letter); } // 00116338
namespace cfl { void convertToTiles(void* out, u8* image, s32 width, s32 height, s32 mipNum, s32 format); } // 0011635C
namespace cfl { CflResult decryptPack(cfl::UnwrapWork* work, cfl::WrappedPack* pack, s32 packIndex); } // 0011651C
namespace cfl { void onHiddenMiisWritten(cfl::FileAccessor* file); } // 001166E0
namespace cfl { void deleteFsFile(cfl::FileAccessor* file); } // 00116738
namespace cfl { s32 getDefaultMiiNum(cfl::DefaultMiiList* list); } // 0011673C
namespace cfl { void deleteMemoryFile(cfl::MemoryFileAccessor* file); } // 00116744
namespace cfl { void onNewDatabaseCrcCalculated(cfl::FileAccessor* file, s32 crc); } // 00116748
namespace cfl { s32 getFsFileSize(cfl::FileAccessor* file, s32* size); } // 001167C4
namespace cfl { cfl::MiiDataOfficial* getDefaultMii(cfl::DefaultMiiList* list, s32 index); } // 00116824
namespace cfl { void setViewport(s32 width, s32 height); } // 00116850
namespace cfl { s32 getMemoryFileSize(cfl::MemoryFileAccessor* file, s32* size); } // 001169D8
namespace cfl { void onDatabaseFileOpened(cfl::FileAccessor* file); } // 001169F4
namespace cfl { void onResourceHeaderRead(cfl::FileAccessor* file); } // 00116B58
namespace cfl { void onResourcePartRead(cfl::FileAccessor* file); } // 00116C10
namespace cfl { cfl::FileAccessor* createFsFile(void* work, s32 workSize); } // 00116CFC
namespace cfl { cfl::MemoryFileAccessor* createMemoryFile(void* work, s32 workSize); } // 00116D14
namespace cfl { void startDatabaseCrc(cfl::FileAccessor* file, s32 callback); } // 00116D3C
namespace cfl { void initManager(void* work, s32 workSize); } // 00116DF0
namespace cfl { void onResourceSizeRead(cfl::FileAccessor* file); } // 00117020
namespace cfl { void onDatabaseRecreated(cfl::FileAccessor* file); } // 00117098
namespace cfl { void deleteOldFile(); } // 001170E4
namespace cfl { void onOldFileDeleted(cfl::FileAccessor* file); } // 00117194
namespace cfl { void onSaveCrcCalculated(cfl::FileAccessor* file, s32 crc); } // 001171E8
namespace cfl { s32 createFsDirectory(cfl::FileAccessor* file, const char* path); } // 00117258
namespace cfl { void callLoadCallback(); } // 00117344
namespace cfl { void callSaveCallback(); } // 00117368
namespace cfl { s32 createMemoryDirectory(cfl::MemoryFileAccessor* file, const char* path); } // 0011738C
namespace cfl { void ignoreCallback(); } // 001173A0
namespace cfl { void callDirectoryCallback(); } // 001173A4
namespace cfl { void stepOpenFile(cfl::FileAccessor* file); } // 001173C8

extern u8 data_003D7EE0[];
extern cfl::Database* sCflDatabase;
extern s32 sCflLastDetailResult;
extern cfl::AuthorID sCflAuthorID;
