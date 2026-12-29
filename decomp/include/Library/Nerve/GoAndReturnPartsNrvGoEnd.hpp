#pragma once

#include "Library/Nerve/NerveAction.hpp"

namespace al { class NerveKeeper; }

// 0x8 bytes, as far as is known
class GoAndReturnPartsNrvGoEnd : public al::NerveAction
{
public:
    virtual void execute(al::NerveKeeper* nerveKeeper); // 003622C4 v00
    virtual const char* getActionName(); // 003622B4 v08

};
