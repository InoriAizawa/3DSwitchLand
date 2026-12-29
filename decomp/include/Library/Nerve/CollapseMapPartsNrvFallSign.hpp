#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// Shakes until it falls, if there is no animation for it.
// 0x4 bytes, as far as is known
class CollapseMapPartsNrvFallSign : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00169998 v00
    virtual const char* getActionName(); // 00361604 v08

};
