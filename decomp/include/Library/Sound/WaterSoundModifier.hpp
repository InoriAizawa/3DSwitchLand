#pragma once

#include "Types.hpp"

struct S_0018B718;
struct S_0018B718_0;
namespace al { class Se; }
namespace al { class SoundVolumeControlHolder; }
namespace al { class WaterSoundModifier; }

// 0x4 bytes, as far as is known
struct S_0018B718
{
    S_0018B718_0* unk0; // 0
};

// 0x58 bytes, as far as is known
struct S_0018B718_0
{
    u8 unk0[0x44];
    s32 unk44; // 44
    u8 unk48[0xc];
    s32 unk54; // 54
};

// Sends the sounds to one set of effect mixers above the water and to another below it.
// 0xc bytes
class al::WaterSoundModifier
{
public:
    WaterSoundModifier(); // 0018B850
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void modify(al::Se* se); // 0018B718 v08
    void setInWater(bool isInWater); // 0018B620

    al::SoundVolumeControlHolder* mAboveWaterControls; // 4
    al::SoundVolumeControlHolder* mUnderWaterControls; // 8
};
