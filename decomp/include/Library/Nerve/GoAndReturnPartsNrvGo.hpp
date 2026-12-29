#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class GoAndReturnPartsNrvGo : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0016C1A8 v00
    virtual const char* getActionName(); // 003622A8 v08

};
