#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class Koopa;

// The player pressed the switch: Koopa runs there, the bridge breaks and he falls. A false Bowser shows what he really is.
// 0x10 bytes
class KoopaStateDemoBattleEnd : public al::NerveStateBase
{
public:
    KoopaStateDemoBattleEnd(Koopa* koopa); // 00189AEC
    virtual void appear(); // 00189740 v10
    virtual void kill(); // 00189708 v14
    virtual void control(); // 001898C0 v1C
    void exeRun(); // 001897B4
    void exeTrueForm(); // 001898CC

    Koopa* mKoopa; // C
};
