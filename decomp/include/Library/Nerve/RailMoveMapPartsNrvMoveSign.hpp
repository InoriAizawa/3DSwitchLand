#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class RailMoveMapPartsNrvMoveSign : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003646F8 v00
    virtual const char* vf08(); // 003646E4 v08

};
