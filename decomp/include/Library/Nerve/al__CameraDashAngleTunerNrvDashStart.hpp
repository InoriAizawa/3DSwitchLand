#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class CameraDashAngleTunerNrvDash; }
namespace al { class CameraDashAngleTunerNrvDashStart; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::CameraDashAngleTunerNrvDashStart : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036B0E8 v00

};

extern al::CameraDashAngleTunerNrvDash sCameraDashAngleTunerNrvDash;
