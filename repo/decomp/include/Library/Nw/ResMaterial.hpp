#pragma once

#include "Types.hpp"

struct S_0022C148_0;
struct S_0022C148_C;
struct S_0022C148_C_0;
namespace nw { namespace lyt { class ResMaterial; } }

// 0xc bytes, as far as is known
struct S_0022C148_0
{
    u8 unk0[0xc];
};

// 0x14 bytes, as far as is known
struct S_0022C148_C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_0022C148_C
{
    S_0022C148_C_0* unk0; // 0
};

// 0x34 bytes, as far as is known
class nw::lyt::ResMaterial
{
public:
    u8 unk0[0x30];
    s32 unk30; // 30
};
