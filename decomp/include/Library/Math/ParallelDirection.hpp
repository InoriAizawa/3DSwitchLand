#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class HitSensor; }

namespace al { bool isMsgKillerAttack(u32 msg); } // 0027A6F8
namespace al { bool isSensorEnemyBody(al::HitSensor* sensor); } // 0027A708
namespace al { bool isParallelDirection(const sead::Vector3f& dirA, const sead::Vector3f& dirB, f32 tolerance); } // 0027A71C
