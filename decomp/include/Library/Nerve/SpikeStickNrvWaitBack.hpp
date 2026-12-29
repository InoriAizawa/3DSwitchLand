#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SpikeStickNrvWaitBack : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035348C v00
    virtual const char* getActionName(); // 00353478 v08

};
