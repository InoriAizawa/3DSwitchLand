#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class SuperStarNrvBound;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class SuperStarNrvAppearOnSpot : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034F7B8 v00

};

extern SuperStarNrvBound sSuperStarNrvBound;
