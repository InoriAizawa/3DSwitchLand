#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// After each part of the rail: fires if the player is near, walks on after 30 steps.
// 0x4 bytes, as far as is known
class MeragonNrvSearch : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0034BE9C v00

};
