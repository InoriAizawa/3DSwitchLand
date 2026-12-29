#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LiveActor; }

namespace al { bool isNearTargetInAngle(al::LiveActor* actor, const sead::Vector3f& targetPos, const sead::Vector3f& dir, f32 distance, f32 angleDegree); } // 001C803C
namespace al { bool isPadHoldDown(s32 port); } // 001C80F0
