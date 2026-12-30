#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class Koopa;
class KoopaStateTailAttackNrvAttack;

// Bowser swings his tail; it can hurt from the 26th frame on.
// 0x10 bytes
class KoopaStateTailAttack : public al::NerveStateBase
{
public:
    KoopaStateTailAttack(Koopa* koopa); // 0016F318
    virtual void appear(); // 0016F2F8 v10
    virtual void kill(); // 0016F2D0 v14

    Koopa* mKoopa; // C
};

extern KoopaStateTailAttackNrvAttack sKoopaStateTailAttackNrvAttack;
