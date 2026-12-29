#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace NrvAppearStep { class AppearStepNrvDisappear; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class NrvAppearStep::AppearStepNrvDisappear : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 003508BC v00

};
