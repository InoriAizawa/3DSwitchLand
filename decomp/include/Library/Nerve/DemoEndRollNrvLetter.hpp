#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class DemoEndRollNrvCloseWipe;
namespace al { class NerveKeeper; }

// Shows the letter until the player presses A.
// 0x4 bytes, as far as is known
class DemoEndRollNrvLetter : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0016A834 v00

};

extern DemoEndRollNrvCloseWipe sDemoEndRollNrvCloseWipe;
