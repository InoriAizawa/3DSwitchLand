#pragma once

#include "Types.hpp"

struct S_C_003D69E8_0;
namespace al { class SoundDirector; }
namespace al { class SoundLimiter; }

// 0x10 bytes, as far as is known
struct S_C_003D69E8_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// Decides which sounds have to stop or stay silent when too many play.
// 0x4 bytes, as far as is known
class al::SoundLimiter
{
public:
    SoundLimiter(); // 001D24D4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void limit(al::SoundDirector* director); // 001D24C8 v08
    virtual void doLimit(al::SoundDirector* director) = 0; // v0C

};
