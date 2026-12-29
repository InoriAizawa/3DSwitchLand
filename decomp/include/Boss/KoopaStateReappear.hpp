#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class Koopa;
class KoopaStateReappearNrvSearch;

// Bowser comes back after he was blown away: he jumps to a place near the player.
// 0x10 bytes
class KoopaStateReappear : public al::NerveStateBase
{
public:
    KoopaStateReappear(Koopa* koopa); // 001A2FCC
    virtual void appear(); // 001A2F84 v10

    Koopa* mKoopa; // C
};

extern KoopaStateReappearNrvSearch sKoopaStateReappearNrvSearch;
