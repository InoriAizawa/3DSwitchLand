#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Koopa;
class KoopaStateDashAttack;
class KoopaStateDashAttackNrvAttack;
class KoopaStateDashAttackNrvEnd;
struct S_00280278;
struct S_00280278_68;

// 0x6c bytes, as far as is known
struct S_00280278
{
    u8 unk0[0x68];
    S_00280278_68* unk68; // 68
};

// 0x14 bytes, as far as is known
struct S_00280278_68
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// Bowser runs to a point in front of the player and swings; the swing depends on the side the player is on.
// 0x20 bytes
class KoopaStateDashAttack : public al::NerveStateBase
{
public:
    KoopaStateDashAttack(Koopa* koopa); // 00195C44
    virtual void appear(); // 00195980 v10
    virtual void kill(); // 00195974 v14

    Koopa* mKoopa; // C
    sead::Vector3f mStartTrans; // 10
    bool mIsReverse; // 1C
    u8 unk1D[0x3];
};

namespace rp { sead::Vector3f& getKoopaLastSwitchTrans(Koopa* koopa); } // 00280278

extern KoopaStateDashAttackNrvAttack sKoopaStateDashAttackNrvAttack;
extern KoopaStateDashAttackNrvEnd sKoopaStateDashAttackNrvEnd;
