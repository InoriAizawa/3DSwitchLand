#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class CameraVerticalAbsorberNrvAbsorb; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::CameraVerticalAbsorberNrvAbsorb : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036F9A0 v00

};
