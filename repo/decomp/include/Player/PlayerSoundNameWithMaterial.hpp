#pragma once

#include "Types.hpp"

class PlayerCollision;
class PlayerSoundNameWithMaterial;
struct S_C_003D0B8C_4;
struct S_C_003D0B8C_4_0;

// 0x28 bytes, as far as is known
struct S_C_003D0B8C_4_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_C_003D0B8C_4
{
    S_C_003D0B8C_4_0* unk0; // 0
};

// Turns a sound into the one for the ground that the player last stood on, if there is one: its name with "At" and the ground's.
// 0x10 bytes
class PlayerSoundNameWithMaterial
{
public:
    PlayerSoundNameWithMaterial(); // 001A9500
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 convertSoundId(s32 soundId); // 001A93C0 v08

    PlayerCollision* mCollision; // 4
    s32 mSoundCode; // 8
    s32 mFloorCode; // C
};

namespace rp { const char* getFloorCodeName(s32 floorCode); } // 002CCB9C
namespace rp { const char* getSoundCodeName(s32 soundCode); } // 002CCBAC

extern const char* sSoundCodeNames[21];
