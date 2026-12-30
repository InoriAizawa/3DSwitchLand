#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BeatBlockHolderNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 001560C4 v00

};
