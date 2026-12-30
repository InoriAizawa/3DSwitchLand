#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class InkOnScreenNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035AE5C v00
    virtual const char* getActionName(); // 0035AE4C v08

};
