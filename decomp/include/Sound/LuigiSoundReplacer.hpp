#pragma once

#include "Library/Nw/SoundStartable.hpp"
#include "Library/Sound/SoundReplacer.hpp"
#include "Types.hpp"

class LuigiSoundReplacer;
class PlayerSoundBank;
struct S_003448C8_0;
namespace al { class SoundReplaceTarget; }

// The side of a sound effect that a sound replacer sees: its functions give the player id (0C) and the sound id (10) and set what is started differently (08).
// 0x4 bytes, as far as is known
class al::SoundReplaceTarget
{
public:
    S_003448C8_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_003448C8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// Plays Luigi's sounds instead of Mario's.
// 0xc4 bytes, as far as is known
class LuigiSoundReplacer : public al::SoundReplacer
{
public:
    LuigiSoundReplacer(); // 00211B5C
    ~LuigiSoundReplacer(); // 002D2A38
    virtual void replace(al::SoundReplaceTarget* sound); // 003448C8 v08

    nw::snd::SoundStartInfo mStartInfos[4]; // 4
};

extern PlayerSoundBank sPlayerSoundBanks[4];
