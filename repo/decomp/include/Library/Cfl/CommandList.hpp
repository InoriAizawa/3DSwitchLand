#pragma once

#include "Types.hpp"

namespace cfl { class CommandList; }

// 0x1c bytes, as far as is known
class cfl::CommandList
{
public:
    s32 mCommandList; // 0
    s32 mCommands; // 4
    u8 unk8[0x14];
};
