#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// One of the states that say how the stage ended; the ProductSequence asks for them to choose what comes next.
// 0x4 bytes, as far as is known
class ProductStateStageNrvEndClear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00366D00 v00

};
