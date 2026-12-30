#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class ClockMapPartsNrvWait;
class CoinNrvTimeUp;
class CoinNrvWait;
struct S_C_003BD45C_6C;
namespace al { class NerveKeeper; }

// 0x10 bytes, as far as is known
struct S_C_003BD45C_6C
{
    s32* unk0; // 0
    u8 unk4[0x5];
    u8 unk9; // 9
    u8 unkA[0x2];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
class ClockMapPartsNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035A658 v00
    virtual const char* getName(); // 0035A648 v08

};

extern CoinNrvWait sCoinNrvWait;
extern CoinNrvTimeUp sCoinNrvTimeUp;
