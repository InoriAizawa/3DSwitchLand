#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class BankWaveId; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::BankWaveId
{
public:
    u32 mWaveArchiveId; // 0
    s32 mWaveIndex; // 4
};
