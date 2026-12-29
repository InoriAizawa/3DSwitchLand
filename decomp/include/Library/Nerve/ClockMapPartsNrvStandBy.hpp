#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class ClockMapPartsNrvStandBy : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035A72C v00
    virtual const char* vf08(); // 0035A71C v08

};
