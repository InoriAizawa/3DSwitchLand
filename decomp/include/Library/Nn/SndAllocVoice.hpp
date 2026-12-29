#pragma once

#include "Types.hpp"

struct S_001F5F58_0;
struct S_001F5F58_10;
namespace nn { namespace snd { class Voice; } }
namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }

// 0x4 bytes, as far as is known
struct S_001F5F58_10
{
    u8 unk0[0x4];
};

// 0x3c bytes, as far as is known
struct S_001F5F58_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

namespace nn { namespace snd { nn::snd::Voice* allocVoice(s32 priority, s32 callback, nw::snd::internal::driver::MultiVoice* callbackArg); } } // 001F5F58
