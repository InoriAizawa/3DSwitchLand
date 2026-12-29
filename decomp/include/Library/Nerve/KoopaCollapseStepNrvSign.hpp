#pragma once

#include "Library/Nerve/NerveAction.hpp"

namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class KoopaCollapseStepNrvSign : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 0036616C v00
    virtual const char* getActionName(); // 0036615C v08

};
