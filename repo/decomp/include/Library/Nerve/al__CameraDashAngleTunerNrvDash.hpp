#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class CameraDashAngleTunerNrvDash; }
namespace al { class CameraDashAngleTunerNrvDashEnd; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::CameraDashAngleTunerNrvDash : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036B088 v00

};

extern al::CameraDashAngleTunerNrvDashEnd sCameraDashAngleTunerNrvDashEnd;
