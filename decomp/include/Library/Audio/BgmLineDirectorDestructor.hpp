#pragma once

#include "Types.hpp"

namespace al { class BgmLine; }

// 0x24 bytes, as far as is known
struct S_001D3E98
{
    s32 unk0; // 0
    u8 unk4[0xc];
    al::BgmLine* unk10; // 10
    al::BgmLine* unk14; // 14
    al::BgmLine* unk18; // 18
    al::BgmLine* unk1C; // 1C
    al::BgmLine* unk20; // 20
};
