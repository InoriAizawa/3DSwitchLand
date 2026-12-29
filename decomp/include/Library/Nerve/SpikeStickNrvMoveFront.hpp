#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SpikeStickNrvMoveFront : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003534EC v00
    virtual const char* vf08(); // 003534D8 v08

};
