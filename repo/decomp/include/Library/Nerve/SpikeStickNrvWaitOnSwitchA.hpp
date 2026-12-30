#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SpikeStickNrvWaitOnSwitchA : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003536EC v00
    virtual const char* vf08(); // 003536D4 v08

};
