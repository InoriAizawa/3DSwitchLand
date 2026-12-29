#pragma once

#include "Boss/KoopaSequence.hpp"
#include "Types.hpp"

class Koopa;
class KoopaSequenceLv1NrvDemoBattleEnd;
class KoopaSequenceLv1NrvDemoBattleMiddle;
class KoopaSequenceLv1NrvDemoBattleStart;
class KoopaSequenceLv1NrvFireLong;
class KoopaSequenceLv1NrvFireNear;
class KoopaSequenceLv1NrvJump;
class KoopaSequenceLv1NrvTurn;
class KoopaSequenceLv1NrvWait;
namespace al { class HitSensor; }

// The first castle's fight: only fire and jumps.
// 0x14 bytes
class KoopaSequenceLv1 : public KoopaSequence
{
public:
    KoopaSequenceLv1(Koopa* koopa); // 0016E958
    virtual void appear(); // 0016E830 v10
    virtual void control(); // 0016E850 v1C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0016E7F4 v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0016E7EC v24

    bool mIsUseBattleCamera; // 10
    u8 unk11[0x3];
};

extern KoopaSequenceLv1NrvWait sKoopaSequenceLv1NrvWait;
extern KoopaSequenceLv1NrvDemoBattleStart sKoopaSequenceLv1NrvDemoBattleStart;
extern KoopaSequenceLv1NrvDemoBattleMiddle sKoopaSequenceLv1NrvDemoBattleMiddle;
extern KoopaSequenceLv1NrvDemoBattleEnd sKoopaSequenceLv1NrvDemoBattleEnd;
extern KoopaSequenceLv1NrvFireNear sKoopaSequenceLv1NrvFireNear;
extern KoopaSequenceLv1NrvFireLong sKoopaSequenceLv1NrvFireLong;
extern KoopaSequenceLv1NrvJump sKoopaSequenceLv1NrvJump;
extern KoopaSequenceLv1NrvTurn sKoopaSequenceLv1NrvTurn;
