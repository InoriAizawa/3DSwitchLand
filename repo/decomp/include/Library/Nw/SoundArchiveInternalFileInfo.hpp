#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class SoundArchiveInternalFileInfo; } } }

// 0xc bytes, as far as is known
class nw::snd::internal::SoundArchiveInternalFileInfo
{
public:
    u8 unk0[0x4];
    s32 mOffsetFromFileBlock; // 4
    s32 mFileSize; // 8
};
