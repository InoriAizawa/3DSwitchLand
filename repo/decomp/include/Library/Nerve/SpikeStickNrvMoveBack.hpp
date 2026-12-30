#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SpikeStickNrvMoveBack : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003532A4 v00
    virtual const char* getActionName(); // 00353290 v08

};
