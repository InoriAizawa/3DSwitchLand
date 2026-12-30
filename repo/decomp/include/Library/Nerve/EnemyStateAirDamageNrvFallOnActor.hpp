#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class EnemyStateAirDamageNrvLand;
class EnemyStateAirDamageNrvLandDie;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class EnemyStateAirDamageNrvFallOnActor : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036BC60 v00

};

extern EnemyStateAirDamageNrvLand sEnemyStateAirDamageNrvLand;
extern EnemyStateAirDamageNrvLandDie sEnemyStateAirDamageNrvLandDie;
