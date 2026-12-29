#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BunbunStateBattleNrvKouraAttack : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00357628 v00
    virtual void executeOnEnd(al::NerveKeeper* a1); // 0035761C v04

};
