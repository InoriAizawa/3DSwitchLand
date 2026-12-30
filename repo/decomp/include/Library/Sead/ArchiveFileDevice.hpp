#pragma once

#include "Library/Sead/FileDevice.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class ArchiveFileDevice; }
namespace sead { class DirectoryEntry; }
namespace sead { class DirectoryHandle; }
namespace sead { class FileHandle; }
namespace sead { class FileLoadArg; }
namespace sead { class NarcArchiveRes; }

// 0x54 bytes
class sead::ArchiveFileDevice : public sead::FileDevice
{
public:
    ArchiveFileDevice(sead::NarcArchiveRes* archive); // 001080E0
    ~ArchiveFileDevice(); // 002DF458
    virtual u8* doLoad_(sead::FileLoadArg* arg); // 002DF2C4 v14
    virtual sead::FileDevice* doOpen_(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag); // 002DF34C v18
    virtual bool doClose_(sead::FileHandle* handle); // 002DF438 v1C
    virtual bool doRead_(u32* readSize, sead::FileHandle* handle, u8* buffer, u32 size); // 002DF3DC v20
    virtual bool doWrite_(u32* writtenSize, sead::FileHandle* handle, u8* buffer, u32 size); // 002DF440 v24
    virtual bool doGetFileSize_(u32* size, const sead::SafeString& path); // 002DF114 v30
    virtual bool doGetOpenFileSize_(u32* size, sead::FileHandle* handle); // 002DF0E0 v34
    virtual bool doIsExistFile_(bool* exists, const sead::SafeString& path); // 002DF190 v38
    virtual sead::FileDevice* doOpenDirectory_(sead::DirectoryHandle* handle, const sead::SafeString& path); // 002DF1F4 v40
    virtual bool doCloseDirectory_(sead::DirectoryHandle* handle); // 002DF290 v44
    virtual bool doReadDirectory_(u32* readNum, sead::DirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num); // 002DF23C v48
    virtual s32 doGetLastRawError_(); // 0036E5F4 v4C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual bool doSeek_(sead::FileHandle* handle, s32 offset, s32 origin) { return false; } // never called: not in the game, v28
    virtual bool doGetCurrentSeekPos_(u32* position, sead::FileHandle* handle) { return false; } // never called: not in the game, v2C
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C

    sead::NarcArchiveRes* mArchive; // 50
};
