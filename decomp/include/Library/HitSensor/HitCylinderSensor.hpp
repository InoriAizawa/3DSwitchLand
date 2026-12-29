#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class HitSensor; }
namespace al { class IUseEffectKeeper; }

namespace al { void tryDeleteEffect(al::IUseEffectKeeper* user, const char* effectName); } // 002796B8
namespace al { bool sendMsg50(al::HitSensor* receiver, al::HitSensor* sender); } // 002796D8
namespace al { bool isHitCylinderSensor(al::HitSensor* other, al::HitSensor* self, const sead::Vector3f& axis, f32 radius); } // 002796F4
