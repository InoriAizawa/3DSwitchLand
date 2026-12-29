#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BarrelNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0012DCEC v00
    virtual const char* vf08(); // 00356A74 v08

};
