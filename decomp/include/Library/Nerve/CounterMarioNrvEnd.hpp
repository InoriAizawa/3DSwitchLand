#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CounterMarioNrvHide;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CounterMarioNrvEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035767C v00

};

extern CounterMarioNrvHide sCounterMarioNrvHide;
