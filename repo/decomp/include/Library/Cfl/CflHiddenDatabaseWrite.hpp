#pragma once

#include "Library/Cfl/HiddenMiiData.hpp"
#include "Types.hpp"

struct S_0011582C;
struct S_0011582C_;
namespace cfl { class FileAccessor; }
namespace cfl { class HiddenDatabase; }
namespace cfl { class MemoryFileAccessor; }

// 0x2a28 bytes, as far as is known
class cfl::HiddenDatabase
{
public:
    cfl::HiddenMiiData mRegisterData[128]; // 0
    u16 mRegisterNum; // 2A00
    u8 unk2A02[0x2];
    cfl::HiddenMiiData* mData; // 2A04
    bool mIsLoaded; // 2A08
    u8 unk2A09[0x3];
    s32 mCallback; // 2A0C
    void* mEmptyBlock; // 2A10
    u8 unk2A14[0x4];
    s32 mClearedIndex; // 2A18
    s32 unk2A1C; // 2A1C
    s32 unk2A20; // 2A20
    s32 unk2A24; // 2A24
};

// 0x10 bytes, as far as is known
struct S_0011582C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_0011582C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace cfl { void stepCreateDirectory(cfl::FileAccessor* file); } // 001149B0
namespace cfl { void writeHiddenMiis(cfl::FileAccessor* file); } // 00114ABC
namespace cfl { void writeRecentMiis(cfl::FileAccessor* file); } // 00115210
namespace cfl { s32 writeMemoryFile(cfl::MemoryFileAccessor* file, void* buffer, s32 size, bool isFlush); } // 00115268
namespace cfl { void onLoadCrcCalculated(cfl::FileAccessor* file, s32 crc); } // 001152B0
namespace cfl { void onDatabaseRead(cfl::FileAccessor* file); } // 001153BC
namespace cfl { void onSaveFileOpened(cfl::FileAccessor* file); } // 00115554
namespace cfl { s32 createFsFileOnDisk(cfl::FileAccessor* file, s32 size); } // 001155BC
namespace cfl { s32 deleteFsFileOnDisk(cfl::FileAccessor* file); } // 00115668
namespace cfl { s32 createMemoryFileOnDisk(cfl::MemoryFileAccessor* file, s32 size); } // 00115700
namespace cfl { void createParentDirectories(const char* path); } // 00115714
namespace cfl { s32 deleteMemoryFileOnDisk(cfl::MemoryFileAccessor* file); } // 00115818
namespace cfl { void packFloat24(u32* out, f32* values); } // 0011582C
namespace cfl { void openFileForHiddenMiis(); } // 00115948
namespace cfl { void registerHiddenMiis(cfl::HiddenDatabase* database); } // 0011596C
namespace cfl { void onHiddenMiiFileOpened(cfl::FileAccessor* file); } // 00115A3C
namespace cfl { void onRecentMiisWritten(cfl::FileAccessor* file); } // 00115A6C
namespace cfl { void onResourceFileOpened(cfl::FileAccessor* file); } // 00115AAC
namespace cfl { s32 getStringLength(const char* string); } // 00115B00

extern cfl::FileAccessor* sCflDatabaseFile;
extern u8* sCflMemoryFile;
