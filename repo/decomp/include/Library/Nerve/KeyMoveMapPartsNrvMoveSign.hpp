#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KeyMoveMapPartsNrvMoveSign : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035F65C v00
    virtual const char* getActionName(); // 0035F648 v08

};
