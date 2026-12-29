#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class Koopa;
class KoopaStateDashNrvDash;

// Bowser runs along the path to the player, faster when far away.
// 0x10 bytes
class KoopaStateDash : public al::NerveStateBase
{
public:
    KoopaStateDash(Koopa* koopa); // 0014D00C
    virtual void appear(); // 0014CE74 v10

    Koopa* mKoopa; // C
};

extern KoopaStateDashNrvDash sKoopaStateDashNrvDash;
