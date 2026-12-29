#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class NerveKeeper; }

// Loads the scene in which Luigi is freed, after the last course of the first special world.
// 0x4 bytes, as far as is known
class ProductStateCourseSelectNrvLoadDemo : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 001B5774 v00

};
