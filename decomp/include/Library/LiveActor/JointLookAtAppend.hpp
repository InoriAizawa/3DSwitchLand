#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class JointLookAtController; }
namespace al { class LiveActor; }

namespace al { void appendJointLookAt(al::JointLookAtController* controller, al::LiveActor* actor, const char* jointName, sead::Vector2f* rangeYaw, f32 rate, sead::Vector2f* rangePitch, sead::Vector3f* jointFront, sead::Vector3f* jointUp, const char* baseJointName, sead::Vector3f* baseFront, sead::Vector3f* baseUp); } // 0026C9C4
