#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// No code uses this nerve; it does nothing.
// 0x4 bytes, as far as is known
class C_003C1724 : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00367628 v00

};
