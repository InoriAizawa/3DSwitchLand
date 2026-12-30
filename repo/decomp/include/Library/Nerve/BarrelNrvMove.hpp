#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BarrelNrvMove : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003569A8 v00
    virtual const char* getActionName(); // 00356998 v08

};
