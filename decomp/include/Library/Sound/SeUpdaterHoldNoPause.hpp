#pragma once

#include "Types.hpp"

struct S_001E8B14_20;
struct S_001E8B14_20_0;
namespace al { class Se; }
namespace al { class SeUpdaterHoldNoPause; }

// 0x8 bytes, as far as is known
struct S_001E8B14_20_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001E8B14_20
{
    S_001E8B14_20_0* unk0; // 0
};

// For held sounds with bit flag 8: counts in the sound's own update, so they go on while their user is not updated.
// 0x4 bytes, as far as is known
class al::SeUpdaterHoldNoPause
{
public:
    virtual void vf00(); // 001E8B64 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void update(al::Se* se); // 00336C8C v08
    virtual void updateBySound(al::Se* se); // 001E8B14 v0C

};
