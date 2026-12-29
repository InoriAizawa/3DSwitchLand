#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class DemoEndRollNrvLetter;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class DemoEndRollNrvFadeOut : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00361A78 v00

};

extern DemoEndRollNrvLetter sDemoEndRollNrvLetter;
