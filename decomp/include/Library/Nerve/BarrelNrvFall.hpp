#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class BarrelNrvFall : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00356938 v00
    virtual const char* getActionName(); // 00356928 v08

};
