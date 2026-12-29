#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class RailMoveMapPartsNrvStandBy : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003646E0 v00
    virtual const char* vf08(); // 003646D0 v08

};
