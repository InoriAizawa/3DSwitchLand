#pragma once

#include "Library/Nerve/NerveAction.hpp"

namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class KoopaCollapseStepNrvFallWait : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 00366280 v00
    virtual const char* getActionName(); // 0036626C v08

};
