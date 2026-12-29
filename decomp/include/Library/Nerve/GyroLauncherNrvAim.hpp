#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class GyroLauncherNrvAim;
class GyroLauncherNrvFly;
struct S_0013AE7C_A8;
struct S_0013AE7C_A8_4;
namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
struct S_0013AE7C_A8
{
    u8 unk0[0x4];
    S_0013AE7C_A8_4* unk4; // 4
};

// 0x38 bytes, as far as is known
struct S_0013AE7C_A8_4
{
    u8 unk0[0x14];
    sead::Vector3f unk14; // 14
    sead::Vector3f unk20; // 20
    sead::Vector3f unk2C; // 2C
};

// 0x4 bytes, as far as is known
class GyroLauncherNrvAim : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00359068 v00

};

namespace rp { bool endForceShowCounterCoin(); } // 001546F8
namespace rp { void hideCounterCoin(); } // 0015472C
namespace rp { void endCannonScope(); } // 002CCA18
namespace rp { void startCannonScope(); } // 002CCDC8

extern GyroLauncherNrvFly sGyroLauncherNrvFly;
extern sead::Vector3f sGyroLauncherLaunchOffset;
