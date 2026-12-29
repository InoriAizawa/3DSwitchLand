#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// The first fall out of the thrower's hands: until the barrel lies on the ground.
// 0x4 bytes, as far as is known
class BarrelNrvFallFirst : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00356A98 v00
    virtual const char* getActionName(); // 00356A84 v08

};
