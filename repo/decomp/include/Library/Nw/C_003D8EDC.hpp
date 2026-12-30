#pragma once

#include "Types.hpp"

// 0xc bytes, as far as is known
class C_003D8EDC
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void invalidateData(void* start, void* end) = 0; // v08

    u8 unk4[0x8];
};
