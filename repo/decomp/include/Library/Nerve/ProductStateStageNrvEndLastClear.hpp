#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// The last course is cleared: the ending follows.
// 0x4 bytes, as far as is known
class ProductStateStageNrvEndLastClear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00366DF8 v00

};
