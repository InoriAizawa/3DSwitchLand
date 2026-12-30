#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class InkOnScreenNrvEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035AE1C v00
    virtual const char* getActionName(); // 0035AE10 v08

};
