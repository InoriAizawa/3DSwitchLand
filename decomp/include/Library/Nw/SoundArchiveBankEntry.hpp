#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SoundArchiveBankEntry; } } }

// 0xc bytes, as far as is known
class nw::snd::internal::SoundArchiveBankEntry
{
public:
    s32 mFileId; // 0
    u8 unk4[0x4];
    u32 mWaveArchiveTableOffset; // 8
};
