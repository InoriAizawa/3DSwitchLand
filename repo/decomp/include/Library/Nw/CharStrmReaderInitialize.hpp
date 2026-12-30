#pragma once

#include "Types.hpp"

struct S_00343C6C_0;
namespace nw { namespace font { class Font; } }

// 0x3c bytes, as far as is known
struct S_00343C6C_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x4 bytes, as far as is known
class nw::font::Font
{
public:
    S_00343C6C_0* unk0; // 0
};
