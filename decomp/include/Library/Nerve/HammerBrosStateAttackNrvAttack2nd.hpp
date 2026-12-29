#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class HammerBrosStateAttackNrvAttack2ndEnd;
class HammerBrosStateAttackNrvAttackEnd;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class HammerBrosStateAttackNrvAttack2nd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036CDC0 v00

};

extern HammerBrosStateAttackNrvAttackEnd sHammerBrosStateAttackNrvAttackEnd;
extern HammerBrosStateAttackNrvAttack2ndEnd sHammerBrosStateAttackNrvAttack2ndEnd;
