#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// Something hit the flag that can't take it, for example a stone that was kicked.
// 0x4 bytes, as far as is known
class RestartObjNrvShakeBefore : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035323C v00

};
