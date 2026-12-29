#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class HitSensor; }
namespace al { class LiveActor; }

namespace al { bool isFaceToTargetDegreeHV(al::LiveActor* actor, const sead::Vector3f& target, const sead::Vector3f& front, f32 degreeH, f32 degreeV); } // 00217AB4
namespace al { bool isFaceToTargetDegree(al::LiveActor* actor, const sead::Vector3f& target, const sead::Vector3f& front, f32 degree); } // 00217B24
namespace al { bool isHalfProbability(); } // 00217B7C
namespace rp { bool isPlayerJumpTrigger(); } // 00217BB8
namespace rp { void removeCoinBox(al::HitSensor* playerSensor, bool isAtGoal, bool isBlowLow); } // 00217E68
