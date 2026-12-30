#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class SuperLeafNrvWait;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SuperLeafNrvAppearOnSpot : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034F6F8 v00

};

extern SuperLeafNrvWait sSuperLeafNrvWait;
