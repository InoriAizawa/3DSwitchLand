#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KoopaCollapseStepNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00366234 v00
    virtual const char* vf08(); // 00366224 v08

};
