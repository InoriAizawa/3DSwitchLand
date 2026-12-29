#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KeyMoveAndFallPartsNrvMove : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0018DC14 v00
    virtual const char* getActionName(); // 0036A3B4 v08

};
