#pragma once

#include "Library/Nerve/NerveAction.hpp"

namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class SwitchSlideMapPartsNrvMove : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 0036ABB4 v00
    virtual const char* getActionName(); // 0036ABA4 v08

};
