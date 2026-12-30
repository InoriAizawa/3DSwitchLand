#pragma once

#include "Boss/KoopaSequence.hpp"
#include "Types.hpp"

class Koopa;
class KoopaSequenceLv2NrvDemoBattleEnd;
class KoopaSequenceLv2NrvDemoBattleMiddle;
class KoopaSequenceLv2NrvDemoBattleStart;
class KoopaSequenceLv2NrvFireLong;
class KoopaSequenceLv2NrvFireNear;
class KoopaSequenceLv2NrvJump;
class KoopaSequenceLv2NrvTailAttack;
class KoopaSequenceLv2NrvTurn;
class KoopaSequenceLv2NrvWait;
namespace al { class HitSensor; }

// The second castle's fight: like the first, and he hits with his tail when the player is behind him.
// 0x14 bytes
class KoopaSequenceLv2 : public KoopaSequence
{
public:
    KoopaSequenceLv2(Koopa* koopa); // 0016EC84
    virtual void appear(); // 0016EB40 v10
    virtual void control(); // 0016EB60 v1C
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0016EB04 v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0016EAFC v24

    bool mIsUseBattleCamera; // 10
    u8 unk11[0x3];
};

extern KoopaSequenceLv2NrvWait sKoopaSequenceLv2NrvWait;
extern KoopaSequenceLv2NrvDemoBattleStart sKoopaSequenceLv2NrvDemoBattleStart;
extern KoopaSequenceLv2NrvDemoBattleMiddle sKoopaSequenceLv2NrvDemoBattleMiddle;
extern KoopaSequenceLv2NrvDemoBattleEnd sKoopaSequenceLv2NrvDemoBattleEnd;
extern KoopaSequenceLv2NrvTailAttack sKoopaSequenceLv2NrvTailAttack;
extern KoopaSequenceLv2NrvFireNear sKoopaSequenceLv2NrvFireNear;
extern KoopaSequenceLv2NrvFireLong sKoopaSequenceLv2NrvFireLong;
extern KoopaSequenceLv2NrvJump sKoopaSequenceLv2NrvJump;
extern KoopaSequenceLv2NrvTurn sKoopaSequenceLv2NrvTurn;
