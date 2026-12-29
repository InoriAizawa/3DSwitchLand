#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class PoleGoalNrvJump;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PoleGoalNrvTurn : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00317838 v00

};

extern PoleGoalNrvJump sPoleGoalNrvJump;
