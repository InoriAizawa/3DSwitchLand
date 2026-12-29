#pragma once

#include "Types.hpp"

class CoinRedNrvAppear;
class CoinRedNrvGot;
class CoinRedNrvTimeUp;
class CoinRedNrvWait;

// 0x10 bytes, as far as is known
struct S_003100AC_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

extern CoinRedNrvAppear sCoinRedNrvAppear;
extern CoinRedNrvWait sCoinRedNrvWait;
extern CoinRedNrvGot sCoinRedNrvGot;
extern CoinRedNrvTimeUp sCoinRedNrvTimeUp;
