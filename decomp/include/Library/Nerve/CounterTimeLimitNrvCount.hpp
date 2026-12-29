#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class CounterTimeLimitNrvCount;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CounterTimeLimitNrvCount : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003647B0 v00

};

namespace rp { void advanceStageTime(s32 step); } // 00176A98
