#pragma once

#include "Types.hpp"

struct S_001140C8;
struct S_001140C8_;
struct S_001140C8__;
struct S_001140C8___;
struct S_001140C8____;
struct S_001140C8_____;
namespace cfl { class FileAccessor; }
namespace cfl { class HiddenDatabase; }
namespace cfl { class MemoryFileAccessor; }

// 0x4 bytes, as far as is known
struct S_001140C8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001140C8_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001140C8__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001140C8___
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001140C8____
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001140C8_____
{
    s32 unk0; // 0
};

namespace cfl { void onInitDatabaseLoaded(); } // 0011379C
namespace cfl { void onDatabaseWritten(cfl::FileAccessor* file); } // 001139A8
namespace cfl { s32 getDetailResult(); } // 00113A58
namespace cfl { void onNewFileOpened(cfl::FileAccessor* file); } // 00113A74
namespace cfl { s32 getDayNum(s32 month); } // 00113AC8
namespace cfl { s32 openFsFile(cfl::FileAccessor* file); } // 00113AE4
namespace cfl { s32 readFsFile(cfl::FileAccessor* file, void* buffer, s32 size, s32 unused); } // 00113BAC
namespace cfl { s32 seekFsFile(cfl::FileAccessor* file, s32 position); } // 00113BFC
namespace cfl { s32 openMemoryFile(cfl::MemoryFileAccessor* file); } // 00113C48
namespace cfl { s32 readMemoryFile(cfl::MemoryFileAccessor* file, void* buffer, s32 size); } // 00113C64
namespace cfl { void onNewFileClosed(cfl::FileAccessor* file); } // 00113CB0
namespace cfl { void clearNextHiddenMiis(cfl::FileAccessor* file); } // 00113D6C
namespace cfl { s32 seekMemoryFile(cfl::MemoryFileAccessor* file, s32 position); } // 00113EB0
namespace cfl { void onHiddenFileOpened(cfl::FileAccessor* file); } // 00113EC8
namespace cfl { void onHiddenDatabaseRead(cfl::FileAccessor* file); } // 00113FEC
namespace cfl { s32 closeFsFile(cfl::FileAccessor* file); } // 00114084
namespace cfl { void getCurrentTime(s32* year, s32* month, s32* day, s32* hour, s32* minute, s32* second); } // 001140C8

extern cfl::HiddenDatabase* sCflHiddenDatabase;
