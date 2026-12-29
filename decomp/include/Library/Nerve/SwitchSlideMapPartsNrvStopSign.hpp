#pragma once

#include "Library/Nerve/NerveAction.hpp"

namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class SwitchSlideMapPartsNrvStopSign : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 0036AD60 v00
    virtual const char* getActionName(); // 0036AD4C v08

};
