#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KickStoneNrvSink : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034E7B4 v00
    virtual const char* vf08(); // 0034E7A4 v08

};
