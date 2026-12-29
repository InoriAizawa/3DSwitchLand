#pragma once

#include "Library/Sead/FileDevice.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001D5D5C;
struct S_001D5DB4;
struct S_001D60E8;
struct S_001D6364;
struct S_001D6428;
namespace al { class RomFileDevice; }
namespace nn { namespace fs { class Directory; } }
namespace sead { class DirectoryEntry; }
namespace sead { class DirectoryHandle; }
namespace sead { class FileHandle; }

// 0x4 bytes, as far as is known
struct S_001D5D5C
{
    f32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D5DB4
{
    const char* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D60E8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D6364
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D6428
{
    s32 unk0; // 0
};

// Reads the game's own files, "rom:/...".
// 0x54 bytes
class al::RomFileDevice : public sead::FileDevice
{
public:
    RomFileDevice(const sead::SafeString& driveName); // 00103B64
    ~RomFileDevice(); // 002452A4
    virtual sead::FileDevice* doOpen_(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag); // 001D629C v18
    virtual bool doClose_(sead::FileHandle* handle); // 001D63E0 v1C
    virtual bool doRead_(u32* readSize, sead::FileHandle* handle, u8* buffer, u32 size); // 001D6364 v20
    virtual bool doWrite_(u32* writtenSize, sead::FileHandle* handle, u8* buffer, u32 size); // 001D6428 v24
    virtual bool doGetFileSize_(u32* size, const sead::SafeString& path); // 001D5DB4 v30
    virtual bool doGetOpenFileSize_(u32* size, sead::FileHandle* handle); // 001D5D5C v34
    virtual bool doIsExistFile_(bool* exists, const sead::SafeString& path); // 001D5EA4 v38
    virtual sead::FileDevice* doOpenDirectory_(sead::DirectoryHandle* handle, const sead::SafeString& path); // 001D6000 v40
    virtual bool doCloseDirectory_(sead::DirectoryHandle* handle); // 001D6260 v44
    virtual bool doReadDirectory_(u32* readNum, sead::DirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num); // 001D60E8 v48
    virtual s32 doGetLastRawError_(); // 00334340 v4C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual bool doSeek_(sead::FileHandle* handle, s32 offset, s32 origin) { return false; } // never called: not in the game, v28
    virtual bool doGetCurrentSeekPos_(u32* position, sead::FileHandle* handle) { return false; } // never called: not in the game, v2C
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C

    s32 mLastRawError; // 50
};

s32 openFileStream(nn::fs::FileStream* stream, const sead::SafeString& drive, const sead::SafeString& path, s32 openMode); // 00245454
s32 tryOpenDirectory(nn::fs::Directory* directory, const sead::SafeString& drive, const sead::SafeString& path); // 0039AFC4
s32 tryOpenFileStream(nn::fs::FileStream* stream, const sead::SafeString& drive, const sead::SafeString& path, s32 openMode); // 0039B064
