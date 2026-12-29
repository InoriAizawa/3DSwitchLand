#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class Koopa;
class KoopaSequence;
struct S_0025A690_64;
struct S_0025A700_64;
struct S_0025A73C_68;
struct S_0025A748_68;
namespace al { class HitSensor; }
namespace al { class JointLookAtController; }

// 0x4 bytes, as far as is known
struct S_0025A690_64
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0025A700_64
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0025A73C_68
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x28 bytes, as far as is known
struct S_0025A748_68
{
    u8 unk0[0x24];
    al::JointLookAtController* unk24; // 24
};

// What Bowser does in one of his fights: every nerve is one of his moves.
// 0x10 bytes, as far as is known
class KoopaSequence : public al::NerveStateBase
{
public:
    KoopaSequence(const char* name, Koopa* koopa); // 0025A670
    virtual void appear(); // 0025A82C v10
    virtual void kill(); // 00143020 v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other) = 0; // v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self) = 0; // v24

    Koopa* mKoopa; // C
};
