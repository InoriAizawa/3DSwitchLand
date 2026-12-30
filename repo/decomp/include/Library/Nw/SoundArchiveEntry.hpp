#pragma once

#include "Library/Nw/SoundArchiveFileLocation.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SoundArchiveFileEntry; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveInternalFileInfo; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::SoundArchiveFileEntry
{
public:
    const char* getExternalFilePath(); // 0033F754
    SoundArchiveFileLocation getLocation(); // 0033F780
    nw::snd::internal::SoundArchiveInternalFileInfo* getInternalFileInfo(); // 0033F7A4

    u16 mLocationType; // 0
    u8 unk2[0x2];
    s32 mLocationOffset; // 4
};
