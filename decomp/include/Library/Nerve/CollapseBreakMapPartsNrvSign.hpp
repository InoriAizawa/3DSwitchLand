#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CollapseBreakMapPartsNrvSign : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036C6F4 v00
    virtual const char* vf08(); // 0036C6E4 v08

};
