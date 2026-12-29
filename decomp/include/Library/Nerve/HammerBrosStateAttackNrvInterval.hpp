#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class HammerBrosStateAttackNrvAfterAttack;
class HammerBrosStateAttackNrvAttack2nd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class HammerBrosStateAttackNrvInterval : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036CDB8 v00

};

extern HammerBrosStateAttackNrvAttack2nd sHammerBrosStateAttackNrvAttack2nd;
extern HammerBrosStateAttackNrvInterval sHammerBrosStateAttackNrvInterval;
extern HammerBrosStateAttackNrvAfterAttack sHammerBrosStateAttackNrvAfterAttack;
