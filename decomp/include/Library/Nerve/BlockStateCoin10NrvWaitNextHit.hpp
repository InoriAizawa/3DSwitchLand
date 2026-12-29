#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// The time for more hits runs on while the block waits for the next one.
// 0x4 bytes, as far as is known
class BlockStateCoin10NrvWaitNextHit : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00364E74 v00

};
