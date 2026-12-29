#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class CameraDashAngleTunerNrvDashEnd; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::CameraDashAngleTunerNrvDashEnd : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036B16C v00

};
