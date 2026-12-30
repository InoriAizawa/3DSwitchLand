#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// Loads while the number of lives left is shown.
// 0x4 bytes, as far as is known
class ProductStateCourseSelectNrvLoadMiss : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00371C6C v00

};
