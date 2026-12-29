#pragma once

#include "Library/Nw/C_003D8EDC.hpp"
#include "Library/Nw/PlayerHeapFile.hpp"
#include "Library/Nw/SoundArchiveLoaderInit.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { namespace internal { class PlayerHeapDataManager; } } }

// 0x264 bytes, as far as is known
class nw::snd::internal::PlayerHeapDataManager : public C_003D8EDC, public nw::snd::internal::SoundArchiveLoader
{
public:
    PlayerHeapDataManager(); // 002C1384
    virtual void invalidateData(void* start, void* end); // 002C1310 v08
    virtual void* setFileAddress(u32 fileId, void* address); // v0C
    virtual void* getFileAddressFromTable(u32 fileId); // 0033FC0C v10
    virtual void* getFileAddress(u32 fileId); // 0033FC00 v14
    void initialize(nw::snd::SoundArchive* archive); // 002C0320
    void finalize(); // 002C1358

    nw::snd::internal::PlayerHeapFile mFiles[9]; // 218
    bool mIsInitialized; // 260
    bool mIsFinalized; // 261
    u8 unk262[0x2];
};
