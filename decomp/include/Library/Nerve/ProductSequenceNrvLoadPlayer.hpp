#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// Loads the resources of the other brother while the screen is black.
// 0x4 bytes, as far as is known
class ProductSequenceNrvLoadPlayer : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00360518 v00

};
