#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }

namespace al { bool tryGetArg7(f32* arg, const al::ActorInitInfo& info); } // 00277B50
namespace al { bool tryGetArg6(bool* arg, const al::ActorInitInfo& info); } // 00277B64
namespace al { void tryGetArg5(bool* arg, const al::ActorInitInfo& info); } // 00277B78
namespace al { void calcActorMtx(sead::Matrix34f* mtx, al::LiveActor* actor); } // 00277B8C
namespace rp { bool isPlayerFigureRaccoonDogWhite(); } // 00277BA4
namespace rp { bool isPlayerInvincible(); } // 00277BBC
namespace rp { bool isPlayerBodySensor(al::HitSensor* sensor); } // 00277BD8
namespace al { bool sendMsg43(al::HitSensor* receiver, al::HitSensor* sender); } // 00277C64
namespace al { bool isMsgKickKouraBreak(u32 msg); } // 00277C80
