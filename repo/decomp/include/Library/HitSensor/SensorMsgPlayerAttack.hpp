#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class HitSensor; }
namespace al { class LayoutActor; }
namespace al { class LiveActor; }

namespace al { bool isMsgPlayerFireBallAttack(u32 msg); } // 0027DB90
namespace al { bool isMsgPlayerTailAttack(u32 msg); } // 0027DBA0
namespace al { bool isMsgPlayerBoomerangReflect(u32 msg); } // 0027DBB0
namespace al { bool isVelocitySlow(al::LiveActor* actor, f32 speed); } // 0027DBC0
namespace al { bool isMsgPlayerStatueTouch(u32 msg); } // 0027DC10
namespace al { bool isMsg8(u32 msg); } // 0027DC20
namespace al { bool isSensorName(al::HitSensor* sensor, const char* name); } // 0027DC30
namespace al { bool isMsgPlayerInvincibleAttack(u32 msg); } // 0027DC38
namespace al { bool isMsgPlayerInvincibleTouch(u32 msg); } // 0027DC48
namespace al { void calcLayoutPosFromWorldPos(sead::Vector3f* out, const sead::Vector3f& worldPos, f32 z); } // 0027DC58
namespace rp { bool tryAppear(al::LayoutActor* layout); } // 0027DC8C
