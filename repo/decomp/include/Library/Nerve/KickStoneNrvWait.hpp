#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KickStoneNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034E83C v00
    virtual const char* vf08(); // 0034E82C v08

};
