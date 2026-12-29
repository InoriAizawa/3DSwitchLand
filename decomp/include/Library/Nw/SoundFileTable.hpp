#pragma once

#include "Library/Nw/C_003D8EDC.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { class SoundFileTable; } }

// 0x8 bytes, as far as is known
class nw::snd::SoundFileTable
{
public:
    s32 mFileCount; // 0
    void* mAddresses[1]; // 4
};

// 0x220 bytes, as far as is known
class nw::snd::SoundDataManager : public C_003D8EDC, public nw::snd::internal::SoundArchiveLoader
{
public:
    SoundDataManager(); // 002BBCF4
    virtual void invalidateData(void* start, void* end); // 002BBBCC v08
    virtual void* setFileAddress(u32 fileId, void* address); // v0C
    virtual void* getFileAddressFromTable(u32 fileId); // 0033E294 v10
    virtual void* getFileAddress(u32 fileId); // 0033E210 v14
    void* getFileAddressOf(u32 fileId); // 0022AC3C
    bool initialize(nw::snd::SoundArchive* archive, void* buffer, u32 size); // 002BBAC0
    u32 getRequiredMemorySize(nw::snd::SoundArchive* archive); // 0033E274
    void finalize(); // 002BBC94

    nw::snd::SoundFileTable* mFileTable; // 218
    s32 mExternalFileManager; // 21C
};
