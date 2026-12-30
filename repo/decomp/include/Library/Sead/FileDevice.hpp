#pragma once

#include "Library/Nn/FileBaseSetPosition.hpp"
#include "Library/Nn/FsDirectory.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

struct S_002436F0;
struct S_002452E0;
struct S_0024540C;
struct S_0024540C_0;
struct S_002E2788;
struct S_002E2788_;
struct S_002E27E0;
struct S_002E2A5C;
struct S_002E2AD4;
struct S_002E2AD4_;
struct S_002E2C64;
struct S_002E2D4C;
struct S_002E2E6C;
struct S_002E2E6C_;
struct S_002E2EE4;
struct S_002E2F2C;
struct S_002E2F2C_;
namespace nn { namespace fs { class DirectoryEntry; } }
namespace nn { namespace fs { class FileStream; } }
namespace sead { class DirectoryEntry; }
namespace sead { class DirectoryHandle; }
namespace sead { class FileDevice; }
namespace sead { class FileDeviceMgr; }
namespace sead { class FileHandle; }
namespace sead { class FileLoadArg; }

// 0x28 bytes, as far as is known
class nn::fs::FileStream
{
public:
    nn::fs::FileStream* destroy(); // 00245424

    s32 unk0; // 0
    s32 unk4; // 4
    nn::fs::FileBase mFile; // 8
    u8 unk1C[0x4];
    s64 mSize; // 20
};

// 0x4 bytes, as far as is known
struct S_002436F0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002452E0
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0024540C
{
    S_0024540C_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0024540C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x30 bytes, as far as is known
struct S_002E2788_
{
    u8 unk0[0x1c];
    nn::fs::FileBase unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_002E2788
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002E27E0
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_002E2A5C
{
    u8 unk0[0x14];
    nn::fs::Directory unk14; // 14
};

// 0x1c bytes, as far as is known
struct S_002E2AD4_
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_002E2AD4
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_002E2C64
{
    u8 unk0[0x14];
    s32* unk14; // 14
    s32 unk18; // 18
};

// 0x3c bytes, as far as is known
struct S_002E2D4C
{
    u8 unk0[0x14];
    nn::fs::FileStream unk14; // 14
};

// 0x34 bytes, as far as is known
struct S_002E2E6C_
{
    u8 unk0[0x1c];
    nn::fs::FileBase unk1C; // 1C
    u8 unk30; // 30
    u8 unk31[0x3];
};

// 0x4 bytes, as far as is known
struct S_002E2E6C
{
    s32 unk0; // 0
};

// 0x3c bytes, as far as is known
struct S_002E2EE4
{
    u8 unk0[0x14];
    nn::fs::FileStream unk14; // 14
};

// 0x34 bytes, as far as is known
struct S_002E2F2C_
{
    u8 unk0[0x1c];
    nn::fs::FileBase unk1C; // 1C
    u8 unk30; // 30
    u8 unk31[0x3];
};

// 0x4 bytes, as far as is known
struct S_002E2F2C
{
    s32 unk0; // 0
};

// 0x50 bytes, as far as is known
class sead::FileDevice : public sead::IDisposer
{
public:
    ~FileDevice(); // 002452A8
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual bool isMatchDevice_(sead::FileHandle* handle); // 0036DA54 v0C
    virtual s32 vf10() { return 0; } // pure in the game, v10
    virtual u8* doLoad_(sead::FileLoadArg* arg); // 002D9800 v14
    virtual sead::FileDevice* doOpen_(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag) { return NULL; } // pure in the game, v18
    virtual bool doClose_(sead::FileHandle* handle) { return false; } // pure in the game, v1C
    virtual bool doRead_(u32* readSize, sead::FileHandle* handle, u8* buffer, u32 size) { return false; } // pure in the game, v20
    virtual bool doWrite_(u32* writtenSize, sead::FileHandle* handle, u8* buffer, u32 size) { return false; } // pure in the game, v24
    virtual bool doSeek_(sead::FileHandle* handle, s32 offset, s32 origin) { return false; } // pure in the game, v28
    virtual bool doGetCurrentSeekPos_(u32* position, sead::FileHandle* handle) { return false; } // pure in the game, v2C
    virtual bool doGetFileSize_(u32* size, const sead::SafeString& path) { return false; } // pure in the game, v30
    virtual bool doGetOpenFileSize_(u32* size, sead::FileHandle* handle) { return false; } // pure in the game, v34
    virtual bool doIsExistFile_(bool* exists, const sead::SafeString& path) { return false; } // pure in the game, v38
    virtual s32 vf3C() { return 0; } // pure in the game, v3C
    virtual sead::FileDevice* doOpenDirectory_(sead::DirectoryHandle* handle, const sead::SafeString& path) { return NULL; } // pure in the game, v40
    virtual bool doCloseDirectory_(sead::DirectoryHandle* handle) { return false; } // pure in the game, v44
    virtual bool doReadDirectory_(u32* readNum, sead::DirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num) { return false; } // pure in the game, v48
    virtual s32 doGetLastRawError_() { return 0; } // pure in the game, v4C
    bool tryRead(u32* readSize, sead::FileHandle* handle, u8* buffer, u32 size); // 002436F0
    sead::FileDevice* tryOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag, s32 divSize); // 00243860
    bool tryClose(sead::FileHandle* handle); // 00243800
    bool tryWrite(u32* writtenSize, sead::FileHandle* handle, u8* buffer, u32 size); // 002D99F0
    bool tryGetFileSize(u32* size, const sead::SafeString& path); // 002D97DC
    bool tryIsExistFile(bool* exists, const sead::SafeString& path); // 0028B584
    sead::FileDevice* tryOpenDirectory(sead::DirectoryHandle* handle, const sead::SafeString& path); // 00222AEC
    bool tryCloseDirectory(sead::DirectoryHandle* handle); // 002229EC
    bool tryReadDirectory(u32* readNum, sead::DirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num); // 00222A4C
    s32 getLastRawError(); // 0024FC28
    u8* tryLoad(sead::FileLoadArg* arg); // 00291278

    sead::ListNode mListNode; // 10
    sead::FileDevice* mListData; // 18
    sead::ListImpl* mList; // 1C
    sead::FixedSafeString<32> mDriveName; // 20
    bool mPermission; // 4C
    u8 unk4D[0x3];
};

namespace sead { s32 openCtrFile(nn::fs::FileStream* file, const sead::SafeString& archiveName, const sead::SafeString& path, s32 mode); } // 002203BC
s32 vswprintf(const char16* buffer, s32 size, const char16* format, va_list args); // 00220480
namespace nn { namespace fs { s32 readDirectory(s32* outNum, void* directory, nn::fs::DirectoryEntry* entries, s32 num); } } // 002452E0
namespace nn { namespace fs { void closeDirectory(void* directory); } } // 0024540C
namespace sead { s32 openCtrDirectory(nn::fs::Directory* directory, const sead::SafeString& archiveName, const sead::SafeString& path); } // 002E2CA0

extern s32 data_003D7B04;
extern s32 data_003D7B24;
extern s32 data_003D7B28;
extern u8 data_003D7E50[];
extern sead::FileDeviceMgr* sFileDeviceMgr;
