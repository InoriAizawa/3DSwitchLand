#pragma once

#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class ByamlIter; }
namespace al { class EffectSystem; }
namespace al { class ExecuteDirector; }
namespace al { class LayoutInitInfo; }
namespace al { class LiveActor; }

// What an actor is handed at init: where the stage file places it, and the systems to sign up with.
// 0x18 bytes, as far as is known
class al::ActorInitInfo
{
public:
    ActorInitInfo(); // 00276C34
    void initViewIdHost(al::ByamlIter* placementInfo, const al::ActorInitInfo& hostInfo); // 0026AC98
    void init(const al::ByamlIter& placementInfo, al::LayoutInitInfo* layoutInitInfo, al::ExecuteDirector* executeDirector, al::EffectSystem* effectSystem); // 001C32A0
    void initViewIdHostActor(const al::ActorInitInfo& info, al::LiveActor* actor); // 001C3254

    al::ByamlIter* mPlacementInfo; // 0
    al::LayoutInitInfo* mLayoutInitInfo; // 4
    al::ExecuteDirector* mExecuteDirector; // 8
    s32 unkC; // C
    al::EffectSystem* mEffectSystem; // 10
    s32 mClippingViewId; // 14
};

namespace al { void initExecutorDefault(al::LiveActor* actor, const al::ActorInitInfo& info); } // 001DCF2C
