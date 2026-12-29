#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class GroupItemLocationInfo; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::GroupItemLocationInfo
{
public:
    u32 mFileId; // 0
    s32 mAddress; // 4
};
