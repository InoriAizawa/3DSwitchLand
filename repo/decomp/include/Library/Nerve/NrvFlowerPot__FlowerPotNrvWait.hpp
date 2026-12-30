#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvFlowerPot { class FlowerPotNrvWait; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvFlowerPot::FlowerPotNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034E4E8 v00

};
