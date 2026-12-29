#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CollapseMapPartsNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00361574 v00
    virtual const char* getActionName(); // 00361564 v08

};
