#pragma once


namespace al { class ActorInitInfo; }
namespace al { class FunctorBase; }
namespace al { class IUseStageSwitch; }
namespace al { class LiveActor; }

namespace al { void startNerveAction(al::LiveActor* actor, const char* actionName); } // 0027FBD8
namespace al { bool listenStageSwitchOnA(al::IUseStageSwitch* user, const al::FunctorBase& functor); } // 0027FC00
namespace al { bool initStageSwitchA(al::IUseStageSwitch* user, const al::ActorInitInfo& info); } // 0027FCB4
