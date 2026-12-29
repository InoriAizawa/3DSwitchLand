#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class HitSensor; }

namespace al { bool isInWater(const sead::Vector3f& position); } // 0027F114
namespace rp { bool tryStartHitReactionByTailAttack(u32 msg, al::HitSensor* self, al::HitSensor* other); } // 0027F14C
namespace al { bool isMsg21(u32 msg); } // 0027F180
namespace al { bool isMsg34(u32 msg); } // 0027F190
namespace al { bool isMsg53(u32 msg); } // 0027F1A0
namespace al { bool isMsgPlayerRollingAttack(u32 msg); } // 0027F1B0
namespace rp { bool isMsgPlayerTailAttackBelow(u32 msg, al::HitSensor* other, al::HitSensor* self, f32 offsetY); } // 0027F1C0
namespace rp { bool isMsgHipDrop5Or8(u32 msg); } // 0027F220
