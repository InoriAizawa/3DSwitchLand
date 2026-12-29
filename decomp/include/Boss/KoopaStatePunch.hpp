#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Types.hpp"

class Koopa;
class KoopaStatePunch;
class KoopaStatePunchNrvPunch;
class KoopaStatePunchNrvPunchStart;
struct S_00328A24_6C;
struct S_00328A48_6C;
namespace al { class ParabolicPath; }

// 0x38 bytes, as far as is known
struct S_00328A24_6C
{
    u8 unk0[0x1c];
    S_00269600 unk1C; // 1C
    u8 unk2C[0xc];
};

// 0x38 bytes, as far as is known
struct S_00328A48_6C
{
    u8 unk0[0x4];
    al::ParabolicPath* unk4; // 4
    u8 unk8[0x8];
    sead::Vector3f unk10; // 10
    u8 unk1C[0x10];
    sead::Vector3f unk2C; // 2C
};

// Bowser jumps to the next move point and punches the floor there, which sends out the beam and turns on the point's switch.
// 0x10 bytes
class KoopaStatePunch : public al::NerveStateBase
{
public:
    KoopaStatePunch(Koopa* koopa); // 0015EF9C
    virtual void appear(); // 0015EF88 v10

    Koopa* mKoopa; // C
};

namespace rp { void calcKoopaJumpQuat(sead::Quatf* outQuat, Koopa* koopa, f32 rate); } // 00328A24
namespace rp { void calcKoopaJumpTrans(sead::Vector3f* outTrans, Koopa* koopa, f32 rate); } // 00328A48

extern KoopaStatePunchNrvPunchStart sKoopaStatePunchNrvPunchStart;
extern KoopaStatePunchNrvPunch sKoopaStatePunchNrvPunch;
