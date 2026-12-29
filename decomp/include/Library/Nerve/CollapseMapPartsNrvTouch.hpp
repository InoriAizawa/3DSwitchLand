#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class CollapseMapPartsNrvTouch : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003615CC v00
    virtual const char* getActionName(); // 003615BC v08

};
