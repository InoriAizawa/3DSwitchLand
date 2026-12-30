#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class KeyMoveMapPartsNrvStandBy : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0035F5DC v00
    virtual const char* vf08(); // 0035F5CC v08

};
