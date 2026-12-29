#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BunbunStateBattleVs2NrvKouraAttack : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035E5D0 v00
    virtual void executeOnEnd(al::NerveKeeper* a1); // 0035E5C4 v04

};
