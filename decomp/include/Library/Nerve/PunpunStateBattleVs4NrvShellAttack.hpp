#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PunpunStateBattleVs4NrvShellAttack : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00360AC0 v00
    virtual void executeOnEnd(al::NerveKeeper* a1); // 00360AB8 v04

};
