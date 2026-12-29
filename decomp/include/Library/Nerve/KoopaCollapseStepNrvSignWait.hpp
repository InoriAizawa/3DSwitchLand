#pragma once

#include "Library/Nerve/NerveAction.hpp"

namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class KoopaCollapseStepNrvSignWait : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 003662C8 v00
    virtual const char* getActionName(); // 003662B4 v08

};
