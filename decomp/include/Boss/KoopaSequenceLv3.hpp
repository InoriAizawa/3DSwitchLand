#pragma once

#include "Boss/KoopaSequence.hpp"
#include "Types.hpp"

class Koopa;
namespace al { class HitSensor; }

// 0x14 bytes
class KoopaSequenceLv3 : public KoopaSequence
{
public:
    KoopaSequenceLv3(Koopa* koopa); // 0016F0D0
    virtual void appear(); // 0016EF8C v10
    virtual void control(); // 0016EFAC v1C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0016EE5C v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0016EE54 v24
    void decideNextNerve(); // 0016EE98

    bool mIsUseBattleCamera; // 10
    u8 unk11[0x3];
};
