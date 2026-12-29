#pragma once

#include "Types.hpp"

namespace al { class Nerve; }
namespace al { class NerveExecutor; }
namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class al::NerveExecutor
{
public:
    NerveExecutor(); // 0027B18C
    virtual al::NerveKeeper* getNerveKeeper(); // 00331518 v00
    virtual ~NerveExecutor(); // 00268E34 v04
    void updateNerve(); // 0027B270
    void initNerve(al::Nerve* nerve, s32 maxStateNum); // 0027B35C

    al::NerveKeeper* mNerveKeeper; // 4
};
