#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class GroupFileExtraInfoBlock; } } }
namespace nw { namespace snd { namespace internal { class GroupItemExtraInfo; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::GroupItemExtraInfo
{
public:
    u32 mItemId; // 0
    u32 mLoadFlag; // 4
};

// 0x4 bytes, as far as is known
class nw::snd::internal::GroupFileExtraInfoBlock
{
public:
    u32 mItemNum; // 0
};
