#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class SuperLeafNrvOnGround;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SuperLeafNrvFallLeaf : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034F6B8 v00

};

extern SuperLeafNrvOnGround sSuperLeafNrvOnGround;
