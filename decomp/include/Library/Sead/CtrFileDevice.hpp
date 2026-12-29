#pragma once

#include "Library/Sead/FileDevice.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class CtrFileDevice; }
namespace sead { class DirectoryEntry; }
namespace sead { class DirectoryHandle; }
namespace sead { class FileHandle; }

// Reads and writes files through nn::fs, in the archive that its child class names.
// 0x54 bytes
class sead::CtrFileDevice : public sead::FileDevice
{
public:
    CtrFileDevice(const sead::SafeString& driveName); // 0028D23C
    ~CtrFileDevice(); // 002E2FC0
    virtual sead::FileDevice* doOpen_(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag); // 002E2D4C v18
    virtual bool doClose_(sead::FileHandle* handle); // 002E2EE4 v1C
    virtual bool doRead_(u32* readSize, sead::FileHandle* handle, u8* buffer, u32 size); // 002E2E6C v20
    virtual bool doWrite_(u32* writtenSize, sead::FileHandle* handle, u8* buffer, u32 size); // 002E2F2C v24
    virtual bool doGetFileSize_(u32* size, const sead::SafeString& path); // 002E27E0 v30
    virtual bool doGetOpenFileSize_(u32* size, sead::FileHandle* handle); // 002E2788 v34
    virtual bool doIsExistFile_(bool* exists, const sead::SafeString& path); // 002E28E0 v38
    virtual sead::FileDevice* doOpenDirectory_(sead::DirectoryHandle* handle, const sead::SafeString& path); // 002E2A5C v40
    virtual bool doCloseDirectory_(sead::DirectoryHandle* handle); // 002E2C64 v44
    virtual bool doReadDirectory_(u32* readNum, sead::DirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num); // 002E2AD4 v48
    virtual s32 doGetLastRawError_(); // 0036E928 v4C
    virtual const char* getArchiveName() { return NULL; } // pure in the game, v50
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual bool doSeek_(sead::FileHandle* handle, s32 offset, s32 origin) { return false; } // never called: not in the game, v28
    virtual bool doGetCurrentSeekPos_(u32* position, sead::FileHandle* handle) { return false; } // never called: not in the game, v2C
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C

    s32 mLastRawError; // 50
};
