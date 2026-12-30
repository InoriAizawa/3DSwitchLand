#pragma once

#include "Boss/KoopaSequence.hpp"
#include "Types.hpp"

class Koopa;
class KoopaBattleVibration;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x18 bytes
class KoopaSequenceLast : public KoopaSequence
{
public:
    KoopaSequenceLast(Koopa* koopa, const al::ActorInitInfo& info); // 00180144
    virtual void control(); // 0017FC2C v1C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0017FBF0 v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0017FBE8 v24
    void exeDecide(); // 0017FECC

    bool mIsUseBattleCamera; // 10
    bool mIsUseDashCamera; // 11
    bool mIsBlown; // 12
    u8 unk13[0x1];
    KoopaBattleVibration* mVibration; // 14
};
