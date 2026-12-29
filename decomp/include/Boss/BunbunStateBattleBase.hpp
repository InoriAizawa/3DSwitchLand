#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Bunbun;
class BunbunStateBattleBase;
struct S_00168C4C;
struct S_00168C4C_0;
namespace al { class HitSensor; }

// 0x4 bytes, as far as is known
struct S_00168C4C
{
    S_00168C4C_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00168C4C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
class BunbunStateBattleBase : public al::NerveStateBase
{
public:
    BunbunStateBattleBase(const sead::SafeString& name, Bunbun* bunbun); // 00168C4C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other) = 0; // v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self) = 0; // v24
    virtual bool isDiePressDown() = 0; // v28
    virtual bool isLifeZero() = 0; // v2C
    virtual bool isKouraAttack() = 0; // v30

    Bunbun* mBunbun; // C
};
