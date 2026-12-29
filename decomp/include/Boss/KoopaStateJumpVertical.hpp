#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class Koopa;
class KoopaStateJumpVerticalNrvStart;

// Bowser jumps up to the next place; landing there turns on the switch of the move point.
// 0x10 bytes
class KoopaStateJumpVertical : public al::NerveStateBase
{
public:
    KoopaStateJumpVertical(Koopa* koopa); // 001A3540
    virtual void appear(); // 001A352C v10

    Koopa* mKoopa; // C
};

extern KoopaStateJumpVerticalNrvStart sKoopaStateJumpVerticalNrvStart;
