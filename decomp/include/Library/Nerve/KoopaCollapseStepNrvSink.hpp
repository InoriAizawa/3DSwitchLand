#pragma once

#include "Library/Nerve/NerveAction.hpp"

namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class KoopaCollapseStepNrvSink : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 003661AC v00
    virtual const char* getActionName(); // 0036619C v08

};
