#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class Koopa;
class KoopaStateFallNrvFall;

// The start of the last fight: Bowser falls onto his first place.
// 0x10 bytes
class KoopaStateFall : public al::NerveStateBase
{
public:
    KoopaStateFall(Koopa* koopa); // 0014D084
    virtual void appear(); // 0014D058 v10

    Koopa* mKoopa; // C
};

extern KoopaStateFallNrvFall sKoopaStateFallNrvFall;
