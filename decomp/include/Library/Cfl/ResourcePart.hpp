#pragma once

#include "Types.hpp"

namespace cfl { class ResourcePart; }

// 0x8 bytes, as far as is known
class cfl::ResourcePart
{
public:
    u16 mNum; // 0
    u8 unk2[0x2];
    s32 mOffset; // 4
};
