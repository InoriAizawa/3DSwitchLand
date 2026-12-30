#pragma once

#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

namespace rp { void appearBreakModel(al::LiveActor* actor); } // 00270E6C
namespace al { void addRotateY(al::LiveActor* actor, f32 degree); } // 00270E94
namespace al { bool tryGetArg6(f32* arg, const al::ActorInitInfo& info); } // 00270ED0
namespace al { bool tryGetArg4(f32* arg, const al::ActorInitInfo& info); } // 00270EE4
