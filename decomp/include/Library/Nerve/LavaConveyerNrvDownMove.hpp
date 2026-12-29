#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class LavaConveyerNrvDownMove : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003597EC v00
    virtual const char* getActionName(); // 003597D8 v08

};
