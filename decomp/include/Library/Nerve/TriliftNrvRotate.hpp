#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class TriliftNrvRotate : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034C834 v00
    virtual const char* getActionName(); // 0034C824 v08

};
