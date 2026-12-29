#pragma once

#include "Types.hpp"

struct S_0026EE50;
namespace al { class ActorInitInfo; }
namespace al { class ByamlIter; }
namespace al { class IUseEffectKeeper; }
namespace al { class IUseStageSwitch; }

// 0x4 bytes, as far as is known
struct S_0026EE50
{
    s32 unk0; // 0
};

namespace al { void setEffectInWater(al::IUseEffectKeeper* user, bool isInWater); } // 0026EDB4
namespace al { bool initStageSwitchB(al::IUseStageSwitch* user, const al::ActorInitInfo& info); } // 0026EDD4
namespace al { bool tryGetArg2(bool* arg, const al::ActorInitInfo& info); } // 0026EE28
namespace rp { void useMessageWindow(); } // 0026EE3C
namespace al { bool tryGetArg0(s32* arg, const al::ByamlIter& iter); } // 0026EE50
