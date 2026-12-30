#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class FloaterMapPartsNrvBack : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035EBD0 v00
    virtual const char* getActionName(); // 0035EBC0 v08

};
