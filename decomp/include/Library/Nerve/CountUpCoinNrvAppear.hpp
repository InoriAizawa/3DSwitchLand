#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CountUpCoinNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0012B578 v00

};
