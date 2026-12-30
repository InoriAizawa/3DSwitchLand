#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class Koopa;
class KoopaStateTurnJumpNrvTurn;

// Bowser turns to the player with a small jump.
// 0x14 bytes
class KoopaStateTurnJump : public al::NerveStateBase
{
public:
    KoopaStateTurnJump(Koopa* koopa); // 0014DBC8
    virtual void appear(); // 0014DA34 v10

    Koopa* mKoopa; // C
    f32 mTurnDegree; // 10
};

extern KoopaStateTurnJumpNrvTurn sKoopaStateTurnJumpNrvTurn;
