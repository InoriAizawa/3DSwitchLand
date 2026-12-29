#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SoundArchiveSoundGroupEntry; } } }

// 0x18 bytes, as far as is known
class nw::snd::internal::SoundArchiveSoundGroupEntry
{
public:
    u32 mStartId; // 0
    u32 mEndId; // 4
    u8 unk8[0x4];
    s32 mFileIdTableOffset; // C
    u16 mDetailType; // 10
    u8 unk12[0x2];
    s32 mDetailOffset; // 14
};
