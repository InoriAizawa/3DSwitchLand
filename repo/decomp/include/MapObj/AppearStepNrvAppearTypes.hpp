#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvAppearStep { class AppearStepNrvAppear; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvAppearStep::AppearStepNrvAppear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00350868 v00

};
