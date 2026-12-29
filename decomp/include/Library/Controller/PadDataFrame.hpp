#pragma once

#include "Types.hpp"

namespace al { class PadDataFrame; }

// 0x10 bytes, as far as is known
class al::PadDataFrame
{
public:
    s32 unk0; // 0
    u8 unk4[0xc];
};
