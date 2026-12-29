#pragma once

#include "Library/Nerve/NerveAction.hpp"

namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class CollapseBreakMapPartsNrvFall : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 0036C5E0 v00
    virtual const char* getActionName(); // 0036C5D0 v08

};
