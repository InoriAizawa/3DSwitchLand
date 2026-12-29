#pragma once

#include "Library/Nerve/NerveAction.hpp"

namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class GoAndReturnPartsNrvReturnEnd : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 003623F4 v00
    virtual const char* getActionName(); // 003623E0 v08

};
