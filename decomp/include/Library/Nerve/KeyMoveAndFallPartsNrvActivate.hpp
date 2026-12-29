#pragma once

#include "Library/Nerve/NerveAction.hpp"

namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class KeyMoveAndFallPartsNrvActivate : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 0036A55C v00
    virtual const char* getActionName(); // 0036A548 v08

};
