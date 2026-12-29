#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class StreamFileTrackInfo; } } }

// 0xc bytes, as far as is known
class nw::snd::internal::StreamFileTrackInfo
{
public:
    u8 mVolume; // 0
    u8 mPan; // 1
    u8 unk2[0x6];
    s32 mChannelIndexTableOffset; // 8
};
