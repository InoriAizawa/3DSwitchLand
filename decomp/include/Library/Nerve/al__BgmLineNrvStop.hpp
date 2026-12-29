#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

struct S_00364D2C;
struct S_C_003AEAB4_4;
namespace al { class BgmLineNrvStop; }
namespace al { class NerveKeeper; }

// 0x14 bytes, as far as is known
struct S_00364D2C
{
    u8 unk0[0x8];
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_C_003AEAB4_4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
class al::BgmLineNrvStop : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00350780 v00

};
