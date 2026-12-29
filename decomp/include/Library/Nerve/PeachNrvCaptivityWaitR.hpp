#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PeachNrvCaptivityWaitR : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00346D5C v00
    virtual void executeOnEnd(al::NerveKeeper* a1); // 00346D48 v04

};
