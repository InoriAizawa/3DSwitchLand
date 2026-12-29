#pragma once

#include "Library/Nw/SoundArchiveInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SoundArchiveGroupEntry; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::SoundArchiveGroupEntry
{
public:
    s32 mFileId; // 0
    nw::snd::internal::OptionalParameters mOptions; // 4
};
