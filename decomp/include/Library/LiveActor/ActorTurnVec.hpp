#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class HitSensor; }
namespace al { class LiveActor; }

namespace al { bool turnVecToTarget(al::LiveActor* actor, sead::Vector3f* vec, const sead::Vector3f& target, f32 degree); } // 00262980
namespace rp { al::LiveActor* getPlayerCurrentModel(al::HitSensor* playerSensor); } // 002629FC
