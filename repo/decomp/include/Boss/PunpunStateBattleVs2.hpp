#pragma once

#include "Boss/PunpunStateBattle.hpp"
#include "Types.hpp"

class Punpun;
class PunpunStateBattleVs2Param;
namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// The second fight; here Punpun can also be knocked into the death area.
// 0x44 bytes
class PunpunStateBattleVs2 : public PunpunStateBattle
{
public:
    PunpunStateBattleVs2(Punpun* punpun, const al::ActorInitInfo& info); // 00164E18
    virtual void kill(); // 00164DDC v14
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 00164AD4 v20
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0016477C v24
    virtual bool isDownByTrample(); // 003291D4 v28
    virtual bool isDownByHipDrop(); // 00329230 v2C
    virtual bool isDownInAir(); // 00329180 v30
    virtual bool isDownByDeathArea(); // 00329260 v34
    virtual bool isLookAtPlayer(); // 00329204 v3C
    void updateDown(); // 00213348

    PunpunStateBattleVs2Param* mBattleParam; // 40
};
