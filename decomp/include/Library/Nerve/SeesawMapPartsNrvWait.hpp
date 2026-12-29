#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SeesawMapPartsNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00154064 v00
    virtual const char* vf08(); // 0035D994 v08

};
