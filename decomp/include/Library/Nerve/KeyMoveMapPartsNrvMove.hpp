#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KeyMoveMapPartsNrvMove : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0015E5A4 v00
    virtual const char* vf08(); // 0035F4B8 v08

};
