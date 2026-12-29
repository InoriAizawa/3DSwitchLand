#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class SoundArchiveAccessor; }

// Turns the names of sounds into numbers and back, with the sound archive that is loaded.
// 0x4 bytes, as far as is known
class al::SoundArchiveAccessor
{
public:
    virtual void vf00(); // 001C7BE0 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual const char* getSoundName(s32 soundId); // 00336A28 v08
    virtual s32 getSoundId(const sead::SafeString& name); // 00331604 v0C
    virtual s32 getSoundPlayerId(s32 soundId); // 00336A70 v10

};
