#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CollapseBreakMapPartsNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036C7FC v00
    virtual const char* vf08(); // 0036C7EC v08

};
