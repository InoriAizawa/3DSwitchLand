#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class CoinRingNrvTimeUp;
struct S_C_003BD778_60;
struct S_C_003BD778_60_0;
namespace al { class NerveKeeper; }

// 0x58 bytes, as far as is known
struct S_C_003BD778_60
{
    S_C_003BD778_60_0* unk0; // 0
    u8 unk4[0x50];
    s8 unk54; // 54
    u8 unk55[0x3];
};

// 0x10 bytes, as far as is known
struct S_C_003BD778_60_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
class CoinRingNrvTimeUp : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034CACC v00

};
