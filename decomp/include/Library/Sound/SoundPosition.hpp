#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_003D6590_0;
namespace al { class SoundPosition; }

// 0x1c bytes, as far as is known
struct S_C_003D6590_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x4];
    s32 unk18; // 18
};

// Where the thing that makes a sound is; a sound emitter works out from it where the sound is heard from.
// 0x4 bytes, as far as is known
class al::SoundPosition
{
public:
    SEAD_RTTI_BASE(al::SoundPosition);
    SoundPosition(); // 001CD4B4
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void update() = 0; // v0C

};
