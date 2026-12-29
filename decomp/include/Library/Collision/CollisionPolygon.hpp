#pragma once

#include "Math/Vector.hpp"

namespace al { class HitSensor; }

namespace rp { bool isTrampleSensor(al::HitSensor* attacker, al::HitSensor* target); } // 0023F970
namespace al { bool isWallPolygon(const sead::Vector3f& normal, const sead::Vector3f& gravity); } // 0023FA84
namespace al { bool isFloorPolygon(const sead::Vector3f& normal, const sead::Vector3f& gravity); } // 0023FAFC
