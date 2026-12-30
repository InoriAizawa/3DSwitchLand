#pragma once

#include "Library/Nerve/NerveTypes.hpp"

namespace al { class CameraDashAngleTunerNrvDashStart; }
namespace al { class CameraDashAngleTunerNrvWait; }
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class al::CameraDashAngleTunerNrvWait : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036B0B8 v00

};

extern al::CameraDashAngleTunerNrvDashStart sCameraDashAngleTunerNrvDashStart;
