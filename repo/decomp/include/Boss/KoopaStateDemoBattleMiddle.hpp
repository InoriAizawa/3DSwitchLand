#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class Koopa;
class KoopaStateDemoBattleMiddleNrvRoar;

// Bowser roars in the middle of the battle.
// 0x10 bytes
class KoopaStateDemoBattleMiddle : public al::NerveStateBase
{
public:
    KoopaStateDemoBattleMiddle(Koopa* koopa); // 00195CC4
    virtual void appear(); // 00195CB0 v10

    Koopa* mKoopa; // C
};

extern KoopaStateDemoBattleMiddleNrvRoar sKoopaStateDemoBattleMiddleNrvRoar;
