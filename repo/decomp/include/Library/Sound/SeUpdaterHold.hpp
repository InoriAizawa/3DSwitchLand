#pragma once

#include "Types.hpp"

struct S_001E94A8_0;
struct S_00336DD4_20;
struct S_00336DD4_20_0;
namespace al { class Se; }
namespace al { class SeUpdaterHold; }

// 0x50 bytes, as far as is known
struct S_001E94A8_0
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

// 0x8 bytes, as far as is known
struct S_00336DD4_20_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00336DD4_20
{
    S_00336DD4_20_0* unk0; // 0
};

// Counts a held sound's frames down and stops it at the end; pauses it while its user is not updated.
// 0x4 bytes, as far as is known
class al::SeUpdaterHold
{
public:
    virtual void vf00(); // 001E94DC v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void update(al::Se* se); // 00336DD4 v08
    virtual void updateBySound(al::Se* se); // 001E94A8 v0C

};
