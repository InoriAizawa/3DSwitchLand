#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KoopaCollapseStepNrvFall : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003660E4 v00
    virtual const char* vf08(); // 003660D4 v08

};
