#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class DossunNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00347710 v00

};
