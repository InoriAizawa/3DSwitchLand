#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KoopaStateDemoBlowDamageNrvFlinch : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036873C v00

};
