#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class TriliftNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034C7E8 v00
    virtual const char* getActionName(); // 0034C7D8 v08

};
