#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003D6DD8_0;
namespace al { class SeEmitterSourceFactory; }
namespace al { class SoundEmitter; }
namespace al { class SoundPosition; }
namespace al { class SoundSource; }

// 0x1c bytes, as far as is known
class al::SoundSource
{
public:
    s32 unk0; // 0
    const char* mName; // 4
    u8 unk8[0x4];
    sead::SafeString unkC; // C
    sead::SafeString unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_C_003D6DD8_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
class al::SeEmitterSourceFactory
{
public:
    SeEmitterSourceFactory(); // 001DA390
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual al::SoundEmitter* createEmitter(al::SoundPosition* position, al::SoundSource* source); // 00334834 v08
    virtual const char* getDefaultSourceName(); // 00334E70 v0C

    const char* mDefaultSourceName; // 4
};
