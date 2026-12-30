#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PeachNrvCaptivityWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00346C28 v00
    virtual void executeOnEnd(al::NerveKeeper* a1); // 00346C14 v04

};
