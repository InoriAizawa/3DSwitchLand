#pragma once

#include "Library/Sead/FileDevice.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class DirectoryEntry; }
namespace sead { class DirectoryHandle; }
namespace sead { class FileHandle; }
namespace sead { class MainFileDevice; }

// 0x54 bytes
class sead::MainFileDevice : public sead::FileDevice
{
public:
    MainFileDevice(sead::Heap* heap); // 00104BEC
    ~MainFileDevice(); // 002DD724
    virtual bool isMatchDevice_(sead::FileHandle* handle); // 0036E46C v0C
    virtual sead::FileDevice* doOpen_(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag); // 002DD690 v18
    virtual bool doClose_(sead::FileHandle* handle); // 002437F8 v1C
    virtual bool doRead_(u32* readSize, sead::FileHandle* handle, u8* buffer, u32 size); // 002DD6A8 v20
    virtual bool doWrite_(u32* writtenSize, sead::FileHandle* handle, u8* buffer, u32 size); // 002DD6C0 v24
    virtual bool doGetFileSize_(u32* size, const sead::SafeString& path); // 002D97D4 v30
    virtual bool doGetOpenFileSize_(u32* size, sead::FileHandle* handle); // 002D97A4 v34
    virtual bool doIsExistFile_(bool* exists, const sead::SafeString& path); // 0028B57C v38
    virtual sead::FileDevice* doOpenDirectory_(sead::DirectoryHandle* handle, const sead::SafeString& path); // 00222AE4 v40
    virtual bool doCloseDirectory_(sead::DirectoryHandle* handle); // 002229E4 v44
    virtual bool doReadDirectory_(u32* readNum, sead::DirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num); // 002DD678 v48
    virtual s32 doGetLastRawError_(); // 0024FC20 v4C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual bool doSeek_(sead::FileHandle* handle, s32 offset, s32 origin) { return false; } // never called: not in the game, v28
    virtual bool doGetCurrentSeekPos_(u32* position, sead::FileHandle* handle) { return false; } // never called: not in the game, v2C
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C

    sead::FileDevice* mFileDevice; // 50
};
