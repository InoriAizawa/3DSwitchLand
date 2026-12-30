#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class BrosWeaponHolder;
class HammerBrosStateAttack;
class HammerBrosStateAttackNrvAttack;
class HammerBrosStateAttackParam;
struct S_C_003CFAC0_10;
namespace al { class LiveActor; }

// 0x10 bytes, as far as is known
struct S_C_003CFAC0_10
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// Two throws of a Hammer Bro, one from each hand, with a pause between them.
// 0x1c bytes
class HammerBrosStateAttack : public al::NerveStateBase
{
public:
    HammerBrosStateAttack(al::LiveActor* actor, BrosWeaponHolder* hammerHolder); // 0019D568
    virtual void appear(); // 0019D2D4 v10
    virtual void kill(); // 0019D298 v14
    void exeAttack(); // 0019D404
    void exeWait(); // 0019D314

    al::LiveActor* mActor; // C
    HammerBrosStateAttackParam* mParam; // 10
    BrosWeaponHolder* mHammerHolder; // 14
    bool mIsInvalidClipping; // 18
    u8 unk19[0x3];
};

extern HammerBrosStateAttackNrvAttack sHammerBrosStateAttackNrvAttack;
