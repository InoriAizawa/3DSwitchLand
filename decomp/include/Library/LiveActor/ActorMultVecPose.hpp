#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class HitSensor; }
namespace al { class LiveActor; }

namespace al { void multVecPose(sead::Vector3f* outVec, al::LiveActor* actor, const sead::Vector3f& vec); } // 0026D8F0
namespace al { bool isMsg60(u32 msg); } // 0026D92C
namespace al { bool isMySensor(al::HitSensor* sensor, al::LiveActor* actor); } // 0026D93C
