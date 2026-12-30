#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { bool calcRotationAxisAngle(sead::Vector3f* axis, f32* angle, const sead::Vector3f& from, const sead::Vector3f& to); } // 00249130
namespace al { void turnRandomVector(sead::Vector3f* out, const sead::Vector3f& vec, f32 range); } // 00249230
namespace sead { void normalizeQuat(sead::Quatf* quat); } // 0024940C
