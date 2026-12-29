#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class FloaterMapPartsNrvAdvance : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035ED5C v00
    virtual const char* getActionName(); // 0035ED4C v08

};
