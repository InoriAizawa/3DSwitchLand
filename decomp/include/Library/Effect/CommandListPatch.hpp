#pragma once

#include "Types.hpp"

namespace al { class CommandListPatch; }

// 0xc bytes, as far as is known
class al::CommandListPatch
{
public:
    u32* mAddress; // 0
    s32 mCommandList; // 4
    s32 mRequestIndex; // 8
};
