#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class CounterMarioNrvWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CounterMarioNrvFlash : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00357738 v00

};

extern CounterMarioNrvWait sCounterMarioNrvWait;
