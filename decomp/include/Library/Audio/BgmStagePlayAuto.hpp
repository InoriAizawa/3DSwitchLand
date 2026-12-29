#pragma once

#include "Types.hpp"

struct S_001D3AA0;
struct S_001D3AA0_;
struct S_001D3AD0_8;
namespace al { class BgmLine; }
namespace al { class BgmLineDirector; }
namespace al { class BgmPlayParam; }

// 0xc bytes, as far as is known
struct S_001D3AA0_
{
    u8 unk0[0x8];
    al::BgmLineDirector* unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_001D3AD0_8
{
    u8 unk0[0x18];
    al::BgmLine* unk18; // 18
};

// 0x2c bytes, as far as is known
struct S_001D3AA0
{
    u8 unk0[0x28];
    al::BgmPlayParam* unk28; // 28
};
