#pragma once

#include "Library/Nerve/NerveAction.hpp"

namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class GoAndReturnPartsNrvActivate : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 0036238C v00
    virtual const char* getActionName(); // 00362378 v08

};
