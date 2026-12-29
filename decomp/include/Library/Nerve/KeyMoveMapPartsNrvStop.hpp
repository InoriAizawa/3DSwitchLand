#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KeyMoveMapPartsNrvStop : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035F4D8 v00
    virtual const char* getActionName(); // 0035F4C8 v08

};
