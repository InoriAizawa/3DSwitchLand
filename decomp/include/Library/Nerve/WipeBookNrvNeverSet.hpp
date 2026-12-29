#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// Does nothing; it is asked for, but never set.
// 0x4 bytes, as far as is known
class WipeBookNrvNeverSet : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034E0CC v00

};
