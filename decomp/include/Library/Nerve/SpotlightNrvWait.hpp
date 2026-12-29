#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SpotlightNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034F620 v00
    virtual void executeOnEnd(al::NerveKeeper* a1); // 0034F608 v04

};
