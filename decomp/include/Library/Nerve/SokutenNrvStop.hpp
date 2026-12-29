#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// It has no cell to go to.
// 0x4 bytes, as far as is known
class SokutenNrvStop : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034C730 v00

};
